// S2 partie 7 : temps jusqu'au premier fix du GPS Air530 (port D2 du shield)
#include <TinyGPSPlus.h>

TinyGPSPlus gps;
TinyGPSCustom satsVusGPS(gps, "GPGSV", 3);   // satellites GPS visibles
TinyGPSCustom satsVusBD(gps, "BDGSV", 3);    // satellites BeiDou visibles
HardwareSerial SerialGPS(2);                 // second UART materiel (Serial1 = LoRa-E5)

unsigned long t0;
bool fixTrouve = false;
unsigned long dernierAffichage = 0;

void setup() {
  Serial.begin(115200);
  SerialGPS.begin(9600, SERIAL_8N1, D2, D3); // RX = D2 (TX du GPS), TX = D3
  t0 = millis();                             // instant zero = mise sous tension
  delay(1000);
  Serial.println("GPS demarre, recherche des satellites...");
}

void loop() {
  while (SerialGPS.available()) gps.encode(SerialGPS.read());

  if (!fixTrouve && gps.location.isValid()) {
    fixTrouve = true;
    Serial.print(">>> PREMIER FIX en ");
    Serial.print((millis() - t0) / 1000.0, 1);
    Serial.println(" s <<<");
  }

  if (millis() - dernierAffichage >= 5000) {   // un bilan toutes les 5 s
    dernierAffichage = millis();
    Serial.print("t = "); Serial.print((millis() - t0) / 1000);
    Serial.print(" s | car = "); Serial.print(gps.charsProcessed());
    Serial.print(" | utilises = "); Serial.print(gps.satellites.isValid() ? gps.satellites.value() : 0);
    Serial.print(" | vus GPS = "); Serial.print(satsVusGPS.value());
    Serial.print(" | vus BeiDou = "); Serial.print(satsVusBD.value());
    Serial.print(" | erreurs = "); Serial.print(gps.failedChecksum());
    Serial.print(" | HDOP = "); Serial.print(gps.hdop.isValid() ? gps.hdop.hdop() : 99.9, 1);
    if (gps.location.isValid()) {
      Serial.print(" | lat = "); Serial.print(gps.location.lat(), 6);
      Serial.print(" | lon = "); Serial.print(gps.location.lng(), 6);
    } else {
      Serial.print(" | pas de fix");
    }
    Serial.println();
  }
}
