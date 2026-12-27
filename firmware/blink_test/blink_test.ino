void setup() {
  pinMode(2, OUTPUT);   // onboard LED on most ESP32 dev boards
  Serial.begin(115200);
}

void loop() {
  digitalWrite(2, HIGH);
  Serial.println("LED ON");
  delay(500);
  digitalWrite(2, LOW);
  Serial.println("LED OFF");
  delay(500);
}
