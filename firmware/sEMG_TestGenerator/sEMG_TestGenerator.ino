// Fake sEMG signal generator for full circuit testing
// Pin 9 = electrode+ (signal), Pin 10 = electrode- (reference/GND level)
// A0 reads the output from the analog circuit
// LEDs on pins 2-6

// Cycles through 4 phases, 10 seconds each:
// Phase 0: Rest (no contraction)
// Phase 1: Light contraction
// Phase 2: Medium contraction
// Phase 3: Hard contraction

const int sigPin = 9;
const int refPin = 10;
const int sensorPin = A0;
const int ledPins[] = {2, 3, 4, 5, 6};
const int numLEDs = 5;
int thresholds[] = {200, 400, 600, 800, 900};

int t = 0;

void setup() {
  Serial.begin(9600);
  pinMode(sigPin, OUTPUT);
  pinMode(refPin, OUTPUT);
  digitalWrite(refPin, LOW);  // reference stays low
  
  for (int i = 0; i < numLEDs; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void loop() {
  // Determine phase (each phase = 10 sec = 500 loops at 20ms)
  int phase = (t / 500) % 4;
  
  // Generate PWM on pin 9 based on phase
  // PWM creates a small AC voltage that the AD620 will amplify
  switch (phase) {
    case 0:  // Rest - no signal
      analogWrite(sigPin, 128);  // steady DC, no variation
      break;
    case 1:  // Light contraction - small PWM variation
      analogWrite(sigPin, 128 + 10 * sin(t * 0.3));
      break;
    case 2:  // Medium contraction - medium PWM variation
      analogWrite(sigPin, 128 + 30 * sin(t * 0.5));
      break;
    case 3:  // Hard contraction - large PWM variation
      analogWrite(sigPin, 128 + 60 * sin(t * 0.7));
      break;
  }
  
  // Read the actual circuit output on A0
  int adcValue = analogRead(sensorPin);
  
  // Drive LEDs
  for (int i = 0; i < numLEDs; i++) {
    if (adcValue >= thresholds[i]) {
      digitalWrite(ledPins[i], HIGH);
    } else {
      digitalWrite(ledPins[i], LOW);
    }
  }
  
  // Send to LabVIEW
  Serial.println(adcValue);
  
  t++;
  delay(20);
}
