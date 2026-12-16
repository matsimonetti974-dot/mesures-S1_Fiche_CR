// =====================================================================
// S1 · Partie 3 · Nœud local : OLED + DHT22 + LED d'alerte
// Membre 2 : Théléïsya
// Matériel : Arduino Nano ESP32 + Grove Shield Nano (interrupteur sur 3V3)
//   - OLED SSD1315 (0x3C)   -> hub I2C -> port I2C (A4/A5)
//   - DHT22 (Temp&Humi Pro) -> port D2
//   - Grove Blue LED        -> port D4
// Bibliothèques : U8g2 (oliver), DHT sensor library (Adafruit)
//                 + Adafruit Unified Sensor
// Règle d'alerte : si T > 28 °C ET H > 65 %HR -> la LED clignote
//                  (état « ALLUMEE »), sinon elle reste éteinte (« ETEINTE »).
// Affichage OLED + moniteur série (115200 bauds), avec la durée de lecture
// du DHT mesurée avec micros(). Ligne CSV par mesure pour le tour du bâtiment.
// =====================================================================
#include <Wire.h>
#include <U8g2lib.h>
#include <DHT.h>

// ---------- Réglages ----------
const char*    PRENOM        = "Membre 2 et 3";
const uint32_t PERIODE_MS    = 2000;   // période de lecture du DHT22 (>= 2 s)
const uint32_t CLIGNOTE_MS   = 250;    // demi-période de clignotement de la LED
const float    SEUIL_T       = 28.0;   // °C
const float    SEUIL_H       = 65.0;   // %HR

#define DHT_PIN   D6
#define DHT_TYPE  DHT22
#define LED_PIN   D4

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
DHT dht(DHT_PIN, DHT_TYPE);

uint32_t numMesure  = 0;
bool     alerte     = false;   // true = la LED doit clignoter
bool     ledNiveau  = false;   // niveau actuel de la broche LED

void setup() {
  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && millis() - t0 < 3000) {}   // n'attend pas indéfiniment (batterie)

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  u8g2.begin();
  u8g2.enableUTF8Print();
  dht.begin();

  Serial.println("# S1 partie 3 - noeud de Membre 2 et 3");
  Serial.println("n;t_ms;T_C;H_pct;LED;duree_DHT_us");
}

// Clignotement non bloquant : appelé à chaque tour de loop()
void gererLed() {
  static uint32_t dernierBasculement = 0;
  if (!alerte) {
    if (ledNiveau) { ledNiveau = false; digitalWrite(LED_PIN, LOW); }
    return;
  }
  if (millis() - dernierBasculement >= CLIGNOTE_MS) {
    dernierBasculement = millis();
    ledNiveau = !ledNiveau;
    digitalWrite(LED_PIN, ledNiveau ? HIGH : LOW);
  }
}

void loop() {
  gererLed();

  static uint32_t dernier = 0;
  if (millis() - dernier < PERIODE_MS) return;
  dernier = millis();
  numMesure++;

  // --- DHT22 : lecture forcée pour mesurer une vraie trame de 40 bits
  uint32_t t0 = micros();
  float h = dht.readHumidity(true);
  uint32_t dureeDht = micros() - t0;
  float t = dht.readTemperature(false, false);   // même trame, déjà en mémoire

  // --- Règle d'alerte (pas d'alerte si la lecture a échoué)
  alerte = !isnan(t) && !isnan(h) && (t > SEUIL_T) && (h > SEUIL_H);
  const char* etatLed = alerte ? "ALLUMEE" : "ETEINTE";

  // --- Moniteur série : ligne lisible + ligne CSV
  if (isnan(t) || isnan(h)) {
    Serial.printf("Lecture DHT echouee (NaN) | LED : %s | lecture DHT : %lu us\n",
                  etatLed, dureeDht);
  } else {
    Serial.printf("T = %.1f C | H = %.1f %%HR | LED : %s | lecture DHT : %lu us\n",
                  t, h, etatLed, dureeDht);
  }
  Serial.printf("%lu;%lu;%.1f;%.1f;%s;%lu\n",
                numMesure, millis(), t, h, etatLed, dureeDht);

  // --- OLED (bande jaune = 16 px du haut)
  char l1[24], l2[24], l3[24], l4[24];
  if (isnan(t) || isnan(h)) snprintf(l1, sizeof l1, "T  ---  H  ---");
  else                      snprintf(l1, sizeof l1, "T %.1f°C  H %.1f%%", t, h);
  snprintf(l2, sizeof l2, "LED : %s", etatLed);
  snprintf(l3, sizeof l3, "lect. DHT %lu us", dureeDht);
  snprintf(l4, sizeof l4, "seuils %.0f°C / %.0f%%", SEUIL_T, SEUIL_H);

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_7x14B_tf);
  u8g2.drawUTF8(0, 13, PRENOM);
  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.drawUTF8(0, 28, l1);
  u8g2.drawUTF8(0, 40, l2);
  u8g2.drawUTF8(0, 52, l3);
  u8g2.drawUTF8(0, 63, l4);
  u8g2.sendBuffer();
}