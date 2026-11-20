// ============================================================
// ESP32 + 6x DRV8825 + 6x NEMA 17
// Rubik's Cube Motor Test Program
//
// Test all 6 motors:
// Clockwise 90°, then Anticlockwise 90°
//
// Total moves: 12
// Delay after every move: 1 second
// ============================================================

// MOTOR PINS

// Motor 1 -> U
#define U_STEP 13
#define U_DIR  14

// Motor 2 -> D
#define D_STEP 21
#define D_DIR  25

// Motor 3 -> F
#define F_STEP 26
#define F_DIR  27

// Motor 4 -> B
#define B_STEP 32
#define B_DIR  33

// Motor 5 -> L
#define L_STEP 18
#define L_DIR  19

// Motor 6 -> R
#define R_STEP 23
#define R_DIR  22


// MOTOR SETTINGS
const int stepsPer90 = 50;

const int stepHighTime = 3000;
const int stepLowTime  = 100;


// MOTOR STRUCTURE
struct Motor {
  int stepPin;
  int dirPin;
};

Motor motorU = {U_STEP, U_DIR};
Motor motorD = {D_STEP, D_DIR};
Motor motorF = {F_STEP, F_DIR};
Motor motorB = {B_STEP, B_DIR};
Motor motorL = {L_STEP, L_DIR};
Motor motorR = {R_STEP, R_DIR};


// ROTATE ONE MOTOR
void rotateMotor(Motor &motor, int direction) {

  digitalWrite(motor.dirPin, direction);

  for (int i = 0; i < stepsPer90; i++) {

    digitalWrite(motor.stepPin, HIGH);
    delayMicroseconds(stepHighTime);

    digitalWrite(motor.stepPin, LOW);
    delayMicroseconds(stepLowTime);
  }
}


// TEST ONE MOTOR IN BOTH DIRECTIONS
void testMotor(Motor &motor, const char* face) {

  // Clockwise
  Serial.print(face);
  Serial.println(" clockwise");

  rotateMotor(motor, HIGH);

  // Wait 1 second after the move
  delay(1000);


  // Anticlockwise
  Serial.print(face);
  Serial.println(" anticlockwise");

  rotateMotor(motor, LOW);

  // Wait 1 second after the move
  delay(1000);
}


// SETUP
void setup() {

  Serial.begin(115200);

  pinMode(U_STEP, OUTPUT);
  pinMode(U_DIR, OUTPUT);

  pinMode(D_STEP, OUTPUT);
  pinMode(D_DIR, OUTPUT);

  pinMode(F_STEP, OUTPUT);
  pinMode(F_DIR, OUTPUT);

  pinMode(B_STEP, OUTPUT);
  pinMode(B_DIR, OUTPUT);

  pinMode(L_STEP, OUTPUT);
  pinMode(L_DIR, OUTPUT);

  pinMode(R_STEP, OUTPUT);
  pinMode(R_DIR, OUTPUT);


  // Keep all STEP pins LOW initially
  digitalWrite(U_STEP, LOW);
  digitalWrite(D_STEP, LOW);
  digitalWrite(F_STEP, LOW);
  digitalWrite(B_STEP, LOW);
  digitalWrite(L_STEP, LOW);
  digitalWrite(R_STEP, LOW);

  Serial.println();
  Serial.println("================================");
  Serial.println("Rubik's Cube Motor Test");
  Serial.println("================================");
  Serial.println("Starting in 2 seconds...");
  delay(2000);


  // Execute all 12 moves
  testMotor(motorU, "U");
  testMotor(motorD, "D");
  testMotor(motorF, "F");
  testMotor(motorB, "B");
  testMotor(motorL, "L");
  testMotor(motorR, "R");


  Serial.println();
  Serial.println("================================");
  Serial.println("ALL 12 MOVES COMPLETED!");
  Serial.println("================================");
}


// LOOP
void loop() {
  // Test runs only once after startup.
}
