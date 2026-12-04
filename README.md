# Chasseurs de Watts – Séance 1

Projet de l'UE Optimisation des services basse consommation (M2).
Nous réalisons un capteur autonome sur Arduino Nano ESP32 qui enverra ses mesures
par LoRaWAN en consommant le moins possible. Ce dépôt est le carnet de bord du nœud :
code, relevés, notes et photos, avec tout l'historique.

## Membres
- Annaëlle Paolini
- Théleïsya Thomas
- Mathis Simonetti

## Organisation du dépôt
| Dossier | Contenu |
|---|---|
| `firmware/` | un dossier par programme Arduino (`nom/nom.ino`) |
| `mesures/` | fiche de relevés et compte rendu (`S1_Fiche_CR.docx`) |
| `notes/` | recherches, sources, commandes utiles |
| `images/` | photos du montage et schémas |

## Matériel et compilation
- Carte : Arduino Nano ESP32, paquet « Arduino ESP32 Boards » (par Arduino)
- Shield Grove for Arduino Nano v1.3, interrupteur VCC sur **3V3**
- Bibliothèques : U8g2 (OLED), DHT sensor library d'Adafruit (DHT11)

## Règles de travail
- On commite **avant** de téléverser, et on note le hash court (`git log --oneline -1`)
  à côté de chaque valeur relevée sur la fiche.
- Messages de commit à l'impératif, moins de 60 caractères.
- Aucun secret (mot de passe, AppKey) dans le dépôt : ils vont dans `secrets.h`, ignoré par Git.
- `git pull` avant de commencer à travailler, `git push` après chaque commit.
