#define enA 12
#define in1 11
#define in2 10
#define in3 9
#define in4 8
#define enB 7

void off(int t)
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  delay(t);
}
void forward(int t)
{
  off(50);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  delay(t);
}

void backward(int t)
{
  off(50);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  delay(t);
}

void clockwise(int t)
{
  off(50);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  delay(t);
}

void counterclockwise(int t)
{
  off(50);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  delay(t);
}
// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to

void setup()
{
  pinMode(enA,OUTPUT);
  pinMode(in1,OUTPUT);
  pinMode(in2,OUTPUT);
  
  pinMode(enB,OUTPUT);
  pinMode(in3,OUTPUT);
  pinMode(in4,OUTPUT);
  
  digitalWrite(enA, HIGH);
  digitalWrite(enB, HIGH);
}

void loop()
{
  //code
  forward(500);
  off(500);
  backward(500);
  off(500);
}
