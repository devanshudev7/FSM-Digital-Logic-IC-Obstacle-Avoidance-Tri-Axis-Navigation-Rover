const int irSensors[3] = {2, 3, 4};
const int leds[3] = {8, 9, 10};

int output[3] = {0, 0, 0};

void setup() {
  for (int i = 0; i < 3; i++) {
    pinMode(irSensors[i], INPUT);
    pinMode(leds[i], OUTPUT);
  }
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < 3; i++) {
    if (digitalRead(irSensors[i]) == LOW) {
      output[i] = 1;
    }
    else {
      output[i] = 0;
    }
    digitalWrite(leds[i], output[i]);
  }

  Serial.print("S1: ");
  Serial.print(output[0]);
  Serial.print(" | S2: ");
  Serial.print(output[1]);
  Serial.print(" | S3: ");
  Serial.println(output[2]);
}