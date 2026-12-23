const int trig1 = 2, echo1 = 3;
const int trig2 = 4, echo2 = 5;

void setup() {
  Serial.begin(9600);
  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);
}

float getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2;
}

void loop() {
  float distance1 = getDistance(trig1, echo1);
  delay(60);
  float distance2 = getDistance(trig2, echo2);
  Serial.print("Sensor 1: ");
  if (distance1 < 0) Serial.print("No echo");
  else { Serial.print(distance1); Serial.print(" cm"); }
  Serial.print(" | Sensor 2: ");
  if (distance2 < 0) Serial.print("No echo");
  else { Serial.print(distance2); Serial.print(" cm"); }
  Serial.println();
  delay(500);
}
