// Pont serie : moniteur serie (USB) <-> LoRa-E5 (port UART du shield, broches RX0/TX1)
#define E5_BAUD 9600

void setup() {
  Serial.begin(115200);                              // USB vers le Mac
  Serial1.begin(E5_BAUD, SERIAL_8N1, D0, D1);        // RX = D0 (RX0), TX = D1 (TX1)
  delay(1000);
  Serial.println("Pont serie pret. Tapez AT");
}

void loop() {
  while (Serial.available())  Serial1.write(Serial.read());   // Mac -> E5
  while (Serial1.available()) Serial.write(Serial1.read());   // E5 -> Mac
}
