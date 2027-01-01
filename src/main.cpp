#include <Arduino.h>

int IN1 = 4, IN2 = 5, IN3 = 6, IN4 = 7;
int TRIG = 8, ECHO = 1;
int ENA = 15, ENB = 16;

void drive(int a, int b, int c, int d, int e)
{
  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);
  delay(e);
}

void forward(int e) { drive(HIGH, LOW, LOW, HIGH, e); }
void backward(int e) { drive(LOW, HIGH, HIGH, LOW, e); }
void turnRight(int e) { drive(HIGH, LOW, LOW, LOW, e); }
void turnLeft(int e) { drive(LOW, LOW, LOW, HIGH, e); }
void stop(int e) { drive(LOW, LOW, LOW, LOW, e); }

float distance()
{

  // Sending the trig signal
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2); // To give a clean start
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10); // The sensor requires a HIGH of 10 microseconds
  digitalWrite(TRIG, LOW);

  // Calculating time and returning the distance
  unsigned long t = pulseIn(ECHO, HIGH, 30000);
  if (t == 0)
    return 999;
  else
    return t * (0.0343 / 2);
}

void setup()
{
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // Pulse Width Modulation
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  analogWrite(ENA, 180); // The scale is 0 - 255
  analogWrite(ENB, 180);

  delay(3000); // 3 seconds to keep the rover down
}

void loop()
{
  if (distance() < 30)
  {
    stop(300);     // Stop for 0.3 seconds
    backward(500); // Move back for 0.5 seconds
    stop(300);
    turnRight(500); // Turn right for 0.5 seconds
    stop(300);
  }
  else
    forward(60); // Go forward briefly, then check again
}