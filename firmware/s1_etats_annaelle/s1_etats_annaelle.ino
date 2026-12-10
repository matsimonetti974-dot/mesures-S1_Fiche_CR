// Partie 4 : enchaine 6 etats de consommation, DUREE_S secondes chacun.
// La LED clignote N fois au debut de l'etat N.
#include <Wire.h>
#include <U8g2lib.h>
#include "esp_sleep.h"

#define DUREE_S 20
#define E5_BAUD 9600

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
RTC_DATA_ATTR int etat = 1;   // en memoire RTC : conservee pendant le deep sleep

void clignote(int n) {
  pinMode(LED_BUILTIN, OUTPUT);
  for (int i = 0; i < n; i++) {
    digitalWrite(LED_BUILTIN, HIGH); delay(150);
    digitalWrite(LED_BUILTIN, LOW);  delay(250);
  }
}

uint32_t testAT() {  // duree de reponse du LoRa-E5 a "AT", en us (0 = pas de reponse)
  while (Serial1.available()) Serial1.read();
  uint32_t t0 = micros();
  Serial1.print("AT\r\n");
  String r;
  while (micros() - t0 < 500000UL) {
    while (Serial1.available()) r += (char)Serial1.read();
    if (r.indexOf("OK") >= 0) return micros() - t0;
  }
  return 0;
}

void dormir(uint32_t s) { esp_sleep_enable_timer_wakeup((uint64_t)s * 1000000ULL); }

void setup() {
  uint32_t tSetup = micros();               // temps ecoule depuis le demarrage du programme
  Serial.begin(115200);
  Serial1.begin(E5_BAUD, SERIAL_8N1, D0, D1);
  Wire.begin();
  oled.begin();
  delay(2000);                              // laisse l'USB se reconnecter apres un deep sleep
  Serial.printf("\n--- setup() : cause du reveil = %d, etat = %d, micros() a l'entree de setup = %lu us\n",
                (int)esp_sleep_get_wakeup_cause(), etat, tSetup);
  Serial1.print("AT\r\n"); delay(100);      // reveille le LoRa-E5 s'il etait en veille
}

void loop() {
  clignote(etat);
  uint32_t t0 = millis();
  switch (etat) {
    case 1: {
      setCpuFrequencyMhz(240);
      oled.setPowerSave(0);
      oled.clearBuffer(); oled.setFont(u8g2_font_6x10_tf);
      oled.drawStr(0, 12, "Etat 1 : 240 MHz");
      oled.drawStr(0, 28, "boucle active, OLED on");
      uint32_t tO = micros(); oled.sendBuffer(); uint32_t dtOled = micros() - tO;
      uint32_t dtAT = testAT();
      Serial.printf("Etat 1 : 240 MHz, boucle active, OLED on | sendBuffer OLED = %lu us | reponse AT = %lu us\n",
                    dtOled, dtAT);
      while (millis() - t0 < DUREE_S * 1000UL) { }   // boucle active
      etat = 2; break;
    }
    case 2:
      Serial.println("Etat 2 : 240 MHz, boucle active, OLED en veille");
      oled.setPowerSave(1);
      while (millis() - t0 < DUREE_S * 1000UL) { }
      etat = 3; break;
    case 3:
      Serial.println("Etat 3 : 80 MHz, delay(), OLED en veille"); Serial.flush();
      setCpuFrequencyMhz(80);
      delay(DUREE_S * 1000UL);
      etat = 4; break;
    case 4:
      Serial.println("Etat 4 : light sleep"); Serial.flush();
      dormir(DUREE_S);
      esp_light_sleep_start();
      Serial.println("Retour de light sleep : le programme reprend JUSTE APRES esp_light_sleep_start()");
      etat = 5; break;
    case 5:
      Serial.println("Etat 5 : deep sleep (au reveil, la carte redemarre dans setup())"); Serial.flush();
      etat = 6;
      dormir(DUREE_S);
      esp_deep_sleep_start();
      break;
    case 6:
      Serial.println("Etat 6 : LoRa-E5 en veille (AT+LOWPOWER), puis deep sleep");
      Serial1.print("AT+LOWPOWER\r\n"); delay(200);
      while (Serial1.available()) Serial.write(Serial1.read());
      Serial.flush();
      etat = 1;
      dormir(DUREE_S);
      esp_deep_sleep_start();
      break;
  }
}
