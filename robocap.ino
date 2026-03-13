// RoboCap - L298N Motor Driver Control
// Enhanced: PWM speed control, serial commands, cleaner structure
//
// L298N wiring:
//   enA (PWM) -> pin 6   (Motor A speed)
//   in1       -> pin 5   (Motor A direction)
//   in2       -> pin 4   (Motor A direction)
//   in3       -> pin 3   (Motor B direction)
//   in4       -> pin 2   (Motor B direction)
//   enB (PWM) -> pin 9   (Motor B speed)
//
// Serial commands (9600 baud):
//   F - forward
//   B - backward
//   L - turn left (counterclockwise)
//   R - turn right (clockwise)
//   S - stop
//   0-9 - set speed (0=min, 9=max)

#define enA 6    // PWM pin for Motor A
#define in1 5
#define in2 4
#define in3 3
#define in4 2
#define enB 9    // PWM pin for Motor B

#define DEFAULT_SPEED 180  // 0-255

int motorSpeed = DEFAULT_SPEED;

void setSpeed(int speed) {
  motorSpeed = constrain(speed, 0, 255);
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
}

void stopMotors(int t = 0) {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  if (t > 0) delay(t);
}

void forward(int t = 0) {
  stopMotors(30);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  if (t > 0) delay(t);
}

void backward(int t = 0) {
  stopMotors(30);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  if (t > 0) delay(t);
}

void turnRight(int t = 0) {
  stopMotors(30);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  if (t > 0) delay(t);
}

void turnLeft(int t = 0) {
  stopMotors(30);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  if (t > 0) delay(t);
}

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);

  setSpeed(DEFAULT_SPEED);
  stopMotors();

  Serial.begin(9600);
  Serial.println("RoboCap ready. Commands: F B L R S 0-9");
}

void loop() {
  // Serial control
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    switch (cmd) {
      case 'F': case 'f': forward();    Serial.println("Forward");   break;
      case 'B': case 'b': backward();   Serial.println("Backward");  break;
      case 'R': case 'r': turnRight();  Serial.println("Right");     break;
      case 'L': case 'l': turnLeft();   Serial.println("Left");      break;
      case 'S': case 's': stopMotors(); Serial.println("Stop");      break;
      default:
        if (cmd >= '0' && cmd <= '9') {
          int spd = map(cmd - '0', 0, 9, 80, 255);
          setSpeed(spd);
          Serial.print("Speed: "); Serial.println(spd);
        }
        break;
    }
  }

  // Demo sequence (runs once on boot if no serial input)
  // Uncomment to test motors without serial:
  // forward(500); stopMotors(500); backward(500); stopMotors(500);
}
