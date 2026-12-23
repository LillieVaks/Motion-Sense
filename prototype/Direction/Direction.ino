const int trig1 = 2, echo1 = 3;
const int trig2 = 4, echo2 = 5;

void setup() {
  Serial.begin(9600);
  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);
  Serial.println("People Counter Ready");
}

float getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 12000);
  if (duration == 0) return 999;
  return duration * 0.0343 / 2;
}

const int threshold = 30;
int entering = 0, leaving = 0, current = 0;
int state = 0;
unsigned long startTime = 0;

void loop() {
  float distance1 = getDistance(trig1, echo1);
  delay(30);
  float distance2 = getDistance(trig2, echo2);
  bool sensor1 = distance1 < threshold;
  bool sensor2 = distance2 < threshold;
  if (state == 0) {
    if (sensor1 && !sensor2) { state = 1; startTime = millis(); }
    else if (sensor2 && !sensor1) { state = 2; startTime = millis(); }
  } else if (state == 1) {
    if (sensor2) {
      entering++;
      current++;
      Serial.println("ENTERING +1");
      state = 3;
    } else if (millis() - startTime > 2500) state = 3;
  } else if (state == 2) {
    if (sensor1) {
      leaving++;
      if (current > 0) current--;
      Serial.println("LEAVING -1");
      state = 3;
    } else if (millis() - startTime > 2500) state = 3;
  } else if (state == 3) {
    if (!sensor1 && !sensor2) state = 0;
  }
  delay(30);
}
