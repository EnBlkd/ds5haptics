// SPDX-License-Identifier: MPL-2.0
// lang/fr.h - Français (French)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangFrEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "Aucune DualSense trouvée.\n"
     " - Est-elle allumée ? Appuyez sur le bouton PS.\n"
     " - Est-elle appairée en Bluetooth dans les Paramètres Windows ?\n"
     " - Si vous utilisez HidHide : CE chemin de ds5haptics.exe est-il autorisé dans 'Applications' ?\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d n'existe pas (il y en a %zu).\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "Une DualSense est connectée, mais pas en Bluetooth (est-elle en USB ?). Débranchez le câble.\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "ATTENTION : %d manettes DualSense sont connectées en Bluetooth ; ds5haptics n'en utilise qu'une pour l'instant.\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "Utilisation de [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u octets)\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "ATTENTION : ce programme est fait pour le Bluetooth ; en USB, l'haptique passe par l'audio.\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "ATTENTION : le descripteur déclare des rapports de sortie de %u octets (< %zu). Le rapport 0x32 peut être rejeté.\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "Impossible d'ouvrir la manette (%s).\nFermez DSX, DS4Windows ou tout autre programme qui l'utilise.\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "ATTENTION : impossible de lire le rapport de fonctionnalité 0x05 (%s).\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "ATTENTION : échec du rapport 0x31 de la barre lumineuse (%s).\n"},
    {"  Win MUTED",
     "  Win MUET"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " niveau [%s]%s%s%s  tampon %4.1f ms  coupures %u"},
    {" CLIPS",
     " SATURE"},
    {"\nError writing report 0x32: %s\n",
     "\nErreur d'écriture du rapport 0x32 : %s\n"},
    {"No report could be sent. Try --setreport.\n",
     "Aucun rapport n'a pu être envoyé. Essayez --setreport.\n"},
    {"  failed ",
     "  échecs "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r envoyés %zu  échecs %zu  écriture %.2f/%.2f ms   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\nTerminé : %zu envoyés, %zu échecs, %zu en retard.\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "Lecture de %.2f s d'haptique (un rapport toutes les %.3f ms)%s. Ctrl+C pour arrêter.\n"},
    {" in a loop",
     " en boucle"},
    {"No DualSense found.\n",
     "Aucune DualSense trouvée.\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "Aucun rapport d'entrée reçu (%s). Bougez un stick et réessayez.\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "Rapports d'entrée : %d complets (0x31), %d basiques (0x01), %d autres. Dernier : 0x%02X -> %s\n"},
    {"full mode, OK",
     "mode complet, OK"},
    {"still in basic mode",
     "encore en mode basique"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "Si la barre lumineuse est passée au vert, l'écriture en Bluetooth fonctionne.\n"},
    {"No audio output devices found.\n",
     "Aucun périphérique de sortie audio trouvé.\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "Périphériques de sortie (ce qui y est joué peut être transformé en retour haptique) :\n"},
    {"   <- default",
     "   <- par défaut"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d n'existe pas. Utilisez 'ds5haptics sources' pour voir la liste.\n"},
    {"Could not capture audio from the selected output.\n",
     "Impossible de capturer l'audio de la sortie sélectionnée.\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "Intensité fixe à %.0f%% (AGC) | volume Windows %s | gain supplémentaire %.2f\n"},
    {"not compensated",
     "non compensé"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "Gain %.2f (AGC désactivé) | volume Windows %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "Passe-bas %s | gate %.3f | pré-tampon %.0f ms\n"},
    {"off",
     "désactivé"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "Lancez de la musique, une vidéo ou un jeu. Ctrl+C pour arrêter.\n"},
    {"Could not start in the background (%s).\n",
     "Impossible de démarrer en arrière-plan (%s).\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "ds5haptics tourne en arrière-plan (sans fenêtre).\n"
     "Journal : %s\n"
     "Pour l'arrêter : ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "ds5haptics est déjà lancé.\nCherchez l'icône de manette à côté de l'horloge."},
    {"ds5haptics is not running.\n",
     "ds5haptics n'est pas lancé.\n"},
    {"ds5haptics was asked to stop.\n",
     "L'arrêt de ds5haptics a été demandé.\n"},
    {"Could not open the registry.\n",
     "Impossible d'ouvrir le registre.\n"},
    {"Could not enable start with Windows.\n",
     "Impossible d'activer le lancement avec Windows.\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "Terminé : ds5haptics se lance désormais tout seul à l'ouverture de session Windows (sans fenêtre).\nSi vous déplacez le programme dans un autre dossier, relancez cette commande.\n"},
    {"Could not disable start with Windows.\n",
     "Impossible de désactiver le lancement avec Windows.\n"},
    {"Start with Windows disabled.\n",
     "Lancement avec Windows désactivé.\n"},
    {"Start with Windows: ON\n  %s\n",
     "Lancement avec Windows : ACTIVÉ\n  %s\n"},
    {"Start with Windows: off\n",
     "Lancement avec Windows : désactivé\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "HidHide n'est pas installé (HidHideCLI.exe introuvable).\n"},
    {"Hiding from games: %s\n",
     "Masquage pour les jeux : %s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "La DualSense n'a pas été trouvée en Bluetooth : allumez-la (bouton PS) et relancez 'ds5haptics hidhide-setup'.\nLe programme est tout de même autorisé dans HidHide.\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "HidHideCLI s'est terminé avec le code %d. Fermez la fenêtre de configuration de HidHide si elle est ouverte\net réessayez, ou configurez-le à la main (README).\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "Terminé : programme autorisé dans HidHide (%s)%s.\n"},
    {", Bluetooth controller hidden and hiding enabled",
     ", manette Bluetooth masquée et masquage activé"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "Éteignez puis rallumez la manette une fois pour que le changement prenne effet.\n"},
    {"Controller battery: %d%%%s\n",
     "Batterie de la manette : %d%%%s\n"},
    {" (fully charged)",
     " (charge complète)"},
    {" (charging)",
     " (en charge)"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "Impossible de lire la batterie (la manette n'a envoyé aucun rapport complet).\n"},
    {"Per-game profiles: %s\n",
     "Profils par jeu : %s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "Ouvert dans le Bloc-notes. Les changements s'appliquent tout seuls à l'enregistrement.\n"},
    {"Open it with Notepad yourself.\n",
     "Ouvrez-le vous-même avec le Bloc-notes.\n"},
    {"no instance path",
     "aucun chemin d'instance"},
    {"HidHide not installed",
     "HidHide non installé"},
    {"could not query HidHide",
     "impossible d'interroger HidHide"},
    {"already hidden",
     "déjà masquée"},
    {"was NOT hidden: hidden now (",
     "n'était PAS masquée : masquée maintenant ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "n'est PAS masquée et n'a pas pu l'être (la fenêtre HidHide est-elle ouverte ?)"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "ds5haptics est déjà lancé (peut-être en arrière-plan). Pour l'arrêter : ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "Impossible de démarrer Winsock.\n"},
    {"DualSense over Bluetooth with haptics",
     "DualSense en Bluetooth avec retour haptique"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "Raccourci \"ds5haptics\" créé dans le menu Démarrer (pour le rouvrir).\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "En attente de l'allumage de la DualSense (bouton PS)...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "ATTENTION : impossible de lire le rapport de fonctionnalité 0x%02X de la manette.\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] Le jeu a demandé le rapport de fonctionnalité 0x%02X : %s\n"},
    {"answered from cache",
     "répondu depuis le cache"},
    {"read from the controller",
     "lu sur la manette"},
    {"NOT available",
     "NON disponible"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] Le jeu a réglé le volume du haut-parleur de la manette sur %d (0x%02X)%s\n"},
    {" -> forced to maximum by the profile",
     " -> forcé au maximum par le profil"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] Sortie du jeu #%u (%zu octets)%s :\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — NON transmise (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] Erreur de transmission de la sortie à la manette : %s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] Le jeu a tenté d'écrire le rapport de fonctionnalité 0x%02X (%zu octets), ignoré :\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "ATTENTION : cette version n'a pas la prise en charge du haut-parleur (libopus manquant). Compilez avec build.bat, CMake étant installé.\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] Message UDP reçu mais non compris : %.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] Un mod DSX s'est connecté (UDP 6969) : %u gâchette(s), %u lumière(s).\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] Impossible d'ouvrir le port UDP 6969 (DSX est-il lancé ?). Les mods DSX ne fonctionneront pas avec ds5haptics.\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "Impossible d'ouvrir le port 3240 sur 127.0.0.1 (un autre programme USB/IP l'utilise-t-il ?).\n"},
    {"D-pad: move and change",
     "Croix : naviguer et modifier"},
    {"Circle or mic button: save and close",
     "Rond/bouton micro : enregistrer et fermer"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Manette Bluetooth reconnectée après %.1f s (%s).\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide : %s. Réglages du jeu renvoyés : %zu rapports.\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] Connexion à la manette Bluetooth perdue (%s). En attente de son retour...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] Après reconnexion : %d rapports complets (0x31), %d basiques (0x01)%s\n"},
    {" — STUCK IN BASIC MODE",
     " — BLOQUÉE EN MODE BASIQUE"},
    {"\nController battery: %d%%%s\n",
     "\nBatterie de la manette : %d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\nBatterie faible (%d%%) : le voyant du bouton micro va continuer de pulser.\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\nBatterie : le voyant du bouton micro est revenu à la normale (%d%%).\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\nATTENTION : impossible de démarrer l'encodeur Opus ; haptique uniquement.\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\nLumière écran : activée (image %dx%d).\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "Haut-parleur activé (expérimental) : haptique + son du haut-parleur dans le rapport 0x36 (Opus).\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "Mode direct : chaque rapport haptique (%d octets, %.1f ms) est envoyé dès que l'audio est là.\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "Serveur USB/IP en écoute sur 127.0.0.1:3240 (périphérique 1-1).\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "usbip.exe introuvable. Installez usbip-win2 ou attachez-le à la main avec :\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "Connexion via usbip-win2...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "usbip attach s'est terminé avec le code %d. S'il indique 'access denied', lancez ds5haptics en administrateur.\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4) : vibrations classiques, sans retour haptique ni gâchettes adaptatives"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360 : vibrations classiques, sans retour haptique ni gâchettes adaptatives"},
    {"PS5 (full DualSense)",
     "PS5 (DualSense complète)"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\nPassage de la manette virtuelle en mode %s...\n"},
    {"Virtual controller mode: %s.\n",
     "Mode de la manette virtuelle : %s.\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "Tant que ceci est ouvert, Windows voit la manette de compatibilité choisie.\nCtrl+C pour arrêter.\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "Tant que ceci est ouvert, Windows voit une DualSense filaire, avec haut-parleur.\n"
     "Le micro de la manette ne fonctionne PAS en Bluetooth : choisissez votre propre micro dans Discord et les autres applis.\n"
     "L'haptique native du jeu (canaux 3 et 4 du haut-parleur) est envoyée à la manette en Bluetooth.\n"
     "Si Windows choisit la manette comme sortie audio ou micro, ds5haptics rebascule sur celui que\n"
     "vous aviez (restore_audio dans ds5haptics.ini).\n"
     "Ctrl+C pour arrêter.\n"
     "Masquez la vraie manette Bluetooth avec HidHide pour que les jeux ne voient pas deux manettes.\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\nstats_hotkey = \"%s\" non compris ; pas de raccourci clavier.\n"},
    {"\nStart with Windows %s%s.\n",
     "\nLancement avec Windows %s%s.\n"},
    {"on",
     "activé"},
    {" (could not be changed)",
     " (n'a pas pu être modifié)"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\nProfil %s%s%s : mode %s, haut-parleur x%.1f, haptique x%.1f%s\n"},
    {" for ",
     " pour "},
    {", controller volume at maximum",
     ", volume de la manette au maximum"},
    {"game sound only",
     "son du jeu uniquement"},
    {"all Windows sound (this Windows can't capture a single program)",
     "tout le son de Windows (ce Windows ne peut pas capturer un seul programme)"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\nImpossible de capturer le son du jeu : ni haptique simulée ni haut-parleur.\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\nHaptique simulée%s à partir de : %s (sensibilité %d).\n"},
    {", plus the sound with voices on the speaker,",
     ", plus le son avec les voix sur le haut-parleur,"},
    {", plus high-pitched sounds on the speaker,",
     ", plus les sons aigus sur le haut-parleur,"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\nMenu des réglages : %zu changement(s) enregistré(s) dans ds5haptics.ini, dans %s.\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\nMenu des réglages : enregistrement dans ds5haptics.ini impossible ; les valeurs précédentes sont rétablies.\n"},
    {"\nController shaken: switching to %s mode",
     "\nManette secouée : passage en mode %s"},
    {" and saving it in the [%s] profile.\n",
     " et enregistrement dans le profil [%s].\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "Si le jeu ne détecte pas la manette, redémarrez-le.\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nWindows avait choisi la manette comme périphérique audio : retour à %s.\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini modifié : profils rechargés.\n"},
    {"\n%s closed: back to the general profile.\n",
     "\n%s fermé : retour au profil général.\n"},
    {"\nGame in the foreground: %s\n",
     "\nJeu au premier plan : %s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "Jeu sans profil : observation de son usage de la DualSense pendant que vous jouez (%u s d'utilisation de la manette ; les écrans de chargement ne comptent pas). Sinon, passage en mode %s.\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s utilise la DualSense : maintien du mode PS5.\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s n'utilise pas de manette : rien n'a changé.\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s n'a pas utilisé la DualSense en %u s de jeu : passage en mode %s"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     " et enregistrement dans ds5haptics.ini sous [%s].\n"},
    {" (could not save it in ds5haptics.ini).\n",
     " (enregistrement dans ds5haptics.ini impossible).\n"},
    {"virtual controller connected",
     "manette virtuelle connectée"},
    {"connecting the virtual controller...",
     "connexion de la manette virtuelle..."},
    {"waiting for usbip-win2",
     "attente de usbip-win2"},
    {"simulated",
     "simulé"},
    {"silent",
     "silencieux"},
    {"game sends none",
     "aucun envoi du jeu"},
    {"no audio",
     "aucun son"},
    {" | gaps %u%s",
     " | trous %u%s"},
    {" | speaker: Opus ERROR",
     " | haut-parleur : ERREUR Opus"},
    {" | speaker",
     " | haut-parleur"},
    {" | buffer %2.0fms dropouts %u",
     " | tampon %2.0fms coupures %u"},
    {"waiting",
     "en attente"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | mode %s | BT %s %3.0fHz%s | sorties %-5u%s | %s impacts %u haut-parleur %u      "},
    {"simulated haptics",
     "haptique simulée"},
    {"classic rumble",
     "vibrations classiques"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fHz%s | sorties %-5u%s | haptique [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\nFermeture de la manette virtuelle...\n"},
    {"ds5haptics — DualSense over Bluetooth with haptics\n"
     "\n"
     "Usage:\n"
     "  ds5haptics list                      List connected DualSense controllers\n"
     "  ds5haptics info                      Check full mode and writing (green light bar)\n"
     "  ds5haptics test sine [Hz] [sec]      Sine (default 150 Hz, 3 s)\n"
     "  ds5haptics test sweep [sec]          40-400 Hz sweep\n"
     "  ds5haptics test pulses [sec]         Taps alternating left/right\n"
     "  ds5haptics play file.wav             Play a WAV file as haptics\n"
     "  ds5haptics raw file.raw              Raw s8 stereo 3000 Hz (SAxense format)\n"
     "  ds5haptics sources                   List Windows audio outputs\n"
     "  ds5haptics live                      Turn whatever plays on the PC into haptics\n"
     "  ds5haptics virtual                   Create a virtual USB DualSense (needs usbip-win2)\n"
     "  ds5haptics background               Same as 'virtual --speaker', without a window\n"
     "  ds5haptics stop                      Stop the background instance\n"
     "  ds5haptics autostart on|off|status   Start by itself with Windows\n"
     "  ds5haptics hidhide-setup             Set up HidHide automatically\n"
     "  ds5haptics config                    Open per-game profiles (mode, speaker, haptics, battery)\n"
     "  ds5haptics battery                   Show the controller battery\n"
     "\n"
     "General options:\n"
     "  --device N      Use controller N from 'list'\n"
     "  --gain G        Extra gain (1.0; live without AGC: 2.0)\n"
     "  --ch L,R        Channels to use, from 1 (4-channel WAV: 3,4; live: 1,2)\n"
     "  --loop          Repeat the file until Ctrl+C\n"
     "  --setreport     Send with HidD_SetOutputReport instead of WriteFile\n"
     "  --seq           Experimental: number reports in the high nibble of byte 1\n"
     "  --no-lightbar   Do not change the light bar color\n"
     "  --lang CODE     Language: en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (default: the Windows language)\n"
     "\n"
     "'live' options:\n"
     "  --source N      Output to capture, from 'sources' (default: the default output)\n"
     "  --lowpass Hz    Low-pass to keep bass and hits (300; 0 = off)\n"
     "  --gate X        Below this level there is no vibration (0.001 with AGC, 0.01 without; 0 = off)\n"
     "  --latency ms    Pre-buffer: less = faster, more = fewer dropouts (25)\n"
     "  --level X       Fixed haptics intensity, 0.05-1.0 (0.9 = 90%%)\n"
     "  --agc-release ms  How fast it adapts when the volume drops (1000)\n"
     "  --no-agc        No fixed intensity: haptics follow the audio volume\n"
     "  --no-volcomp    Do not compensate the Windows volume\n"
     "\n"
     "'virtual' options:\n"
     "  --mode M        ps5, ps4 or xbox: how games see the controller (otherwise profiles decide)\n"
     "  --no-attach     Do not run 'usbip attach' (attach it by hand)\n"
     "  --wait          Wait for the controller to be turned on instead of exiting\n"
     "  --no-tray       No tray icon or stats panel\n"
     "  --log file      Write the output to a file (no status line)\n"
     "  --no-output     Diagnostics: do not forward game outputs to the controller\n"
     "  --no-haptics    Do not turn game audio into haptics\n"
     "  --strip-audio-flags  Diagnostics: do not forward the game's audio settings\n"
     "  --gain G        Native haptics gain (1.0)\n"
     "  --speaker       Experimental: the controller speaker sound too\n"
     "  --normal        Pre-buffered mode (the default is direct mode, with lower latency)\n"
     "  --report-bytes N  Experimental, direct mode: 32 = a report every 5.3 ms (default 64)\n"
     "  --latency ms    Pre-buffer for normal mode (20)\n",
     "ds5haptics — DualSense en Bluetooth avec retour haptique\n"
     "\n"
     "Utilisation :\n"
     "  ds5haptics list                      Lister les manettes DualSense connectées\n"
     "  ds5haptics info                      Vérifier le mode complet et l'écriture (barre lumineuse verte)\n"
     "  ds5haptics test sine [Hz] [sec]      Sinusoïde (par défaut 150 Hz, 3 s)\n"
     "  ds5haptics test sweep [sec]          Balayage 40-400 Hz\n"
     "  ds5haptics test pulses [sec]         Coups alternés gauche/droite\n"
     "  ds5haptics play file.wav             Lire un fichier WAV en retour haptique\n"
     "  ds5haptics raw file.raw              Brut s8 stéréo 3000 Hz (format SAxense)\n"
     "  ds5haptics sources                   Lister les sorties audio de Windows\n"
     "  ds5haptics live                      Transformer en retour haptique tout ce que joue le PC\n"
     "  ds5haptics virtual                   Créer une DualSense USB virtuelle (nécessite usbip-win2)\n"
     "  ds5haptics background               Comme 'virtual --speaker', sans fenêtre\n"
     "  ds5haptics stop                      Arrêter l'instance en arrière-plan\n"
     "  ds5haptics autostart on|off|status   Lancer automatiquement avec Windows\n"
     "  ds5haptics hidhide-setup             Configurer HidHide automatiquement\n"
     "  ds5haptics config                    Ouvrir les profils par jeu (mode, haut-parleur, haptique, batterie)\n"
     "  ds5haptics battery                   Afficher la batterie de la manette\n"
     "\n"
     "Options générales :\n"
     "  --device N      Utiliser la manette N de 'list'\n"
     "  --gain G        Gain supplémentaire (1.0 ; live sans AGC : 2.0)\n"
     "  --ch L,R        Canaux à utiliser, à partir de 1 (WAV 4 canaux : 3,4 ; live : 1,2)\n"
     "  --loop          Répéter le fichier jusqu'à Ctrl+C\n"
     "  --setreport     Envoyer avec HidD_SetOutputReport au lieu de WriteFile\n"
     "  --seq           Expérimental : numéroter les rapports dans le quartet haut de l'octet 1\n"
     "  --no-lightbar   Ne pas changer la couleur de la barre lumineuse\n"
     "  --lang CODE     Langue : en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (par défaut : la langue de Windows)\n"
     "\n"
     "Options de 'live' :\n"
     "  --source N      Sortie à capturer, depuis 'sources' (par défaut : la sortie par défaut)\n"
     "  --lowpass Hz    Passe-bas pour garder les basses et les impacts (300 ; 0 = désactivé)\n"
     "  --gate X        Sous ce niveau, pas de vibration (0.001 avec AGC, 0.01 sans ; 0 = désactivé)\n"
     "  --latency ms    Pré-tampon : moins = plus rapide, plus = moins de coupures (25)\n"
     "  --level X       Intensité haptique fixe, 0.05-1.0 (0.9 = 90%%)\n"
     "  --agc-release ms  Vitesse d'adaptation quand le volume baisse (1000)\n"
     "  --no-agc        Pas d'intensité fixe : l'haptique suit le volume audio\n"
     "  --no-volcomp    Ne pas compenser le volume de Windows\n"
     "\n"
     "Options de 'virtual' :\n"
     "  --mode M        ps5, ps4 ou xbox : comment les jeux voient la manette (sinon les profils décident)\n"
     "  --no-attach     Ne pas lancer 'usbip attach' (l'attacher à la main)\n"
     "  --wait          Attendre que la manette soit allumée au lieu de quitter\n"
     "  --no-tray       Pas d'icône de notification ni de panneau de stats\n"
     "  --log file      Écrire la sortie dans un fichier (pas de ligne d'état)\n"
     "  --no-output     Diagnostic : ne pas transmettre les sorties du jeu à la manette\n"
     "  --no-haptics    Ne pas transformer l'audio du jeu en retour haptique\n"
     "  --strip-audio-flags  Diagnostic : ne pas transmettre les réglages audio du jeu\n"
     "  --gain G        Gain de l'haptique native (1.0)\n"
     "  --speaker       Expérimental : le son du haut-parleur de la manette aussi\n"
     "  --normal        Mode avec pré-tampon (par défaut : mode direct, à latence plus faible)\n"
     "  --report-bytes N  Expérimental, mode direct : 32 = un rapport toutes les 5.3 ms (par défaut 64)\n"
     "  --latency ms    Pré-tampon du mode normal (20)\n"},
    {"Missing value for %s\n",
     "Valeur manquante pour %s\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode doit être ps5, ps4 ou xbox\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes doit être compris entre 16 et 64\n"},
    {"--ch expects L,R\n",
     "--ch attend L,R\n"},
    {"ds5haptics in the background\n",
     "ds5haptics en arrière-plan\n"},
    {"Unknown test: %s\n",
     "Test inconnu : %s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV : %u Hz, %u canaux, %.2f s -> utilisation des canaux %d et %d\n"},
    {"No samples to send.\n",
     "Aucun échantillon à envoyer.\n"},
    {"Haptics",
     "Haptique"},
    {"Speaker",
     "Haut-parleur"},
    {"Mode",
     "Mode"},
    {"Light bar",
     "Barre lumineuse"},
    {"Screen light",
     "Lumière écran"},
    {"Sensitivity",
     "Sensibilité"},
    {"Notice sounds",
     "Sons d'alerte"},
    {"Notice volume",
     "Volume alertes"},
    {" (on close)",
     " (à la fermeture)"},
    {"light|off",
     "éteinte"},
    {"yes",
     "oui"},
    {"Saves to [general] (all games)",
     "Enreg. dans [general] (tous les jeux)"},
    {"Saves to [",
     "Enreg. dans ["},
    {"]   * = all games",
     "]   * = tous les jeux"},
    {"not set",
     "non défini"},
    {"no effect",
     "sans effet"},
    {"effect on",
     "effet actif"},
    {"PS4 mode",
     "Mode PS4"},
    {"Xbox mode",
     "Mode Xbox"},
    {"PS5 mode",
     "Mode PS5"},
    {" - battery ",
     " - batterie "},
    {" (full)",
     " (pleine)"},
    {" (LOW)",
     " (FAIBLE)"},
    {" - controller disconnected",
     " - manette déconnectée"},
    {"Show stats",
     "Afficher les stats"},
    {"Start with Windows",
     "Lancer avec Windows"},
    {"Exit",
     "Quitter"},
    {"SETTINGS",
     "RÉGLAGES"},
    {"PS4 MODE",
     "MODE PS4"},
    {"XBOX MODE",
     "MODE XBOX"},
    {"PS5 MODE",
     "MODE PS5"},
    {"unknown",
     "inconnue"},
    {"  fully charged",
     "  charge complète"},
    {"  charging",
     "  en charge"},
    {"  LOW BATTERY",
     "  BATTERIE FAIBLE"},
    {"Battery",
     "Batterie"},
    {"none",
     "aucun"},
    {"Game",
     "Jeu"},
    {"Controller",
     "Manette"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth DÉCONNECTÉ"},
    {"not available (classic rumble only)",
     "indisponible (vibrations classiques)"},
    {"Triggers",
     "Gâchettes"},
    {"DSX mod: ",
     "Mod DSX : "},
    {"not available in this mode",
     "indisponible dans ce mode"},
    {"plural|not available in this mode",
     "indisponibles dans ce mode"},
    {"Latency",
     "Latence"},
    {"not used by the game",
     "non utilisé par le jeu"},
    {", volume ",
     ", volume "},
    {" (forced)",
     " (forcé)"},
    {"~%.0f ms added",
     "~%.0f ms ajoutés"},
    {", send %.1f ms",
     ", envoi %.1f ms"},
    {", gaps ",
     ", trous "},
    {"no haptics right now",
     "aucune haptique en cours"},
    {"Saver",
     "Économie"},
    {"% of sends skipped (silence)",
     "% d'envois évités (silence)"},
    {"off (battery_saver = no)",
     "désactivée (battery_saver = no)"},
    {"Mic button",
     "Bouton micro"},
    {" to hide",
     " : masquer"},
    {" · hold it: settings",
     " · maintenir : réglages"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     " : impossible d'enregistrer le raccourci (un autre programme l'utilise). Ouvrez les stats avec le bouton micro ou en cliquant sur l'icône."},
    {"Could not create the tray icon.",
     "Impossible de créer l'icône de la zone de notification."},
    {"USB/IP: unknown command ",
     "USB/IP : commande inconnue "},
    {"USB/IP: device imported by the client",
     "USB/IP : périphérique importé par le client"},
    {"USB/IP: client disconnected",
     "USB/IP : client déconnecté"},
    {"USB/IP: unknown URB command ",
     "USB/IP : commande URB inconnue "},
    {"Microphone",
     "Microphone"},
    {": the game started streaming audio",
     " : le jeu a commencé à diffuser de l'audio"},
    {": streaming stopped",
     " : diffusion arrêtée"},
    {"Feature report 0x",
     "Rapport de fonctionnalité 0x"},
    {" not available on the controller",
     " non disponible sur la manette"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI : impossible de créer l'énumérateur de périphériques"},
    {"WASAPI: output device not available",
     "WASAPI : périphérique de sortie non disponible"},
    {"WASAPI: Activate failed",
     "WASAPI : échec de Activate"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI : échec de GetMixFormat"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI : échec de Initialize (loopback)"},
    {"WASAPI: GetService failed",
     "WASAPI : échec de GetService"},
    {"WASAPI: unsupported format",
     "WASAPI : format non pris en charge"},
    {" (using channels ",
     " (utilisation des canaux "},
    {" and ",
     " et "},
    {"WASAPI: Start failed",
     "WASAPI : échec de Start"},
    {"Capturing: ",
     "Capture : "},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI : périphérique perdu (la sortie par défaut a-t-elle changé ?). Nouvelle tentative..."},
    {"no",
     "non"},
    {"Language",
     "Langue"},
    {"auto",
     "auto"},
};

}  // namespace ds5
