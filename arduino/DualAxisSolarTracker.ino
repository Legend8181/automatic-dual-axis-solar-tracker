/*
  AUTOMATIC DUAL-AXIS SOLAR TRACKER
  Board: Arduino UNO
  Sensors: 4 x LDR voltage dividers
  Actuators: 2 x hobby servo motors

  LDR mapping:
    A0 = top-left
    A1 = top-right
    A2 = bottom-left
    A3 = bottom-right

  Servo mapping:
    D9  = pan (horizontal)
    D10 = tilt (vertical)

  Uses the Arduino Servo library (included with the Arduino IDE).
*/

#include <Servo.h>

// -------------------- PIN CONFIGURATION --------------------
const uint8_t LDR_TOP_LEFT_PIN     = A0;
const uint8_t LDR_TOP_RIGHT_PIN    = A1;
const uint8_t LDR_BOTTOM_LEFT_PIN  = A2;
const uint8_t LDR_BOTTOM_RIGHT_PIN = A3;

const uint8_t PAN_SERVO_PIN  = 9;
const uint8_t TILT_SERVO_PIN = 10;

// -------------------- TRACKING CONFIGURATION --------------------
const int SERVO_MIN_ANGLE = 10;
const int SERVO_MAX_ANGLE = 170;
const int START_PAN_ANGLE = 90;
const int START_TILT_ANGLE = 90;

const int TRACKING_DEADBAND = 40;  // Ignore small sensor differences.
const int SERVO_STEP_DEGREES = 2;
const unsigned long SAMPLE_INTERVAL_MS = 250;
const unsigned long STATUS_INTERVAL_MS = 1000;

// Average several readings to reduce electrical/sensor noise.
const uint8_t SAMPLES_PER_SENSOR = 5;

// Set this to the approximate average ADC reading in darkness.
// Calibrate for your LDRs and divider resistors (range 0–1023).
const int LOW_LIGHT_THRESHOLD = 35;

// Most LDR dividers produce a higher ADC value in brighter light
// when the LDR is connected to 5V and the fixed resistor to GND.
// Set false if your divider produces lower readings in brighter light.
const bool LDR_BRIGHTER_IS_HIGHER = true;

// Change to -1 if the relevant axis moves in the wrong direction.
const int PAN_DIRECTION  = 1;
const int TILT_DIRECTION = 1;

// -------------------- GLOBAL STATE --------------------
Servo panServo;
Servo tiltServo;

int panAngle = START_PAN_ANGLE;
int tiltAngle = START_TILT_ANGLE;

unsigned long lastSampleTime = 0;
unsigned long lastStatusTime = 0;

struct SensorReadings {
  int topLeft;
  int topRight;
  int bottomLeft;
  int bottomRight;
};

int readAveragedSensor(uint8_t pin) {
  long total = 0;

  for (uint8_t i = 0; i < SAMPLES_PER_SENSOR; i++) {
    total += analogRead(pin);
    delay(3);
  }

  return (int)(total / SAMPLES_PER_SENSOR);
}

SensorReadings readAllSensors() {
  SensorReadings readings;

  readings.topLeft = readAveragedSensor(LDR_TOP_LEFT_PIN);
  readings.topRight = readAveragedSensor(LDR_TOP_RIGHT_PIN);
  readings.bottomLeft = readAveragedSensor(LDR_BOTTOM_LEFT_PIN);
  readings.bottomRight = readAveragedSensor(LDR_BOTTOM_RIGHT_PIN);

  return readings;
}

int lightDifference(int first, int second) {
  // Normalize sign so positive always means the first sensor is brighter.
  int difference = first - second;
  return LDR_BRIGHTER_IS_HIGHER ? difference : -difference;
}

void moveServos(const SensorReadings &sensors) {
  const int leftLight =
      (sensors.topLeft + sensors.bottomLeft) / 2;
  const int rightLight =
      (sensors.topRight + sensors.bottomRight) / 2;

  const int topLight =
      (sensors.topLeft + sensors.topRight) / 2;
  const int bottomLight =
      (sensors.bottomLeft + sensors.bottomRight) / 2;

  const int horizontalDifference = lightDifference(leftLight, rightLight);
  const int verticalDifference = lightDifference(topLight, bottomLight);

  if (horizontalDifference > TRACKING_DEADBAND) {
    panAngle += SERVO_STEP_DEGREES * PAN_DIRECTION;
  } else if (horizontalDifference < -TRACKING_DEADBAND) {
    panAngle -= SERVO_STEP_DEGREES * PAN_DIRECTION;
  }

  if (verticalDifference > TRACKING_DEADBAND) {
    tiltAngle += SERVO_STEP_DEGREES * TILT_DIRECTION;
  } else if (verticalDifference < -TRACKING_DEADBAND) {
    tiltAngle -= SERVO_STEP_DEGREES * TILT_DIRECTION;
  }

  panAngle = constrain(panAngle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  tiltAngle = constrain(tiltAngle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);

  panServo.write(panAngle);
  tiltServo.write(tiltAngle);
}

int calculateAverageLight(const SensorReadings &sensors) {
  long total = (long)sensors.topLeft + sensors.topRight
             + sensors.bottomLeft + sensors.bottomRight;
  return (int)(total / 4);
}

void printStatus(const SensorReadings &sensors, int averageLight,
                 const char *trackingState) {
  Serial.println(F("----------------------------------------"));
  Serial.print(F("Top left:     ")); Serial.println(sensors.topLeft);
  Serial.print(F("Top right:    ")); Serial.println(sensors.topRight);
  Serial.print(F("Bottom left:  ")); Serial.println(sensors.bottomLeft);
  Serial.print(F("Bottom right: ")); Serial.println(sensors.bottomRight);
  Serial.print(F("Average light: ")); Serial.println(averageLight);
  Serial.print(F("Pan angle:     ")); Serial.println(panAngle);
  Serial.print(F("Tilt angle:    ")); Serial.println(tiltAngle);
  Serial.print(F("Tracking:      ")); Serial.println(trackingState);
}

void setup() {
  Serial.begin(9600);

  panServo.attach(PAN_SERVO_PIN);
  tiltServo.attach(TILT_SERVO_PIN);

  panAngle = constrain(START_PAN_ANGLE, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  tiltAngle = constrain(START_TILT_ANGLE, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);

  panServo.write(panAngle);
  tiltServo.write(tiltAngle);

  Serial.println(F("========================================"));
  Serial.println(F(" AUTOMATIC DUAL-AXIS SOLAR TRACKER"));
  Serial.println(F(" Arduino UNO - System initialized"));
  Serial.println(F(" Serial speed: 9600 baud"));
  Serial.println(F("========================================"));

  delay(1000);
}

void loop() {
  const unsigned long now = millis();

  if (now - lastSampleTime < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleTime = now;

  const SensorReadings sensors = readAllSensors();
  const int averageLight = calculateAverageLight(sensors);

  const char *trackingState;

  if (averageLight < LOW_LIGHT_THRESHOLD) {
    // Hold position in darkness/very low light.
    trackingState = "STANDBY - LOW LIGHT";
  } else {
    moveServos(sensors);
    trackingState = "ACTIVE";
  }

  if (now - lastStatusTime >= STATUS_INTERVAL_MS) {
    lastStatusTime = now;
    printStatus(sensors, averageLight, trackingState);
  }
}
