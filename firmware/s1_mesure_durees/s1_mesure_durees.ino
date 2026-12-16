// =====================================================================
// S1 · Mesure des durées réelles (tableau « Durées réelles » de la fiche)
// Membre 2 : Théléïsya
// Mesure avec micros() :
//   1) le rafraîchissement de l'OLED (sendBuffer), moyenne sur 10 essais
//   2) la réponse du LoRa-E5 à "AT" (port UART du shield = Serial0, 9600 bauds)
//   3) le réveil de deep sleep jusqu'à setup()
// Déroulement : mesures 1 et 2 -> affichage 15 s -> deep sleep 2 s -> réveil
//               -> mesure 3 -> affichage de tout (OLED + moniteur série).
// Matériel : OLED sur I2C (hub), Wio-E5 sur UART, DHT22 sur D2, LED sur D4.
// =====================================================================
#include <Wire.h>
#include <U8g2lib.h>
#include <sys/time.h>
#include "esp_sleep.h"

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

const uint64_t DUREE_SOMMEIL_US = 2000000ULL;   // 2 s de deep sleep

// Variables gardées en mémoire RTC pendant le deep sleep
RTC_DATA_ATTR uint32_t oledMoyUs   = 0;
RTC_DATA_ATTR int32_t  atUs        = -1;        // -1 = pas de réponse
RTC_DATA_ATTR int64_t  tEndormiUs  = 0;         // heure RTC au moment de dormir

int64_t heureRtcUs() {                // horloge RTC : continue pendant le deep sleep
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (int64_t)tv.tv_sec * 1000000LL + tv.tv_usec;
}

void ecranTexte(const char* a, const char* b, const char* c, const char* d) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.drawUTF8(0, 12, a);
  u8g2.drawUTF8(0, 28, b);
  u8g2.drawUTF8(0, 44, c);
  u8g2.drawUTF8(0, 60, d);
  u8g2.sendBuffer();
}

void setup() {
  uint32_t microsDebutSetup = micros();   // TOUT EN PREMIER : temps écoulé depuis
                                          // le démarrage du programme
  int64_t heureReveil = heureRtcUs();
  bool reveilDeepSleep = (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_TIMER);

  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && millis() - t0 < 4000) {}   // l'USB se reconnecte après le réveil
  u8g2.begin();
  u8g2.enableUTF8Print();

  if (!reveilDeepSleep) {
    // ---------------- 1) Rafraîchissement de l'OLED ----------------
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x12_tf);
    u8g2.drawUTF8(0, 12, "Mesure OLED...");
    uint32_t somme = 0;
    for (int i = 0; i < 10; i++) {
      uint32_t d = micros();
      u8g2.sendBuffer();                       // envoi des 1024 octets en I2C
      somme += micros() - d;
    }
    oledMoyUs = somme / 10;

    // ---------------- 2) Réponse du LoRa-E5 à AT ----------------
    Serial0.begin(9600);
    delay(200);
    while (Serial0.available()) Serial0.read();   // vide le tampon
    String rep = "";
    uint32_t d = micros();
    Serial0.print("AT\r\n");
    atUs = -1;
    while (micros() - d < 1000000UL) {            // attend 1 s au plus
      while (Serial0.available()) rep += (char)Serial0.read();
      if (rep.indexOf("OK") >= 0) { atUs = micros() - d; break; }
    }

    Serial.println("=== Mesures avant deep sleep ===");
    Serial.printf("Rafraichissement OLED : %lu us (moyenne de 10)\n", oledMoyUs);
    if (atUs >= 0) Serial.printf("Reponse LoRa-E5 a AT : %ld us (reponse : %s)\n", atUs, rep.c_str());
    else           Serial.printf("Reponse LoRa-E5 a AT : aucune reponse en 1 s (recu : '%s')\n", rep.c_str());

    char l2[24], l3[24];
    snprintf(l2, sizeof l2, "OLED : %lu us", oledMoyUs);
    if (atUs >= 0) snprintf(l3, sizeof l3, "AT : %ld us", atUs);
    else           snprintf(l3, sizeof l3, "AT : pas de reponse");
    ecranTexte("Mesures 1 et 2 :", l2, l3, "Deep sleep dans 15 s");
    delay(15000);                                 // le temps de recopier

    // ---------------- 3) Départ en deep sleep ----------------
    Serial.println("Deep sleep 2 s... (le port USB va se deconnecter)");
    Serial.flush();
    ecranTexte("Deep sleep 2 s...", "", "", "");
    esp_sleep_enable_timer_wakeup(DUREE_SOMMEIL_US);
    tEndormiUs = heureRtcUs();
    esp_deep_sleep_start();                       // le programme s'arrête ici
  }

  // ---------------- Réveil : mesure 3 ----------------
  int64_t totalUs   = heureReveil - tEndormiUs;              // sommeil + réveil
  int64_t reveilUs  = totalUs - (int64_t)DUREE_SOMMEIL_US;   // réveil seul (estimé)

  Serial.println("=== Resultats complets ===");
  Serial.printf("Rafraichissement OLED : %lu us\n", oledMoyUs);
  if (atUs >= 0) Serial.printf("Reponse LoRa-E5 a AT : %ld us\n", atUs);
  else           Serial.println("Reponse LoRa-E5 a AT : aucune reponse en 1 s");
  Serial.printf("micros() a l'entree de setup() : %lu us\n", microsDebutSetup);
  Serial.printf("Reveil estime par l'horloge RTC : %lld us (total %lld us - 2 s de sommeil)\n",
                reveilUs, totalUs);

  char l1[24], l2[24], l3[24], l4[24];
  snprintf(l1, sizeof l1, "OLED %lu us", oledMoyUs);
  if (atUs >= 0) snprintf(l2, sizeof l2, "AT %ld us", atUs);
  else           snprintf(l2, sizeof l2, "AT pas de reponse");
  snprintf(l3, sizeof l3, "setup() a %lu us", microsDebutSetup);
  snprintf(l4, sizeof l4, "RTC : %lld ms", reveilUs / 1000);
  ecranTexte(l1, l2, l3, l4);
}

void loop() {
  // Résultats affichés en continu. Appuyer sur reset pour refaire les mesures.
}
