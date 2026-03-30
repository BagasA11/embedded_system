// #include <ESP8266WiFi.h>  // Library WiFi (tidak dipakai di contoh ini, tapi biasanya default di NodeMCU)

void setup() {
  pinMode(LED_BUILTIN, OUTPUT); // LED bawaan NodeMCU
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW);   // LED ON (LOW = ON di NodeMCU)
  delay(1000);                      // tunggu 1 detik
  digitalWrite(LED_BUILTIN, HIGH);  // LED OFF
  delay(1000);                      // tunggu 1 detik
}
