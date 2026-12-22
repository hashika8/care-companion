// Bluetooth Remote Control Car
// Arduino UNO + HC-05 + L298N

#define ENA 5
#define IN1 6
#define IN2 7

#define ENB 9
#define IN3 10
#define IN4 11

int speedValue = 160;

void setup()
{
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);

  stopCar();
}

void loop()
{
  if (Serial.available() > 0)
  {
    char c = Serial.read();

    // Ignore spaces, Enter, and newline
    if (c == ' ' || c == '\n' || c == '\r')
      return;

    // Convert lowercase to uppercase
    if (c >= 'a' && c <= 'z')
      c = c - 32;

    switch (c)
    {
      case 'F':
        forward();
        break;

      case 'B':
        backward();
        break;

      case 'L':
        turnLeft();
        break;

      case 'R':
        turnRight();
        break;

      case 'S':
        stopCar();
        break;
    }
  }
}

// ---------------- FORWARD ----------------
void forward()
{
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, 0);
  digitalWrite(IN4, HIGH);
}

// ---------------- BACKWARD ----------------
void backward()
{
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  // Motor A reverse
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  // Motor B reverse
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// ---------------- LEFT ----------------
void turnLeft()
{
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  // Left motor Stop
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  // Right motor Forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// ---------------- RIGHT ----------------
void turnRight()
{
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  // Left motor Forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Right motor Stop
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ---------------- STOP ----------------
void stopCar()
{
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
