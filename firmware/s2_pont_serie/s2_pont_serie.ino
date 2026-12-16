// Pont série : moniteur série (USB) <-> Wio-E5 (port UART du shield, D0/D1)
void setup() {
  Serial.begin(115200);        // moniteur série, via l'USB
  while (!Serial) {}           // attend l'ouverture du moniteur
  Serial0.begin(9600);         // Wio-E5 : 9600 bauds, 8N1
  Serial.println("Pont série prêt. Tape AT puis Entrée.");
}

void loop() {
  while (Serial.available())  Serial0.write(Serial.read());   // PC -> module
  while (Serial0.available()) Serial.write(Serial0.read());   // module -> PC
}
