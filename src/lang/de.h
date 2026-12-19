// SPDX-License-Identifier: MPL-2.0
// lang/de.h - Deutsch (German)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangDeEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "Kein DualSense gefunden.\n"
     " - Ist er eingeschaltet? PS-Taste drücken.\n"
     " - Ist er in den Windows-Einstellungen über Bluetooth gekoppelt?\n"
     " - Bei Verwendung von HidHide: Ist GENAU DIESER Pfad von ds5haptics.exe unter 'Applications' zugelassen?\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d existiert nicht (es gibt %zu).\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "Ein DualSense ist verbunden, aber nicht über Bluetooth (per USB?). Kabel abziehen.\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "WARNUNG: %d DualSense-Controller sind über Bluetooth verbunden; ds5haptics nutzt derzeit nur einen.\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "Verwende [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u Bytes)\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "WARNUNG: Dieses Programm ist für Bluetooth gedacht; über USB läuft die Haptik über Audio.\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "WARNUNG: Der Deskriptor deklariert Output-Reports mit %u Bytes (< %zu). Report 0x32 wird evtl. abgelehnt.\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "Controller konnte nicht geöffnet werden (%s).\nDSX, DS4Windows oder andere Programme schließen, die ihn verwenden.\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "WARNUNG: Feature-Report 0x05 konnte nicht gelesen werden (%s).\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "WARNUNG: Lightbar-Report 0x31 fehlgeschlagen (%s).\n"},
    {"  Win MUTED",
     "  Win STUMM"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " Pegel [%s]%s%s%s  Puffer %4.1f ms  Aussetzer %u"},
    {" CLIPS",
     " CLIPPT"},
    {"\nError writing report 0x32: %s\n",
     "\nFehler beim Schreiben von Report 0x32: %s\n"},
    {"No report could be sent. Try --setreport.\n",
     "Es konnte kein Report gesendet werden. --setreport ausprobieren.\n"},
    {"  failed ",
     "  fehlgeschlagen "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r gesendet %zu  fehlgeschlagen %zu  Schreiben %.2f/%.2f ms   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\nFertig: gesendet %zu, fehlgeschlagen %zu, verspätet %zu.\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "Spiele %.2f s Haptik ab (ein Report alle %.3f ms)%s. Strg+C zum Beenden.\n"},
    {" in a loop",
     " in Schleife"},
    {"No DualSense found.\n",
     "Kein DualSense gefunden.\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "Kein Input-Report angekommen (%s). Einen Stick bewegen und erneut versuchen.\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "Input-Reports: %d voll (0x31), %d Basis (0x01), %d andere. Letzter: 0x%02X -> %s\n"},
    {"full mode, OK",
     "Vollmodus, OK"},
    {"still in basic mode",
     "noch im Basismodus"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "Wenn die Lightbar grün geworden ist, funktioniert das Schreiben über Bluetooth.\n"},
    {"No audio output devices found.\n",
     "Keine Audioausgabegeräte gefunden.\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "Ausgabegeräte (was darauf abgespielt wird, kann in Haptik umgewandelt werden):\n"},
    {"   <- default",
     "   <- Standard"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d existiert nicht. Liste mit 'ds5haptics sources' anzeigen.\n"},
    {"Could not capture audio from the selected output.\n",
     "Audio der gewählten Ausgabe konnte nicht aufgenommen werden.\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "Feste Intensität bei %.0f%% (AGC) | Windows-Lautstärke %s | zusätzliche Verstärkung %.2f\n"},
    {"not compensated",
     "nicht kompensiert"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "Verstärkung %.2f (AGC aus) | Windows-Lautstärke %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "Tiefpass %s | Gate %.3f | Vorpuffer %.0f ms\n"},
    {"off",
     "aus"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "Musik, ein Video oder ein Spiel abspielen. Strg+C zum Beenden.\n"},
    {"Could not start in the background (%s).\n",
     "Start im Hintergrund fehlgeschlagen (%s).\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "ds5haptics läuft im Hintergrund (ohne Fenster).\n"
     "Log: %s\n"
     "Zum Beenden: ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "ds5haptics läuft bereits.\nDas Controller-Symbol neben der Uhr suchen."},
    {"ds5haptics is not running.\n",
     "ds5haptics läuft nicht.\n"},
    {"ds5haptics was asked to stop.\n",
     "ds5haptics wurde zum Beenden aufgefordert.\n"},
    {"Could not open the registry.\n",
     "Registry konnte nicht geöffnet werden.\n"},
    {"Could not enable start with Windows.\n",
     "Start mit Windows konnte nicht aktiviert werden.\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "Fertig: ds5haptics startet jetzt automatisch bei der Windows-Anmeldung (ohne Fenster).\nWird das Programm in einen anderen Ordner verschoben, diesen Befehl erneut ausführen.\n"},
    {"Could not disable start with Windows.\n",
     "Start mit Windows konnte nicht deaktiviert werden.\n"},
    {"Start with Windows disabled.\n",
     "Start mit Windows deaktiviert.\n"},
    {"Start with Windows: ON\n  %s\n",
     "Start mit Windows: EIN\n  %s\n"},
    {"Start with Windows: off\n",
     "Start mit Windows: aus\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "HidHide ist nicht installiert (HidHideCLI.exe nicht gefunden).\n"},
    {"Hiding from games: %s\n",
     "Vor Spielen verbergen: %s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "Der DualSense wurde über Bluetooth nicht gefunden: einschalten (PS-Taste) und 'ds5haptics hidhide-setup' erneut ausführen.\nDas Programm ist in HidHide trotzdem zugelassen.\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "HidHideCLI wurde mit Code %d beendet. Das HidHide-Konfigurationsfenster schließen, falls es offen ist,\nund erneut versuchen oder von Hand einrichten (README).\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "Fertig: Programm in HidHide zugelassen (%s)%s.\n"},
    {", Bluetooth controller hidden and hiding enabled",
     ", Bluetooth-Controller verborgen und Verbergen aktiviert"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "Controller einmal aus- und wieder einschalten, damit die Änderung wirkt.\n"},
    {"Controller battery: %d%%%s\n",
     "Controller-Akku: %d%%%s\n"},
    {" (fully charged)",
     " (voll geladen)"},
    {" (charging)",
     " (lädt)"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "Akku konnte nicht gelesen werden (der Controller hat keine vollen Reports gesendet).\n"},
    {"Per-game profiles: %s\n",
     "Profile pro Spiel: %s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "Im Editor geöffnet. Änderungen werden beim Speichern automatisch übernommen.\n"},
    {"Open it with Notepad yourself.\n",
     "Bitte selbst mit dem Editor öffnen.\n"},
    {"no instance path",
     "kein Instanzpfad"},
    {"HidHide not installed",
     "HidHide nicht installiert"},
    {"could not query HidHide",
     "HidHide konnte nicht abgefragt werden"},
    {"already hidden",
     "bereits verborgen"},
    {"was NOT hidden: hidden now (",
     "war NICHT verborgen: jetzt verborgen ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "ist NICHT verborgen und konnte nicht verborgen werden (ist das HidHide-Fenster offen?)"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "ds5haptics läuft bereits (evtl. im Hintergrund). Zum Beenden: ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "Winsock konnte nicht gestartet werden.\n"},
    {"DualSense over Bluetooth with haptics",
     "DualSense über Bluetooth mit Haptik"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "Verknüpfung \"ds5haptics\" im Startmenü erstellt (zum erneuten Öffnen).\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "Warte auf das Einschalten des DualSense (PS-Taste)...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "WARNUNG: Feature-Report 0x%02X konnte nicht vom Controller gelesen werden.\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] Das Spiel hat Feature-Report 0x%02X angefordert: %s\n"},
    {"answered from cache",
     "aus dem Cache beantwortet"},
    {"read from the controller",
     "vom Controller gelesen"},
    {"NOT available",
     "NICHT verfügbar"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] Das Spiel hat die Lautstärke des Controller-Lautsprechers auf %d (0x%02X) gesetzt%s\n"},
    {" -> forced to maximum by the profile",
     " -> vom Profil auf Maximum gezwungen"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] Spiel-Output #%u (%zu Bytes)%s:\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — NICHT weitergeleitet (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] Fehler beim Weiterleiten des Outputs an den Controller: %s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] Das Spiel wollte Feature-Report 0x%02X (%zu Bytes) schreiben, ignoriert:\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "WARNUNG: Dieser Build hat keine Lautsprecher-Unterstützung (libopus fehlt). Mit build.bat und installiertem CMake bauen.\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] UDP-Nachricht erhalten, die nicht verstanden wurde: %.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] Ein DSX-Mod hat sich verbunden (UDP 6969): %u Trigger, %u Licht(er).\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] UDP-Port 6969 konnte nicht geöffnet werden (läuft DSX?). DSX-Mods funktionieren nicht mit ds5haptics.\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "Port 3240 auf 127.0.0.1 konnte nicht geöffnet werden (nutzt ihn ein anderes USB/IP-Programm?).\n"},
    {"D-pad: move and change",
     "Steuerkreuz: wählen und ändern"},
    {"Circle or mic button: save and close",
     "Kreis/Mikro-Taste: speichern & schließen"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Bluetooth-Controller nach %.1f s wieder verbunden (%s).\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide: %s. Spieleinstellungen erneut gesendet: %zu Reports.\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] Verbindung zum Bluetooth-Controller verloren (%s). Warte auf Wiederverbindung...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] Nach der Wiederverbindung: %d volle Reports (0x31), %d Basis-Reports (0x01)%s\n"},
    {" — STUCK IN BASIC MODE",
     " — HÄNGT IM BASISMODUS"},
    {"\nController battery: %d%%%s\n",
     "\nController-Akku: %d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\nAkku schwach (%d%%): Das Licht der Mikro-Taste pulsiert weiter.\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\nAkku: Das Licht der Mikro-Taste ist wieder normal (%d%%).\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\nWARNUNG: Opus-Encoder konnte nicht gestartet werden; nur Haptik.\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\nBildschirmlicht: ein (Bild %dx%d).\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "Lautsprecher aktiviert (experimentell): Haptik + Lautsprecherton in Report 0x36 (Opus).\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "Direktmodus: Jeder Haptik-Report (%d Bytes, %.1f ms) wird gesendet, sobald das Audio da ist.\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "USB/IP-Server lauscht auf 127.0.0.1:3240 (Gerät 1-1).\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "usbip.exe nicht gefunden. usbip-win2 installieren oder von Hand anbinden mit:\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "Verbinde über usbip-win2...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "usbip attach wurde mit Code %d beendet. Bei 'access denied' ds5haptics als Administrator ausführen.\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4): klassische Vibration, keine Haptik oder adaptiven Trigger"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360: klassische Vibration, keine Haptik oder adaptiven Trigger"},
    {"PS5 (full DualSense)",
     "PS5 (voller DualSense)"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\nSchalte den virtuellen Controller in den Modus %s...\n"},
    {"Virtual controller mode: %s.\n",
     "Modus des virtuellen Controllers: %s.\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "Solange dies geöffnet ist, sieht Windows den gewählten Kompatibilitäts-Controller.\nStrg+C zum Beenden.\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "Solange dies geöffnet ist, sieht Windows einen kabelgebundenen DualSense mit Lautsprecher.\n"
     "Das Controller-Mikrofon funktioniert über Bluetooth NICHT: in Discord und anderen Apps das eigene Mikrofon wählen.\n"
     "Die native Haptik des Spiels (Lautsprecherkanäle 3 und 4) wird über Bluetooth an den Controller gesendet.\n"
     "Wählt Windows den Controller als Audioausgabe oder Mikrofon, schaltet ds5haptics auf das vorherige\n"
     "Gerät zurück (restore_audio in ds5haptics.ini).\n"
     "Strg+C zum Beenden.\n"
     "Den echten Bluetooth-Controller mit HidHide verbergen, damit Spiele nicht zwei Controller sehen.\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\nstats_hotkey = \"%s\" nicht verstanden; kein Tastenkürzel.\n"},
    {"\nStart with Windows %s%s.\n",
     "\nStart mit Windows %s%s.\n"},
    {"on",
     "ein"},
    {" (could not be changed)",
     " (konnte nicht geändert werden)"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\nProfil %s%s%s: Modus %s, Lautsprecher x%.1f, Haptik x%.1f%s\n"},
    {" for ",
     " für "},
    {", controller volume at maximum",
     ", Controller-Lautstärke auf Maximum"},
    {"game sound only",
     "nur Spielsound"},
    {"all Windows sound (this Windows can't capture a single program)",
     "gesamter Windows-Sound (dieses Windows kann kein einzelnes Programm aufnehmen)"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\nSpielsound konnte nicht aufgenommen werden: keine simulierte Haptik und kein Lautsprecher.\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\nSimulierte Haptik%s aus: %s (Empfindlichkeit %d).\n"},
    {", plus the sound with voices on the speaker,",
     ", dazu der Ton mit Stimmen über den Lautsprecher,"},
    {", plus high-pitched sounds on the speaker,",
     ", dazu hohe Töne über den Lautsprecher,"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\nEinstellungsmenü: %zu Änderung(en) in ds5haptics.ini gespeichert, unter %s.\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\nEinstellungsmenü: Speichern in ds5haptics.ini fehlgeschlagen; die vorherigen Werte gelten wieder.\n"},
    {"\nController shaken: switching to %s mode",
     "\nController geschüttelt: Wechsel in den Modus %s"},
    {" and saving it in the [%s] profile.\n",
     " und Speichern im Profil [%s].\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "Falls das Spiel den Controller nicht erkennt, das Spiel neu starten.\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nWindows hatte den Controller als Audiogerät gewählt: Wechsel zurück zu %s.\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini geändert: Profile neu geladen.\n"},
    {"\n%s closed: back to the general profile.\n",
     "\n%s geschlossen: zurück zum allgemeinen Profil.\n"},
    {"\nGame in the foreground: %s\n",
     "\nSpiel im Vordergrund: %s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "Spiel ohne Profil: Es wird beobachtet, ob es beim Spielen den DualSense nutzt (%u s Controller-Nutzung; Ladebildschirme zählen nicht). Falls nicht, Wechsel in den Modus %s.\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s nutzt den DualSense: Es bleibt beim PS5-Modus.\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s nutzt keine Controller: nichts geändert.\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s hat den DualSense in %u s Spielzeit nicht genutzt: Wechsel in den Modus %s"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     " und Speichern in ds5haptics.ini als [%s].\n"},
    {" (could not save it in ds5haptics.ini).\n",
     " (Speichern in ds5haptics.ini fehlgeschlagen).\n"},
    {"virtual controller connected",
     "virtueller Controller verbunden"},
    {"connecting the virtual controller...",
     "verbinde virtuellen Controller..."},
    {"waiting for usbip-win2",
     "warte auf usbip-win2"},
    {"simulated",
     "simuliert"},
    {"silent",
     "still"},
    {"game sends none",
     "Spiel sendet keine"},
    {"no audio",
     "kein Audio"},
    {" | gaps %u%s",
     " | Lücken %u%s"},
    {" | speaker: Opus ERROR",
     " | Lautsprecher: Opus-FEHLER"},
    {" | speaker",
     " | Lautsprecher"},
    {" | buffer %2.0fms dropouts %u",
     " | Puffer %2.0fms Aussetzer %u"},
    {"waiting",
     "warte"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | Modus %s | BT %s %3.0fHz%s | Outputs %-5u%s | %s Schläge %u Lautspr. %u      "},
    {"simulated haptics",
     "simulierte Haptik"},
    {"classic rumble",
     "klassische Vibration"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fHz%s | Outputs %-5u%s | Haptik [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\nSchließe den virtuellen Controller...\n"},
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
     "ds5haptics — DualSense über Bluetooth mit Haptik\n"
     "\n"
     "Verwendung:\n"
     "  ds5haptics list                      Verbundene DualSense-Controller auflisten\n"
     "  ds5haptics info                      Vollmodus und Schreiben prüfen (grüne Lightbar)\n"
     "  ds5haptics test sine [Hz] [Sek]      Sinus (Standard 150 Hz, 3 s)\n"
     "  ds5haptics test sweep [Sek]          Sweep 40-400 Hz\n"
     "  ds5haptics test pulses [Sek]         Schläge abwechselnd links/rechts\n"
     "  ds5haptics play file.wav             WAV-Datei als Haptik abspielen\n"
     "  ds5haptics raw file.raw              Rohdaten s8 Stereo 3000 Hz (SAxense-Format)\n"
     "  ds5haptics sources                   Windows-Audioausgaben auflisten\n"
     "  ds5haptics live                      Alles, was am PC läuft, in Haptik umwandeln\n"
     "  ds5haptics virtual                   Virtuellen USB-DualSense erstellen (benötigt usbip-win2)\n"
     "  ds5haptics background               Wie 'virtual --speaker', ohne Fenster\n"
     "  ds5haptics stop                      Hintergrundinstanz beenden\n"
     "  ds5haptics autostart on|off|status   Automatisch mit Windows starten\n"
     "  ds5haptics hidhide-setup             HidHide automatisch einrichten\n"
     "  ds5haptics config                    Profile pro Spiel öffnen (Modus, Lautsprecher, Haptik, Akku)\n"
     "  ds5haptics battery                   Controller-Akku anzeigen\n"
     "\n"
     "Allgemeine Optionen:\n"
     "  --device N      Controller N aus 'list' verwenden\n"
     "  --gain G        Zusätzliche Verstärkung (1.0; live ohne AGC: 2.0)\n"
     "  --ch L,R        Zu verwendende Kanäle, ab 1 (4-Kanal-WAV: 3,4; live: 1,2)\n"
     "  --loop          Datei bis Strg+C wiederholen\n"
     "  --setreport     Mit HidD_SetOutputReport statt WriteFile senden\n"
     "  --seq           Experimentell: Reports im oberen Nibble von Byte 1 nummerieren\n"
     "  --no-lightbar   Farbe der Lightbar nicht ändern\n"
     "  --lang CODE     Sprache: en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (Standard: die Windows-Sprache)\n"
     "\n"
     "Optionen für 'live':\n"
     "  --source N      Aufzunehmende Ausgabe, aus 'sources' (Standard: die Standardausgabe)\n"
     "  --lowpass Hz    Tiefpass, der Bässe und Schläge behält (300; 0 = aus)\n"
     "  --gate X        Unter diesem Pegel gibt es keine Vibration (0.001 mit AGC, 0.01 ohne; 0 = aus)\n"
     "  --latency ms    Vorpuffer: weniger = schneller, mehr = weniger Aussetzer (25)\n"
     "  --level X       Feste Haptik-Intensität, 0.05-1.0 (0.9 = 90%%)\n"
     "  --agc-release ms  Wie schnell die Anpassung erfolgt, wenn die Lautstärke sinkt (1000)\n"
     "  --no-agc        Keine feste Intensität: Die Haptik folgt der Audiolautstärke\n"
     "  --no-volcomp    Windows-Lautstärke nicht kompensieren\n"
     "\n"
     "Optionen für 'virtual':\n"
     "  --mode M        ps5, ps4 oder xbox: wie Spiele den Controller sehen (sonst entscheiden die Profile)\n"
     "  --no-attach     'usbip attach' nicht ausführen (von Hand anbinden)\n"
     "  --wait          Auf das Einschalten des Controllers warten, statt zu beenden\n"
     "  --no-tray       Kein Tray-Symbol und kein Statistikfenster\n"
     "  --log file      Ausgabe in eine Datei schreiben (keine Statuszeile)\n"
     "  --no-output     Diagnose: Spiel-Outputs nicht an den Controller weiterleiten\n"
     "  --no-haptics    Spielaudio nicht in Haptik umwandeln\n"
     "  --strip-audio-flags  Diagnose: Audioeinstellungen des Spiels nicht weiterleiten\n"
     "  --gain G        Verstärkung der nativen Haptik (1.0)\n"
     "  --speaker       Experimentell: auch der Ton des Controller-Lautsprechers\n"
     "  --normal        Modus mit Vorpuffer (Standard ist der Direktmodus mit geringerer Latenz)\n"
     "  --report-bytes N  Experimentell, Direktmodus: 32 = ein Report alle 5.3 ms (Standard 64)\n"
     "  --latency ms    Vorpuffer für den normalen Modus (20)\n"},
    {"Missing value for %s\n",
     "Wert für %s fehlt\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode muss ps5, ps4 oder xbox sein\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes muss zwischen 16 und 64 liegen\n"},
    {"--ch expects L,R\n",
     "--ch erwartet L,R\n"},
    {"ds5haptics in the background\n",
     "ds5haptics im Hintergrund\n"},
    {"Unknown test: %s\n",
     "Unbekannter Test: %s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV: %u Hz, %u Kanäle, %.2f s -> verwende Kanäle %d und %d\n"},
    {"No samples to send.\n",
     "Keine Samples zum Senden.\n"},
    {"Haptics",
     "Haptik"},
    {"Speaker",
     "Lautsprecher"},
    {"Mode",
     "Modus"},
    {"Light bar",
     "Lightbar"},
    {"Screen light",
     "Bildschirmlicht"},
    {"Sensitivity",
     "Empfindlichkeit"},
    {"Notice sounds",
     "Hinweistöne"},
    {"Notice volume",
     "Ton-Lautstärke"},
    {" (on close)",
     " (beim Schließen)"},
    {"light|off",
     "aus"},
    {"yes",
     "ja"},
    {"Saves to [general] (all games)",
     "Speichert in [general] (alle Spiele)"},
    {"Saves to [",
     "Speichert in ["},
    {"]   * = all games",
     "]   * = alle Spiele"},
    {"not set",
     "nicht gesetzt"},
    {"no effect",
     "kein Effekt"},
    {"effect on",
     "Effekt aktiv"},
    {"PS4 mode",
     "PS4-Modus"},
    {"Xbox mode",
     "Xbox-Modus"},
    {"PS5 mode",
     "PS5-Modus"},
    {" - battery ",
     " - Akku "},
    {" (full)",
     " (voll)"},
    {" (LOW)",
     " (SCHWACH)"},
    {" - controller disconnected",
     " - Controller getrennt"},
    {"Show stats",
     "Statistik anzeigen"},
    {"Start with Windows",
     "Mit Windows starten"},
    {"Exit",
     "Beenden"},
    {"SETTINGS",
     "EINSTELLUNGEN"},
    {"PS4 MODE",
     "PS4-MODUS"},
    {"XBOX MODE",
     "XBOX-MODUS"},
    {"PS5 MODE",
     "PS5-MODUS"},
    {"unknown",
     "unbekannt"},
    {"  fully charged",
     "  voll geladen"},
    {"  charging",
     "  lädt"},
    {"  LOW BATTERY",
     "  AKKU SCHWACH"},
    {"Battery",
     "Akku"},
    {"none",
     "keins"},
    {"Game",
     "Spiel"},
    {"Controller",
     "Controller"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth GETRENNT"},
    {"not available (classic rumble only)",
     "nicht verfügbar (nur Vibration)"},
    {"Triggers",
     "Trigger"},
    {"DSX mod: ",
     "DSX-Mod: "},
    {"not available in this mode",
     "in diesem Modus nicht verfügbar"},
    {"plural|not available in this mode",
     "in diesem Modus nicht verfügbar"},
    {"Latency",
     "Latenz"},
    {"not used by the game",
     "vom Spiel nicht genutzt"},
    {", volume ",
     ", Lautstärke "},
    {" (forced)",
     " (erzwungen)"},
    {"~%.0f ms added",
     "~%.0f ms zusätzlich"},
    {", send %.1f ms",
     ", Senden %.1f ms"},
    {", gaps ",
     ", Lücken "},
    {"no haptics right now",
     "gerade keine Haptik"},
    {"Saver",
     "Sparen"},
    {"% of sends skipped (silence)",
     "% Sendungen gespart (Stille)"},
    {"off (battery_saver = no)",
     "aus (battery_saver = no)"},
    {"Mic button",
     "Mikro-Taste"},
    {" to hide",
     ": ausblenden"},
    {" · hold it: settings",
     " · halten: Einstellungen"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     ": Tastenkürzel konnte nicht registriert werden (ein anderes Programm nutzt es). Statistik mit der Mikro-Taste oder per Klick auf das Symbol öffnen."},
    {"Could not create the tray icon.",
     "Tray-Symbol konnte nicht erstellt werden."},
    {"USB/IP: unknown command ",
     "USB/IP: unbekannter Befehl "},
    {"USB/IP: device imported by the client",
     "USB/IP: Gerät vom Client importiert"},
    {"USB/IP: client disconnected",
     "USB/IP: Client getrennt"},
    {"USB/IP: unknown URB command ",
     "USB/IP: unbekannter URB-Befehl "},
    {"Microphone",
     "Mikrofon"},
    {": the game started streaming audio",
     ": Das Spiel hat das Audio-Streaming gestartet"},
    {": streaming stopped",
     ": Streaming gestoppt"},
    {"Feature report 0x",
     "Feature-Report 0x"},
    {" not available on the controller",
     " auf dem Controller nicht verfügbar"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI: Geräte-Enumerator konnte nicht erstellt werden"},
    {"WASAPI: output device not available",
     "WASAPI: Ausgabegerät nicht verfügbar"},
    {"WASAPI: Activate failed",
     "WASAPI: Activate fehlgeschlagen"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI: GetMixFormat fehlgeschlagen"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI: Initialize (Loopback) fehlgeschlagen"},
    {"WASAPI: GetService failed",
     "WASAPI: GetService fehlgeschlagen"},
    {"WASAPI: unsupported format",
     "WASAPI: nicht unterstütztes Format"},
    {" (using channels ",
     " (verwende Kanäle "},
    {" and ",
     " und "},
    {"WASAPI: Start failed",
     "WASAPI: Start fehlgeschlagen"},
    {"Capturing: ",
     "Aufnahme: "},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI: Gerät verloren (Standardausgabe geändert?). Neuer Versuch..."},
    {"no",
     "nein"},
    {"Language",
     "Sprache"},
    {"auto",
     "auto"},
};

}  // namespace ds5
