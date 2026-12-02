
/*
  ESP32 + HC-SR04 + Relay

  Sequence:
    1. Object stays within 0-25 cm for at least 5 seconds -> ARMED
    2. Object moves beyond 30 cm -> Relay ON for 5 seconds
    3. Relay OFF -> System resets and starts again

  Noise handling:
    - Each reading = MEDIAN of 5 raw samples
    - Short glitches are ignored
    - Moved away must be confirmed by 3 consecutive readings
*/

// ===== Pins =====
#define TRIG_PIN   18
#define ECHO_PIN   19
#define RELAY_PIN  25

// ===== Relay Logic =====
// true  -> Relay ON with LOW
// false -> Relay ON with HIGH
#define RELAY_ACTIVE_LOW false

// ===== Settings =====
const float NEAR_MAX_CM = 30.0;
const float FAR_MIN_CM = 35.0;

const unsigned long HOLD_TIME_MS = 5000;
const unsigned long RELAY_ON_MS = 5000;

const int SAMPLES = 5;
const unsigned long SAMPLE_GAP_MS = 30;

const float MAX_RANGE_CM = 400.0;

const int NEAR_EXIT_CONFIRM = 3;
const int FAR_CONFIRM = 3;

// ===== State Machine =====
enum State {
  WAIT_NEAR,
  NEAR_TIMING,
  ARMED,
  RELAY_ACTIVE
};

State state = WAIT_NEAR;

unsigned long nearStartMs = 0;
unsigned long relayStartMs = 0;

int outCount = 0;
int farCount = 0;

// ---------- Relay Helpers ----------

void relayOn() {
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_LOW ? LOW : HIGH);
}

void relayOff() {
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_LOW ? HIGH : LOW);
}

// ---------- Raw Ultrasonic Reading ----------

float readRawCm() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long us = pulseIn(ECHO_PIN, HIGH, 25000UL);

  if (us == 0) return MAX_RANGE_CM;

  float cm = us * 0.0343 / 2.0;

  if (cm > MAX_RANGE_CM) {
    cm = MAX_RANGE_CM;
  }

  return cm;
}

// ---------- Median Filter ----------

float readFilteredCm() {

  float s[SAMPLES];

  for (int i = 0; i < SAMPLES; i++) {
    s[i] = readRawCm();
    delay(SAMPLE_GAP_MS);
  }

  // Insertion sort
  for (int i = 1; i < SAMPLES; i++) {

    float key = s[i];
    int j = i - 1;

    while (j >= 0 && s[j] > key) {
      s[j + 1] = s[j];
      j--;
    }

    s[j + 1] = key;
  }

  return s[SAMPLES / 2];
}

// ---------- Setup ----------

void setup() {

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  relayOff();

  digitalWrite(TRIG_PIN, LOW);

  Serial.println("Ready. Waiting for object within 25 cm...");
}

// ---------- Main Loop ----------

void loop() {

  // Relay ON state
  if (state == RELAY_ACTIVE) {

    if (millis() - relayStartMs >= RELAY_ON_MS) {

      relayOff();

      Serial.println("Relay OFF -> Waiting for object within 25 cm...");

      state = WAIT_NEAR;
    }

    return;
  }

  float d = readFilteredCm();

  unsigned long now = millis();

  bool isNear = (d <= NEAR_MAX_CM);
  bool isFar = (d > FAR_MIN_CM);

  Serial.print("Distance: ");
  Serial.print(d, 1);
  Serial.print(" cm | State: ");

  Serial.println(
    state == WAIT_NEAR ? "WAIT_NEAR" :
    state == NEAR_TIMING ? "NEAR_TIMING" :
    "ARMED"
  );

  switch (state) {

    // Wait for object to come near
    case WAIT_NEAR:

      if (isNear) {

        nearStartMs = now;
        outCount = 0;

        state = NEAR_TIMING;

        Serial.println("Object near -> Timing 5 seconds...");
      }

      break;

    // Object must remain near for 5 seconds
    case NEAR_TIMING:

      if (isNear) {

        outCount = 0;

        if (now - nearStartMs >= HOLD_TIME_MS) {

          farCount = 0;

          state = ARMED;

          Serial.println(
            "Held 5 seconds -> ARMED. Waiting for object to move beyond 30 cm..."
          );
        }
      }

      else if (++outCount >= NEAR_EXIT_CONFIRM) {

        state = WAIT_NEAR;

        Serial.println("Object left before 5 seconds -> Reset");
      }

      break;

    // Wait for object to move away
    case ARMED:

      if (isFar) {

        if (++farCount >= FAR_CONFIRM) {

          relayOn();

          relayStartMs = millis();

          state = RELAY_ACTIVE;

          Serial.println("Object moved away -> Relay ON for 5 seconds");
        }
      }

      else {

        farCount = 0;
      }

      break;

    default:
      break;
  }
}
