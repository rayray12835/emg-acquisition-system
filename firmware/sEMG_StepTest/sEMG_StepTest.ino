const int sigPin = 9;
const int sensorPin = A0;
const int ledPins[] = {2, 3, 4, 5, 6};

void setup() {
  Serial.begin(9600);
  pinMode(sigPin, OUTPUT);
  pinMode(10, OUTPUT);
  digitalWrite(10, LOW);
  for (int i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  unsigned long sec = millis() / 1000;
  int phase = (sec / 10) % 5;
  
  int pwm[] = {0, 10, 20, 40, 80};
  analogWrite(sigPin, pwm[phase]);
  
  int val = analogRead(sensorPin);
  
  int thresholds[] = {100, 150, 200, 250, 300};
  for (int i = 0; i < 5; i++) {
    digitalWrite(ledPins[i], val >= thresholds[i] ? HIGH : LOW);
  }
  
  Serial.print("P");
  Serial.print(phase);
  Serial.print(":");
  Serial.println(val);
  delay(20);
}