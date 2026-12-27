/*
  4WD Robot Car - IR Line Following
  Arduino UNO + 2 IR Sensors + L298N
*/

// IR sensors
const int leftIR = A2;
const int rightIR = A3;

// L298N motor pins
const int ENA = 3;
const int ENB = 11;

const int IN1 = 2;
const int IN2 = 12;
const int IN3 = 13;
const int IN4 = A1;

// Motor speeds
const int normalSpeed = 160;
const int slowSpeed = 80;

// Most IR modules output LOW on black
const int BLACK = LOW;

void setup() {

  pinMode(leftIR, INPUT);
  pinMode(rightIR, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);

  Serial.println("IR Line Following Ready");
}

// Move forward
void forward(int leftSpeed, int rightSpeed) {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

// Stop robot
void stopRobot() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// Main line following
void loop() {

  int leftValue = digitalRead(leftIR);
  int rightValue = digitalRead(rightIR);

  if (leftValue == BLACK && rightValue != BLACK) {

    // Turn left
    forward(slowSpeed, normalSpeed);
    Serial.println("Turning Left");

  }

  else if (rightValue == BLACK && leftValue != BLACK) {

    // Turn right
    forward(normalSpeed, slowSpeed);
    Serial.println("Turning Right");

  }

  else if (leftValue != BLACK && rightValue != BLACK) {

    // Move straight
    forward(normalSpeed, normalSpeed);
    Serial.println("Moving Straight");

  }

  else {

    // Both sensors detect black
    forward(normalSpeed, normalSpeed);
    Serial.println("Both Sensors Detect Black");

  }

  delay(20);
}