// ============================================================
// ESP32 + 6x DRV8825 + 6x NEMA 17
// Rubik's Cube Motor Controller
//
// Face assignment:
//
// Motor 1 -> U
// Motor 2 -> D
// Motor 3 -> F
// Motor 4 -> B
// Motor 5 -> L
// Motor 6 -> R
//
// Commands:
// U   = 90° clockwise
// U'  = 90° anticlockwise
// U2  = 180°
// D   = 90° clockwise
// D'  = 90° anticlockwise
// D2  = 180°
// ... same for F, B, L, R
//
// Python can send:
// U2 R2 L F R' D B' R F2 B2 R L2 D' F2 B2 R2 U2 F2 D B2 L2
// ============================================================


// ------------------------------------------------------------
// MOTOR PINS
// ------------------------------------------------------------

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


// ------------------------------------------------------------
// MOTOR SETTINGS
// ------------------------------------------------------------

// Keep this exactly as your tested code for now.
const int stepsPer90 = 50;

// Timing from your working test code
const int stepHighTime = 3000;
const int stepLowTime  = 100;


// ------------------------------------------------------------
// MOTOR STRUCTURE
// ------------------------------------------------------------

struct Motor {
  int stepPin;
  int dirPin;
};


// Create motors
Motor motorU = {U_STEP, U_DIR};
Motor motorD = {D_STEP, D_DIR};
Motor motorF = {F_STEP, F_DIR};
Motor motorB = {B_STEP, B_DIR};
Motor motorL = {L_STEP, L_DIR};
Motor motorR = {R_STEP, R_DIR};


// ------------------------------------------------------------
// ROTATE ONE MOTOR
// ------------------------------------------------------------

void rotateMotor(Motor &motor, int direction, int turns) {

  digitalWrite(motor.dirPin, direction);

  int totalSteps = stepsPer90 * turns;

  for (int i = 0; i < totalSteps; i++) {

    digitalWrite(motor.stepPin, HIGH);
    delayMicroseconds(stepHighTime);

    digitalWrite(motor.stepPin, LOW);
    delayMicroseconds(stepLowTime);
  }
}


// ------------------------------------------------------------
// GET MOTOR FOR FACE
// ------------------------------------------------------------

Motor* getMotor(char face) {

  switch (face) {

    case 'U':
      return &motorU;

    case 'D':
      return &motorD;

    case 'F':
      return &motorF;

    case 'B':
      return &motorB;

    case 'L':
      return &motorL;

    case 'R':
      return &motorR;

    default:
      return nullptr;
  }
}


// ------------------------------------------------------------
// EXECUTE ONE CUBE MOVE
// ------------------------------------------------------------
//
// Examples:
//
// U   -> clockwise 90°
// U'  -> anticlockwise 90°
// U2  -> clockwise 180°
//
// ------------------------------------------------------------

void executeMove(String move) {

  move.trim();

  if (move.length() == 0) {
    return;
  }

  char face = move.charAt(0);

  // Make lowercase commands uppercase
  face = toupper(face);

  Motor* motor = getMotor(face);

  if (motor == nullptr) {
    Serial.print("Invalid move: ");
    Serial.println(move);
    return;
  }


  // Default:
  // normal move = clockwise 90°
  int direction = HIGH;
  int turns = 1;


  // Check for prime move
  if (move.length() >= 2 && move.charAt(1) == '\'') {

    // Anticlockwise
    direction = LOW;
    turns = 1;
  }


  // Check for 2
  if (move.length() >= 2 && move.charAt(1) == '2') {

    // 180° rotation
    turns = 2;
  }


  // Execute
  rotateMotor(*motor, direction, turns);


  // Report what happened
  Serial.print("Executed: ");
  Serial.println(move);
}


// ------------------------------------------------------------
// PARSE A COMPLETE SOLUTION
// ------------------------------------------------------------
//
// Example input:
//
// U2 R2 L F R' D B' R F2
//
// Each move is separated by spaces.
//
// ------------------------------------------------------------

void executeSolution(String solution) {

  solution.trim();

  int start = 0;
  Serial.print("SOLUTION_START: ");
  Serial.println(solution);



  while (start < solution.length()) {

    // Skip spaces
    while (start < solution.length() &&
           solution.charAt(start) == ' ') {
      start++;
    }

    if (start >= solution.length()) {
      break;
    }


    // Find next space
    int end = solution.indexOf(' ', start);

    if (end == -1) {
      end = solution.length();
    }


    // Extract move
    String move = solution.substring(start, end);

    executeMove(move);

    if (end < solution.length()) {
      delay(200);
    }

    // Move to next token
    start = end + 1;
  }

    Serial.println("SOLUTION_DONE");
}


// ------------------------------------------------------------
// SETUP
// ------------------------------------------------------------

void setup() {

  // Motor U
  pinMode(U_STEP, OUTPUT);
  pinMode(U_DIR, OUTPUT);

  // Motor D
  pinMode(D_STEP, OUTPUT);
  pinMode(D_DIR, OUTPUT);

  // Motor F
  pinMode(F_STEP, OUTPUT);
  pinMode(F_DIR, OUTPUT);

  // Motor B
  pinMode(B_STEP, OUTPUT);
  pinMode(B_DIR, OUTPUT);

  // Motor L
  pinMode(L_STEP, OUTPUT);
  pinMode(L_DIR, OUTPUT);

  // Motor R
  pinMode(R_STEP, OUTPUT);
  pinMode(R_DIR, OUTPUT);


  // Set all STEP pins LOW
  digitalWrite(U_STEP, LOW);
  digitalWrite(D_STEP, LOW);
  digitalWrite(F_STEP, LOW);
  digitalWrite(B_STEP, LOW);
  digitalWrite(L_STEP, LOW);
  digitalWrite(R_STEP, LOW);


  Serial.begin(115200);

  Serial.println();
  Serial.println("================================");
  Serial.println("Rubik's Cube Motor Controller");
  Serial.println("================================");
  Serial.println();
  Serial.println("Ready!");
  Serial.println();
  Serial.println("Faces:");
  Serial.println("U = Motor 1");
  Serial.println("D = Motor 2");
  Serial.println("F = Motor 3");
  Serial.println("B = Motor 4");
  Serial.println("L = Motor 5");
  Serial.println("R = Motor 6");
  Serial.println();
  Serial.println("Examples:");
  Serial.println("U");
  Serial.println("U'");
  Serial.println("U2");
  Serial.println("R F2 B'");
  Serial.println();
}


// ------------------------------------------------------------
// MAIN LOOP
// ------------------------------------------------------------

void loop() {

  if (Serial.available() > 0) {

    String input = Serial.readStringUntil('\n');

    input.trim();

    if (input.length() == 0) {
      return;
    }

    Serial.print("Received: ");
    Serial.println(input);

    executeSolution(input);
  }
}