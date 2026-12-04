// auto watering - checks soil moisture and runs the pump when it gets too dry

const int sensorPin = A0;
const int relayPin = 3;

// calibration numbers from testing in loam soil
// dry soil read ~270, wet soil read ~400
const int fcReading = 300;   // field capacity
const int pwpReading = 280;  // wilting point

// MAD for beans is around 45-50%, change this for other plants
const float MAD = 0.5;

int threshold;

int readSensor() {
  // average a few readings since the sensor jumps around a bit
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(sensorPin);
    delay(10);
  }
  return total / 10;
}

void setup() {
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW);
  Serial.begin(9600);

  threshold = fcReading - (int)(MAD * (fcReading - pwpReading) + 0.5);  // 290 for beans
  Serial.print("threshold: ");
  Serial.println(threshold);
}

void loop() {
  int moisture = readSensor();
  Serial.print("moisture: ");
  Serial.println(moisture);

  if (moisture < threshold) {
    digitalWrite(relayPin, HIGH);  // pump on
    delay(3000);
    digitalWrite(relayPin, LOW);
    delay(30000);  // give the water time to soak in before checking again
  } else {
    delay(10000);
  }
}
