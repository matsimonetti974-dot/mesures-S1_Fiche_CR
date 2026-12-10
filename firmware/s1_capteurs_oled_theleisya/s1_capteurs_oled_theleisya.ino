// =====================================================================
// S1 · Partie 3 · Nœud local : OLED + DHT22 + capteur supplémentaire
// Membre 2 : Théléïsya
// Matériel : Arduino Nano ESP32 + Grove Shield Nano (interrupteur sur 3V3)
//   - OLED SSD1315 (0x3C)  -> hub I2C -> port I2C (A4/A5)
//   - DHT22 (Temp&Humi Pro) -> port D2
//   - Capteur supplémentaire -> A0 (analogique) / D4 (numérique) / hub (I2C)
// Bibliothèques : U8g2 (oliver), DHT sensor library (Adafruit)
//                 + Adafruit Unified Sensor (installée avec la précédente)
// Affiche sur l'OLED ET le moniteur série (115200 bauds) :
//   prénom, T, H, grandeur 3, durée de lecture de chaque capteur (micros()).
// Le moniteur série reçoit aussi une ligne CSV par mesure, pour le tour du
// bâtiment : copier-coller dans un tableur.
// =====================================================================
#include <Wire.h>
#include <U8g2lib.h>
#include <DHT.h>

// ---------- Réglages ----------
const char*    PRENOM     = "Membre 2 et 3";
const uint32_t PERIODE_MS = 2000;   // période de lecture. Tester 1000 puis 500
                                    // pour voir ce qui se passe si on lit trop vite
#define DHT_PIN   D2
#define DHT_TYPE  DHT22

// ---------- Capteur supplémentaire : À ADAPTER quand il sera choisi ----------
const char* X_NOM   = "X";          // nom court de la grandeur, ex. "Lum", "CO2"
const char* X_UNITE = "?";          // unité, ex. "lx", "ppm", "dB"
#define X_PIN A0                    // si analogique

void initCapteurSup() {
  // ex. analogique : rien à faire. I2C : xxx.begin(); numérique : pinMode(...)
}

float lireCapteurSup() {
  // Tant que le capteur n'est pas choisi : renvoie NAN (affiché "---").
  // Exemple analogique : return analogReadMilliVolts(X_PIN);   // en mV
  return NAN;
}
// -----------------------------------------------------------------------------

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
DHT dht(DHT_PIN, DHT_TYPE);

uint32_t numMesure = 0;

void setup() {
  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && millis() - t0 < 3000) {}   // n'attend pas indéfiniment (batterie)

  u8g2.begin();
  u8g2.enableUTF8Print();
  dht.begin();
  initCapteurSup();

  Serial.println("# S1 partie 3 - noeud de Membre 2 et 3");
  Serial.println("n;t_ms;T_C;H_pct;X;duree_DHT_us;duree_X_us");
}

void loop() {
  static uint32_t dernier = 0;
  if (millis() - dernier < PERIODE_MS) return;
  dernier = millis();
  numMesure++;

  // --- DHT22 : lecture forcée (force = true) pour mesurer une vraie lecture.
  //     Sans "force", la bibliothèque renverrait la dernière valeur en mémoire
  //     si la lecture précédente date de moins de 2 s.
  uint32_t t0 = micros();
  float h = dht.readHumidity(true);           // déclenche la trame de 40 bits
  uint32_t dureeDht = micros() - t0;
  float t = dht.readTemperature(false, false); // même trame, déjà en mémoire

  // --- Capteur supplémentaire
  t0 = micros();
  float x = lireCapteurSup();
  uint32_t dureeX = micros() - t0;

  // --- Moniteur série (CSV ; séparateur ';' pour un tableur en français)
  Serial.printf("%lu;%lu;%.1f;%.1f;%.2f;%lu;%lu\n",
                numMesure, millis(), t, h, x, dureeDht, dureeX);

  // --- OLED (bande jaune = 16 px du haut)
  char l1[24], l2[24], l3[24], l4[24];
  if (isnan(t)) snprintf(l1, sizeof l1, "T  ---  H  ---");
  else          snprintf(l1, sizeof l1, "T %.1f°C  H %.1f%%", t, h);
  if (isnan(x)) snprintf(l2, sizeof l2, "%s  --- %s", X_NOM, X_UNITE);
  else          snprintf(l2, sizeof l2, "%s  %.1f %s", X_NOM, x, X_UNITE);
  snprintf(l3, sizeof l3, "lect. DHT %lu us", dureeDht);
  snprintf(l4, sizeof l4, "lect. %s %lu us", X_NOM, dureeX);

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