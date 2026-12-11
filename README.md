# macropad_esp32_diy

Stream Deck DIY : macropad tactile Bluetooth sur ESP32 avec écran 2,8".

Un écran tactile posé sur le bureau qui se comporte comme un **clavier Bluetooth** : chaque touche à l'écran lance une application ou contrôle la musique sur un PC Windows, sans aucun logiciel à installer côté PC.

---

## Fonctionnalités

- **7 touches tactiles** avec icônes dessinées en vectoriel :

  | Touche | Action |
  |---|---|
  | YouTube | ouvre YouTube dans Chrome (Win+R) |
  | Calendar | ouvre Notion Calendar (recherche Windows) |
  | Notion | ouvre Notion (recherche Windows) |
  | Deezer | ouvre Deezer (recherche Windows) |
  | Play / Stop | lecture / pause |
  | Mute | coupe / remet le son |
  | Next | morceau suivant |

- **Barre du haut** avec titre de page, voyant Bluetooth (🟢 connecté / 🔴 déconnecté) et bouton **MODE** pour passer à une 2ᵉ page (avec bouton **RETOUR**).
- **Clavier AZERTY** pris en charge pour le texte tapé (commandes, recherches).
- Reconnu par Windows comme un clavier Bluetooth standard nommé **« MacroPad »**.

---

## Matériel

| Élément | Détail |
|---|---|
| Carte | « 2.8inch ESP32-32E Display » (LCDWiki **E32R28T**), vendue notamment par diymore |
| Microcontrôleur | ESP32-D0WD-V3 (double cœur 240 MHz, Wi-Fi + Bluetooth) |
| Écran | 2,8" 320 × 240, contrôleur **ILI9341V** (SPI) |
| Tactile | résistif, contrôleur **XPT2046** (SPI séparé) |
| Alimentation | USB-C 5 V |

Aucun câblage : l'ESP32, l'écran et le tactile sont déjà sur la même carte.

### Brochage utilisé

| Fonction | GPIO |
|---|---|
| Écran — SCK / MOSI / MISO | 14 / 13 / 12 |
| Écran — CS / DC | 15 / 2 |
| Écran — RESET | partagé avec EN (pas de GPIO) |
| Rétroéclairage | 21 |
| Tactile — SCK / MOSI / MISO | 25 / 32 / 39 |
| Tactile — CS / IRQ | 33 / 36 |

Source : documentation LCDWiki de la carte (page « 2.8inch ESP32-32E Display »).

---

## Installation

### Arduino IDE

1. Installer le core **ESP32 by Espressif** (testé avec la version 3.3.12).
2. Installer les bibliothèques via le Gestionnaire de bibliothèques :
   - **LovyanGFX** (écran + tactile)
   - **HijelHID_BLEKeyboard** (clavier Bluetooth), qui installe aussi **NimBLE-Arduino**
3. Réglages du menu **Outils** :

   | Réglage | Valeur |
   |---|---|
   | Carte | ESP32 Dev Module |
   | Flash Mode | DIO |
   | Flash Frequency | 40 MHz |
   | Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
   | Upload Speed | 115200 |

4. Ouvrir `macropad_esp32_diy.ino` et téléverser.
   > Sur cette carte, maintenir le bouton **BOOT** enfoncé pendant `Connecting...` pour que le téléversement réussisse.

### Appairage avec Windows

Paramètres → Bluetooth et appareils → Ajouter un appareil → Bluetooth → **MacroPad**.
Le voyant de la barre du haut passe au vert.

---

## Structure du dépôt

```
macropad_esp32_diy/
├── macropad_esp32_diy.ino   ← programme principal (dessin, tactile, actions)
├── LGFX_Config.h            ← configuration de la carte (écran, tactile, rétroéclairage)
├── LICENSE
└── README.md
```

---

## Interface

L'écran est utilisé en paysage (320 × 240), avec 4 px d'espace entre les éléments :

| Zone | x | y | largeur | hauteur |
|---|---|---|---|---|
| Barre du haut | 0 | 0 | 320 | 24 |
| YouTube | 4 | 28 | 101 | 102 |
| Calendar | 109 | 28 | 101 | 102 |
| Notion | 214 | 28 | 101 | 102 |
| Deezer | 4 | 134 | 101 | 102 |
| Play / Stop | 109 | 134 | 66 | 102 |
| Mute | 179 | 134 | 66 | 102 |
| Next | 249 | 134 | 66 | 102 |

---

## Journal de développement

### 1. Mise en route de la carte
- Carte branchée au PC, test de communication avec l'exemple **GetChipID** dans le Moniteur série.
- Création du dépôt GitHub et clonage dans le dossier des croquis Arduino.

### 2. Problèmes de téléversement
- Erreur `Invalid head of packet (0x65)` : le reset automatique de la carte ne la fait pas passer en mode téléchargement.
- **Solution :** maintenir le bouton **BOOT** pendant la connexion, et baisser la vitesse de téléversement à 115200.

### 3. Organisation des fichiers
- Fichier nommé `.ino.ino` (extension cachée par Windows), ce qui a créé un sous-dossier en trop.
- **Solution :** affichage des extensions dans l'Explorateur, et sketch remis à la racine du dépôt (nom du `.ino` = nom du dossier).
- Configuration de la carte isolée dans `LGFX_Config.h`.

### 4. Écran
- Configuration de LovyanGFX à partir de l'exemple officiel `2_user_setting`, avec les broches de la doc LCDWiki.
- Petit programme de test de la bibliothèque (couleurs, texte, rotation).

### 5. Tactile
- Programme de test de `getTouch(&x, &y)` pour relever les coordonnées des 4 coins et du centre.
- Constat : (0, 0) en haut à gauche, X de 0 à 320, Y de 0 à 240 en paysage, précision d'environ ±10 px sur les bords.

### 6. Conception de l'interface
- Schéma papier de la disposition : 3 grandes touches en haut, Deezer + 3 touches multimédia en bas.
- Calcul des dimensions de chaque rectangle, avec 4 px d'espace (voir le tableau « Interface »).
- Premiers essais de dessin avec `fillRoundRect`.

### 7. Icônes
- Icônes dessinées en vectoriel (rectangles, triangles, lignes), sans logos officiels.
- Dessin des icônes réalisé avec l'aide de Claude (assistant IA), pour gagner du temps.

### 8. Pages et navigation
- Ajustements des dimensions et des couleurs.
- Ajout d'une barre du haut avec un bouton **MODE** qui ouvre une 2ᵉ page vierge, et un bouton **RETOUR**.
- Code réorganisé en fonctions : `dessinerBarre()`, `dessinerPage1()`, `dessinerPage2()`.

### 9. Clavier Bluetooth et actions
- Utilisation de la bibliothèque HijelHID_BLEKeyboard, avec la disposition AZERTY française.
- Lancement des applis par la recherche Windows (Win+S) ou Exécuter (Win+R), contrôle de la musique par les touches multimédia.
- **Problème :** les touches de gauche déclenchaient les actions de droite, et inversement. Le tactile était en miroir horizontal.
- **Solution :** inversion de l'axe X dans le code (`x = 319 - x`).

---

## Pistes d'amélioration

- Remplir la page 2 (nouveaux raccourcis).
- Retour visuel quand une touche est appuyée.
- Volume à 50 % / 100 %, touche Précédent, ouverture de Chrome.
- Fonctionnement sur batterie (la carte a une prise pour batterie lithium).

---

## Crédits

- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) : affichage et tactile.
- [HijelHID_BLEKeyboard](https://github.com/HijelHub/HijelHID_BLEKeyboard) (licence Apache 2.0) et [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino) : clavier Bluetooth.
- Documentation matérielle : LCDWiki, « 2.8inch ESP32-32E Display ».
- Développement accompagné par Claude (Anthropic) pour le guidage, le débogage et une partie du code.

## Licence

Projet sous licence MIT : voir [LICENSE](LICENSE).
