#include "LGFX_Config.h"
#include <HijelHID_BLEKeyboard.h>

HijelHID_BLEKeyboard keyboard("MacroPad", "DIY", 100);   // nom visible dans Windows

int  page = 1;
bool etaitConnecte = false;

// =====================================================================
//                          ACTIONS CLAVIER
// =====================================================================

// Ouvre une appli installée via la recherche Windows (Win+S)
void ouvrirAppli(const char* nom) {
  keyboard.tap(keyboard.keycodeFor('s'), KEY_MOD_LGUI);
  delay(800);
  keyboard.print(nom);
  delay(1000);
  keyboard.tap(KEY_RETURN);
}

// Lance une commande via Exécuter (Win+R)
void lancerCommande(const char* commande) {
  keyboard.tap(keyboard.keycodeFor('r'), KEY_MOD_LGUI);
  delay(600);
  keyboard.print(commande);
  delay(200);
  keyboard.tap(KEY_RETURN);
}

// =====================================================================
//                              DESSIN
// =====================================================================

void dessinerEtatBT() {
  uint32_t couleur = keyboard.isConnected() ? TFT_GREEN : TFT_RED;
  display.fillCircle(232, 12, 5, couleur);
}

void dessinerBarre(const char* titre, const char* texteBouton) {
  display.fillRect(0, 0, 320, 24, TFT_DARKGREY);

  display.setTextColor(TFT_WHITE);
  display.setTextSize(2);
  display.setTextDatum(middle_left);
  display.drawString(titre, 8, 12);

  display.fillRoundRect(250, 2, 66, 20, 5, TFT_NAVY);
  display.setTextSize(1);
  display.setTextDatum(middle_center);
  display.drawString(texteBouton, 283, 12);

  dessinerEtatBT();
}

void dessinerPage1() {
  display.fillScreen(TFT_WHITE);
  dessinerBarre("PAGE 1", "MODE");

  // ---- Fonds des touches (gris) ----
  display.fillRoundRect(4,   28,  101, 102, 10, TFT_DARKGREY);  // YouTube
  display.fillRoundRect(109, 28,  101, 102, 10, TFT_DARKGREY);  // Calendar
  display.fillRoundRect(214, 28,  101, 102, 10, TFT_DARKGREY);  // Notion
  display.fillRoundRect(4,   134, 101, 102, 10, TFT_DARKGREY);  // Deezer
  display.fillRoundRect(109, 134, 66,  102, 10, TFT_DARKGREY);  // Play/Stop
  display.fillRoundRect(179, 134, 66,  102, 10, TFT_DARKGREY);  // Mute
  display.fillRoundRect(249, 134, 66,  102, 10, TFT_DARKGREY);  // Next

  // ---- YouTube (rouge) ----
  display.fillRoundRect(29, 51, 50, 34, 8, TFT_RED);
  display.fillTriangle(47, 58, 47, 78, 64, 68, TFT_WHITE);

  // ---- Calendar (blanc) ----
  display.fillRoundRect(139, 50, 40, 38, 4, TFT_WHITE);
  display.fillRect(139, 50, 40, 10, TFT_LIGHTGREY);
  display.fillRect(147, 45, 4, 10, TFT_WHITE);
  display.fillRect(167, 45, 4, 10, TFT_WHITE);

  // ---- Notion (blanc) ----
  display.fillRoundRect(244, 48, 40, 40, 6, TFT_WHITE);

  // ---- Deezer (barres violettes) ----
  display.fillRect(31, 180, 6, 12, TFT_PURPLE);
  display.fillRect(41, 168, 6, 24, TFT_PURPLE);
  display.fillRect(51, 156, 6, 36, TFT_PURPLE);
  display.fillRect(61, 172, 6, 20, TFT_PURPLE);
  display.fillRect(71, 182, 6, 10, TFT_PURPLE);

  // ---- Play / Stop ----
  display.fillTriangle(127, 159, 127, 189, 145, 174, TFT_WHITE);
  display.fillRect(149, 159, 5, 30, TFT_WHITE);
  display.fillRect(157, 159, 5, 30, TFT_WHITE);

  // ---- Mute ----
  display.fillRect(197, 167, 8, 14, TFT_WHITE);
  display.fillTriangle(205, 167, 216, 157, 216, 191, TFT_WHITE);
  display.fillTriangle(205, 167, 205, 181, 216, 191, TFT_WHITE);
  display.drawLine(220, 167, 232, 181, TFT_WHITE);
  display.drawLine(221, 167, 233, 181, TFT_WHITE);
  display.drawLine(220, 181, 232, 167, TFT_WHITE);
  display.drawLine(221, 181, 233, 167, TFT_WHITE);

  // ---- Next ----
  display.fillTriangle(266, 159, 266, 189, 281, 174, TFT_WHITE);
  display.fillTriangle(281, 159, 281, 189, 296, 174, TFT_WHITE);
  display.fillRect(296, 159, 4, 30, TFT_WHITE);

  // ---- Textes dans les icônes ----
  display.setTextDatum(middle_center);
  display.setTextColor(TFT_DARKGREY);
  display.setTextSize(2);
  display.drawString("31", 159, 74);
  display.setTextSize(3);
  display.drawString("N", 264, 69);

  // ---- Noms des touches ----
  display.setTextColor(TFT_WHITE);
  display.setTextSize(2);
  display.drawString("YouTube",  54,  115);
  display.drawString("Calendar", 159, 115);
  display.drawString("Notion",   264, 115);
  display.drawString("Deezer",   54,  221);
  display.setTextSize(1);
  display.drawString("PLAY/STOP", 142, 221);
  display.drawString("MUTE",      212, 221);
  display.drawString("NEXT",      282, 221);
}

void dessinerPage2() {
  display.fillScreen(TFT_WHITE);
  dessinerBarre("PAGE 2", "RETOUR");
}

// =====================================================================
//                         DÉTECTION DES ZONES
// =====================================================================

// true si le point (x, y) est dans le rectangle (zx, zy, largeur, hauteur)
bool dansZone(int32_t x, int32_t y, int zx, int zy, int largeur, int hauteur) {
  return x >= zx && x < zx + largeur && y >= zy && y < zy + hauteur;
}

void actionPage1(int32_t x, int32_t y) {
  if (!keyboard.isConnected()) return;   // rien à faire sans Bluetooth

  if      (dansZone(x, y, 4,   28,  101, 102)) lancerCommande("chrome https://www.youtube.com"); // YouTube
  else if (dansZone(x, y, 109, 28,  101, 102)) ouvrirAppli("notion calendar");                  // Calendar
  else if (dansZone(x, y, 214, 28,  101, 102)) ouvrirAppli("notion");                           // Notion
  else if (dansZone(x, y, 4,   134, 101, 102)) ouvrirAppli("deezer");                           // Deezer
  else if (dansZone(x, y, 109, 134, 66,  102)) keyboard.tap(MEDIA_PLAY_PAUSE);                  // Play/Stop
  else if (dansZone(x, y, 179, 134, 66,  102)) keyboard.tap(MEDIA_MUTE);                        // Mute
  else if (dansZone(x, y, 249, 134, 66,  102)) keyboard.tap(MEDIA_NEXT_TRACK);                  // Next
}

// =====================================================================
//                            SETUP / LOOP
// =====================================================================

void setup(void) {
  Serial.begin(115200);

  display.init();
  display.setRotation(1);
  display.setBrightness(100);

  keyboard.begin();
  keyboard.setKeyboardLayout(HIDLayout_French);   // PC en AZERTY

  dessinerPage1();
}

void loop(void) {
  int32_t x;
  int32_t y;

  // Mise à jour du voyant Bluetooth quand l'état change
  bool connecte = keyboard.isConnected();
  if (connecte != etaitConnecte) {
    etaitConnecte = connecte;
    dessinerEtatBT();
  }

  if (display.getTouch(&x, &y)) {
    x = 319 - x;   // le tactile est en miroir horizontal : on le remet dans le bon sens
    Serial.printf("x = %d , y = %d\n", x, y);   // aide au réglage (peut être supprimé)

    if (x >= 240 && y < 24) {                 // bouton MODE / RETOUR
      if (page == 1) {
        page = 2;
        dessinerPage2();
      } else {
        page = 1;
        dessinerPage1();
      }
    } else if (page == 1) {
      actionPage1(x, y);
    }

    // On attend que le stylet soit relevé : 1 appui = 1 action
    while (display.getTouch(&x, &y)) {
      delay(10);
    }
    delay(50);
  }
}