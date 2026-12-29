constexpr int BUTTON_PIN = 0;
int previous = HIGH;
void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  previous = digitalRead(BUTTON_PIN);
  Serial.println("Ready: tap BOOT while running");
}
void loop() {
  int state = digitalRead(BUTTON_PIN);
  if (state != previous) {
    delay(30);
    state = digitalRead(BUTTON_PIN);
    if (state != previous) {
      Serial.println(state == LOW ? "BOOT pressed" : "BOOT released");
      previous = state;
    }
  }
  delay(10);
}
