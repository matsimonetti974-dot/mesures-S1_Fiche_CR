#include <Wire.h>
#include <U8g2lib.h>
#include <DHT.h>

#define PIN_DHT D2
#define PIN_SON A0

DHT dht(PIN_DHT, DHT11);
U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE); // SSD1315 compatible

// Niveau sonore : amplitude crete a crete sur une fenetre (unite arbitraire 0..4095)
int niveauSon(uint32_t fenetre_ms) {
  int mn = 4095, mx = 0;
  uint32_t t0 = millis();
  while (millis() - t0 < fenetre_ms) {
    int v = analogRead(PIN_SON);
    if (v < mn) mn = v;
    if (v > mx) mx = v;
  }
  return mx - mn;
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  oled.begin();
  analogReadResolution(12);
}

void loop() {
  uint32_t t0 = micros();
  float t = dht.readTemperature();   // vraie lecture du capteur
  float h = dht.readHumidity();      // valeur en cache
  uint32_t dtDht = micros() - t0;

  uint32_t t1 = micros();
  int son = niveauSon(50);
  uint32_t dtSon = micros() - t1;

  char l[32];
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x10_tf);
  oled.drawStr(0, 10, "Annaelle");
  snprintf(l, sizeof l, "T: %.1f C (%lu us)", t, dtDht);  oled.drawStr(0, 24, l);
  snprintf(l, sizeof l, "H: %.0f %%HR", h);                oled.drawStr(0, 36, l);
  snprintf(l, sizeof l, "Son: %d (%lu us)", son, dtSon);  oled.drawStr(0, 48, l);
  if (isnan(t)) oled.drawStr(0, 62, "Erreur DHT");
  oled.sendBuffer();

  Serial.printf("T=%.1f C  H=%.0f %%HR  son=%d  dtDHT=%lu us  dtSon=%lu us\n",
                t, h, son, dtDht, dtSon);
  delay(2000);
}
