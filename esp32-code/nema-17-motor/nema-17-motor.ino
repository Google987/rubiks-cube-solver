// ESP32 + DRV8825 + NEMA 17
// Press 'C' -> rotate 90° clockwise
// Press 'A' -> rotate 90° anticlockwise

#define STEP_PIN 23
#define DIR_PIN 22

const int stepsPerRevolution = 800;
const int steps90 = stepsPerRevolution / 4;

void rotateMotor(int direction) {
  digitalWrite(DIR_PIN, direction);

  for (int i = 0; i < steps90; i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(3000);

    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(100);
  }
}

void setup() {
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);

  Serial.begin(115200);

  Serial.println("Ready!");
  Serial.println("Press C for 90 degree clockwise rotation.");
  Serial.println("Press A for 90 degree anticlockwise rotation.");
}

void loop() {
  if (Serial.available() > 0) {
    char key = Serial.read();

    if (key == 'C' || key == 'c') {
      rotateMotor(HIGH);
      Serial.println("Rotated 90 degrees clockwise.");
    }
    else if (key == 'A' || key == 'a') {
      rotateMotor(LOW);
      Serial.println("Rotated 90 degrees anticlockwise.");
    }
  }
}