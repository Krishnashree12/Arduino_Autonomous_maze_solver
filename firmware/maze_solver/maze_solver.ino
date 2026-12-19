// Transcribed from the project report, pages 6–7.
const int IN1 = 3, IN2 = 4, ENA = 5;
const int IN3 = 6, IN4 = 7, ENB = 9;
const int trigFront = 8, echoFront = 10;
const int trigRight = A0, echoRight = A1;
const int trigLeft = A2, echoLeft = A3;
int LEFT_PWM = 180;
int RIGHT_PWM = 160;

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(ENA, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(trigFront, OUTPUT); pinMode(echoFront, INPUT);
  pinMode(trigRight, OUTPUT); pinMode(echoRight, INPUT);
  pinMode(trigLeft, OUTPUT); pinMode(echoLeft, INPUT);
  Serial.begin(9600);
}

long getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 20000);
  if (duration == 0) return 999; // Original behavior: no echo treated as far.
  return duration * 0.034 / 2;
}

void forward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, LEFT_PWM); analogWrite(ENB, RIGHT_PWM);
}
void backward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, LEFT_PWM); analogWrite(ENB, RIGHT_PWM);
}
void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, LEFT_PWM); analogWrite(ENB, RIGHT_PWM);
}
void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, LEFT_PWM); analogWrite(ENB, RIGHT_PWM);
}
void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0); analogWrite(ENB, 0);
}
void loop() {
  long frontDist = getDistance(trigFront, echoFront);
  long leftDist = getDistance(trigLeft, echoLeft);
  long rightDist = getDistance(trigRight, echoRight);
  Serial.print("Front: "); Serial.print(frontDist);
  Serial.print(" | Left: "); Serial.print(leftDist);
  Serial.print(" | Right: "); Serial.println(rightDist);
  if (frontDist > 20) {
    forward();
  } else {
    stopMotors(); delay(200);
    if (leftDist > 20) {
      Serial.println("Turning LEFT");
      turnLeft(); delay(500); stopMotors(); delay(100);
      forward(); delay(300);
    } else if (rightDist > 20) {
      Serial.println("Turning RIGHT");
      turnRight(); delay(500); stopMotors(); delay(100);
      forward(); delay(300);
    } else {
      Serial.println("Both sides blocked - BACKWARD");
      backward(); delay(700); stopMotors();
    }
  }
}
