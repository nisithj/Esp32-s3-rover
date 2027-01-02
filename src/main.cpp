#include <Arduino.h>

int IN1 = 4, IN2 = 5, IN3 = 6, IN4 = 7;
int TRIG = 8, ECHO = 1;
int ENA = 15, ENB = 16;
int LIR = 17, RIR = 18; // Left DO = 17 Right DO = 18

volatile int leftCount = 0, rightCount = 0;
void IRAM_ATTR countLeft() { leftCount++; }
void IRAM_ATTR countRight() { rightCount++; }

unsigned long lastTime = 0;      // This will record the time the last reading was taken
int lastLeft = 0, lastRight = 0; // This will record the last values the leftCount and rightCount had when we took the reading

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

  // IR sensors
  pinMode(LIR, INPUT);
  pinMode(RIR, INPUT);
  attachInterrupt(LIR, countLeft, RISING);  // Calls countLeft function when DO signal goes from LOW to HIGH
  attachInterrupt(RIR, countRight, RISING); // Calls countRight function when DO signal goes from LOW to HIGH
  Serial.begin(115200);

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
  {
    forward(60); // Go forward briefly, then check again
  }

  unsigned long now = millis();               // Records the time from the start of the board
  float duration = (now - lastTime) / 1000.0; // Duration in seconds
  if (duration > 1)
  {
    float leftSpeed = (leftCount - lastLeft) / duration;    // Calculate the left wheel speed
    float rightSpeed = (rightCount - lastRight) / duration; // Calculate the right wheel speed

    Serial.printf("L: %.1f   R: %.1f pulses/s\n", leftSpeed, rightSpeed); // Printing the speeds to the serial monitor

    // Remember the values for the last time
    lastTime = now;
    lastLeft = leftCount;
    lastRight = rightCount;
  }
}