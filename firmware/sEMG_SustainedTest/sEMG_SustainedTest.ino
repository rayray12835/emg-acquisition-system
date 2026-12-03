// Fake sEMG signal generator - sustained contractions
// Pin 9 = electrode+, Pin 10 = electrode- (stays LOW)
// Cycles through 4 phases, 10 seconds each:
// Phase 0: Rest
// Phase 1: Light sustained contraction
// Phase 2: Medium sustained contraction
// Phase 3: Hard sustained contraction

const int sigPin = 9;
const int refPin = 10;
const int sensorPin = A0;
const int ledPins[] = {2, 3, 4, 5, 6};
const int numLEDs = 5;
int thresholds[] = {50, 100, 200, 270, 310};
unsigned long startTime;

void setup() {
  Serial.begin(9600);
  pinMode(sigPin, OUTPUT);
  pinMode(refPin, OUTPUT);
  digitalWrite(refPin, LOW);
  
  for (int i = 0; i < numLEDs; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
  startTime = millis();
}

void loop() {
  unsigned long elapsed = millis() - startTime;
  int phase = (elapsed / 10000) % 4;
  
  int pwmVal;
  switch (phase) {
    case 0: pwmVal = 128; break;       // Rest - flat DC
    case 1: pwmVal = 128 + 20; break;  // Light - small offset
    case 2: pwmVal = 128 + 50; break;  // Medium - medium offset
    case 3: pwmVal = 128 + 90; break;  // Hard - large offset
  }
  
  // Add small random noise to simulate real muscle tremor
  pwmVal += random(-3, 4);
  if (pwmVal < 0) pwmVal = 0;
  if (pwmVal > 255) pwmVal = 255;
  
  analogWrite(sigPin, pwmVal);
  
  // Read circuit output
  int adcValue = analogRead(sensorPin);
  
  // Drive LEDs
  for (int i = 0; i < numLEDs; i++) {
    if (adcValue >= thresholds[i]) {
      digitalWrite(ledPins[i], HIGH);
    } else {
      digitalWrite(ledPins[i], LOW);
    }
  }
  
  Serial.println(adcValue);
  delay(20);
}
