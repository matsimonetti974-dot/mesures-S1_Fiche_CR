// Test OLED : SSD1315 0,96" en I2C (0x3C), via le hub sur le port I2C du shield
#include <Wire.h>
#include <U8g2lib.h>

// Le SSD1315 est compatible avec le pilote SSD1306 de U8g2
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

void setup() {
  Serial.begin(115200);
  u8g2.begin();                      // I2C sur A4 (SDA) / A5 (SCL), adresse 0x3C
  Serial.println("OLED initialisé");
}

void loop() {
  u8g2.clearBuffer();

  // Bande jaune (16 premiers pixels en haut)
  u8g2.setFont(u8g2_font_ncenB10_tr);
  u8g2.drawStr(0, 12, "Chasseurs Watts");

  // Zone bleue
  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.drawStr(0, 30, "Groupe 1");
  u8g2.drawStr(0, 44, "Noeud S1 - OLED 0x3C");

  // Compteur en secondes : montre que la carte tourne
  char buf[24];
  snprintf(buf, sizeof(buf), "En marche : %lu s", millis() / 1000);
  u8g2.drawStr(0, 60, buf);

  u8g2.sendBuffer();
  delay(1000);
}