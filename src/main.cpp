#include <Arduino.h>

int IN1 = 4, IN2 = 5, IN3 = 6, IN4 = 7;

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

void setup()
{
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
}

void loop()
{
  forward(2000);
  stop(1000);
  backward(2000);
  stop(1000);
  turnLeft(2000);
  stop(1000);
  turnRight(2000);
  stop(1000);
}