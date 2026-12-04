#include <Wire.h>

void setup() {
  Serial.begin(115200);
  delay(2000);          // laisse le temps au moniteur série de s'ouvrir
  Wire.begin();
  Serial.println("Scan I2C...");
  int n = 0;
  for (byte adr = 1; adr < 127; adr++) {
    Wire.beginTransmission(adr);
    if (Wire.endTransmission() == 0) {
      Serial.print("Trouve : 0x");
      Serial.println(adr, HEX);
      n++;
    }
  }
  Serial.print(n);
  Serial.println(" peripherique(s)");
}

void loop() {}
