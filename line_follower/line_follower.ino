/*
arduino uno
l298n
5 ir sensor

detect line => bulb dark, low output
not on line => buld red, high output

A brighter surface returns higher value from 0 to 1023
A0 -> A4
left -> right
negative -> positive weight

position_calculate:
if on the left of the line: positive
if on the right of the line: negative
*/

//IR sensor pins
#define LL A0
#define L A1
#define M A2
#define R A3
#define RR A4

//left motor
#define ENA 10
#define IN1 2
#define IN2 3

//right motor
#define ENB 9
#define IN3 4
#define IN4 5

//PID constants
#define kP 10.0
#define kD 0.0

//motor speed
long default_speed = 100;
long left_speed;
long right_speed;

//sensor
long sensor_output;

//PID
long target = 0;
long current;
long error;
long prev_error;
long derivative;
long PID_output;

void setup() {
  //Serial
  Serial.begin(9600);

  //IR sensors
  pinMode(LL, INPUT);
  pinMode(L, INPUT);
  pinMode(M, INPUT);
  pinMode(R, INPUT);
  pinMode(RR, INPUT);

  //motors
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  /*
  Calibration
  Finding setpoint (target) for the PID controller
  This setpoint is defined as when the robot is completely on the middle of the black line
  Place the robot on the line before calibration
  */
  Serial.print("Calibration starts");
  delay(2000);
  prev_error = 0;
}

void loop() {
  PID_output = pid_calculate();
  speed_calculate(PID_output);
  motor_drive(left_speed, right_speed);

  // long position = position_calculate();
  // if (position == 15) motor_drive(0, 100);
  // else if (position == -15)
  // {
  //   motor_drive(100, 0);
  // }
  // else
  // {
  //   speed_calculate(position * (-1) * kP);
  //   motor_drive(left_speed, right_speed);
  // }

  // Serial.print(analogRead(LL));
  // Serial.print(" ");
  // Serial.print(analogRead(L));
  // Serial.print(" ");
  // Serial.print(analogRead(M));
  // Serial.print(" ");
  // Serial.print(analogRead(R));
  // Serial.print(" ");
  // Serial.println(analogRead(RR));
  // delay(100);

  // Serial.println(position_calculate());
  // delay(100);

  // Serial.print(left_speed);
  // Serial.print(" ");
  // Serial.println(right_speed);
  // delay(100);

  // motor_drive(200, 200);
  // delay(100);
}

long position_calculate()
{
  if (analogRead(M) < 500)
  {
    if ((analogRead(L) < 500) == (analogRead(R) < 500)) return 0;
    else if ((analogRead(L) < 500)) return 1;
    else return -1;
  }
  else if ((analogRead(L) < 500) || (analogRead(LL) < 500))
  {
    if ((analogRead(L) < 500) && (analogRead(LL) >= 500)) return 2;
    else if ((analogRead(L) < 500) && (analogRead(LL) < 500)) return 3;
    else if ((analogRead(L) >= 500) && (analogRead(LL) < 500)) return 15;
  }
  else if ((analogRead(R) < 500) || (analogRead(RR) < 500))
  {
    if ((analogRead(R) < 500) && (analogRead(RR) >= 500)) return -2;
    else if ((analogRead(R) < 500) && (analogRead(RR) < 500)) return -3;
    else if ((analogRead(R) >= 500) && (analogRead(RR) < 500)) return -15;
  }
  else return 0;
}

long pid_calculate()
{
  error = target - position_calculate();
  derivative = error - prev_error;
  prev_error = error;
  return (long)(error*kP + derivative*kD);
}

void speed_calculate(long output)
{
  //calculating motor speed
  left_speed = default_speed - output;
  right_speed = default_speed + output;

  //motor speed clamp
  if (left_speed > 255) left_speed = 255;
  if (left_speed < -255) left_speed = -255;
  if (right_speed > 255) right_speed = 255;
  if (right_speed < -255) right_speed = -255;
}

void motor_drive(long left_speed, long right_speed)
{
  if (left_speed == 0)
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
  if (left_speed > 0)
  {
    analogWrite(ENA, left_speed);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  }
  if (left_speed < 0)
  {
    analogWrite(ENA, -left_speed);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
  if (right_speed == 0)
  {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
  if (right_speed > 0)
  {
    analogWrite(ENB, right_speed);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  if (right_speed < 0)
  {
    analogWrite(ENB, -right_speed);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
}