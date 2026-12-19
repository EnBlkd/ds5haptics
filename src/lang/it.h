// SPDX-License-Identifier: MPL-2.0
// lang/it.h - Italiano (Italian)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangItEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "Nessun DualSense trovato.\n"
     " - È acceso? Premi il tasto PS.\n"
     " - È associato via Bluetooth nelle Impostazioni di Windows?\n"
     " - Se usi HidHide: QUESTO percorso di ds5haptics.exe è consentito in 'Applications'?\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d non esiste (ce ne sono %zu).\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "C'è un DualSense collegato, ma non via Bluetooth (è su USB?). Scollega il cavo.\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "ATTENZIONE: ci sono %d controller DualSense collegati via Bluetooth; per ora ds5haptics ne usa uno solo.\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "In uso [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u byte)\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "ATTENZIONE: questo programma è per il Bluetooth; via USB il feedback aptico passa dall'audio.\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "ATTENZIONE: il descrittore dichiara report di output da %u byte (< %zu). Il report 0x32 potrebbe essere rifiutato.\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "Impossibile aprire il controller (%s).\nChiudi DSX, DS4Windows o qualsiasi altro programma che lo sta usando.\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "ATTENZIONE: impossibile leggere il feature report 0x05 (%s).\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "ATTENZIONE: il report 0x31 della barra luminosa non è riuscito (%s).\n"},
    {"  Win MUTED",
     "  Win MUTO"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " livello [%s]%s%s%s  buffer %4.1f ms  interruzioni %u"},
    {" CLIPS",
     " CLIPPING"},
    {"\nError writing report 0x32: %s\n",
     "\nErrore di scrittura del report 0x32: %s\n"},
    {"No report could be sent. Try --setreport.\n",
     "Non è stato possibile inviare alcun report. Prova --setreport.\n"},
    {"  failed ",
     "  fallito "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r inviati %zu  falliti %zu  scrittura %.2f/%.2f ms   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\nFatto: %zu inviati, %zu falliti, %zu in ritardo.\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "Riproduzione di %.2f s di feedback aptico (un report ogni %.3f ms)%s. Ctrl+C per fermare.\n"},
    {" in a loop",
     " in loop"},
    {"No DualSense found.\n",
     "Nessun DualSense trovato.\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "Non è arrivato alcun report di input (%s). Muovi una levetta e riprova.\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "Report di input: %d completi (0x31), %d base (0x01), %d altri. Ultimo: 0x%02X -> %s\n"},
    {"full mode, OK",
     "modalità completa, OK"},
    {"still in basic mode",
     "ancora in modalità base"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "Se la barra luminosa è diventata verde, la scrittura via Bluetooth funziona.\n"},
    {"No audio output devices found.\n",
     "Nessun dispositivo di uscita audio trovato.\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "Dispositivi di uscita (ciò che riproducono può diventare feedback aptico):\n"},
    {"   <- default",
     "   <- predefinito"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d non esiste. Usa 'ds5haptics sources' per vedere l'elenco.\n"},
    {"Could not capture audio from the selected output.\n",
     "Impossibile catturare l'audio dall'uscita selezionata.\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "Intensità fissa al %.0f%% (AGC) | volume di Windows %s | guadagno extra %.2f\n"},
    {"not compensated",
     "non compensato"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "Guadagno %.2f (AGC disattivato) | volume di Windows %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "Passa-basso %s | gate %.3f | pre-buffer %.0f ms\n"},
    {"off",
     "disattivato"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "Riproduci musica, un video o un gioco. Ctrl+C per fermare.\n"},
    {"Could not start in the background (%s).\n",
     "Impossibile avviare in background (%s).\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "ds5haptics è in esecuzione in background (senza finestra).\n"
     "Log: %s\n"
     "Per fermarlo: ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "ds5haptics è già in esecuzione.\nCerca l'icona del controller accanto all'orologio."},
    {"ds5haptics is not running.\n",
     "ds5haptics non è in esecuzione.\n"},
    {"ds5haptics was asked to stop.\n",
     "È stato chiesto a ds5haptics di fermarsi.\n"},
    {"Could not open the registry.\n",
     "Impossibile aprire il Registro di sistema.\n"},
    {"Could not enable start with Windows.\n",
     "Impossibile attivare l'avvio con Windows.\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "Fatto: ora ds5haptics si avvia da solo quando accedi a Windows (senza finestra).\nSe sposti il programma in un'altra cartella, esegui di nuovo questo comando.\n"},
    {"Could not disable start with Windows.\n",
     "Impossibile disattivare l'avvio con Windows.\n"},
    {"Start with Windows disabled.\n",
     "Avvio con Windows disattivato.\n"},
    {"Start with Windows: ON\n  %s\n",
     "Avvio con Windows: ATTIVO\n  %s\n"},
    {"Start with Windows: off\n",
     "Avvio con Windows: disattivato\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "HidHide non è installato (HidHideCLI.exe non trovato).\n"},
    {"Hiding from games: %s\n",
     "Nascosto ai giochi: %s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "Il DualSense non è stato trovato via Bluetooth: accendilo (tasto PS) ed esegui di nuovo 'ds5haptics hidhide-setup'.\nIl programma è comunque consentito in HidHide.\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "HidHideCLI è terminato con codice %d. Chiudi la finestra di configurazione di HidHide, se è aperta,\ne riprova, oppure configuralo a mano (README).\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "Fatto: programma consentito in HidHide (%s)%s.\n"},
    {", Bluetooth controller hidden and hiding enabled",
     ", controller Bluetooth nascosto e occultamento attivato"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "Spegni e riaccendi il controller una volta perché la modifica abbia effetto.\n"},
    {"Controller battery: %d%%%s\n",
     "Batteria del controller: %d%%%s\n"},
    {" (fully charged)",
     " (carica completa)"},
    {" (charging)",
     " (in carica)"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "Impossibile leggere la batteria (il controller non ha inviato report completi).\n"},
    {"Per-game profiles: %s\n",
     "Profili per gioco: %s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "Aperto nel Blocco note. Le modifiche si applicano da sole quando salvi.\n"},
    {"Open it with Notepad yourself.\n",
     "Aprilo tu con il Blocco note.\n"},
    {"no instance path",
     "nessun percorso di istanza"},
    {"HidHide not installed",
     "HidHide non installato"},
    {"could not query HidHide",
     "impossibile interrogare HidHide"},
    {"already hidden",
     "già nascosto"},
    {"was NOT hidden: hidden now (",
     "NON era nascosto: ora lo è ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "NON è nascosto e non è stato possibile nasconderlo (la finestra di HidHide è aperta?)"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "ds5haptics è già in esecuzione (forse in background). Per fermarlo: ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "Impossibile avviare Winsock.\n"},
    {"DualSense over Bluetooth with haptics",
     "DualSense via Bluetooth con feedback aptico"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "Creato il collegamento \"ds5haptics\" nel menu Start (per riaprirlo).\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "In attesa che tu accenda il DualSense (tasto PS)...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "ATTENZIONE: impossibile leggere il feature report 0x%02X dal controller.\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] Il gioco ha richiesto il feature report 0x%02X: %s\n"},
    {"answered from cache",
     "risposto dalla cache"},
    {"read from the controller",
     "letto dal controller"},
    {"NOT available",
     "NON disponibile"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] Il gioco ha impostato il volume dell'altoparlante del controller a %d (0x%02X)%s\n"},
    {" -> forced to maximum by the profile",
     " -> forzato al massimo dal profilo"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] Output del gioco #%u (%zu byte)%s:\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — NON inoltrato (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] Errore nell'inoltro dell'output al controller: %s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] Il gioco ha provato a scrivere il feature report 0x%02X (%zu byte), ignorato:\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "ATTENZIONE: questa build non supporta l'altoparlante (manca libopus). Compila con build.bat con CMake installato.\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] Ricevuto un messaggio UDP non comprensibile: %.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] Si è collegata una mod DSX (UDP 6969): %u grilletto/i, %u luce/i.\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] Impossibile aprire la porta UDP 6969 (DSX è in esecuzione?). Le mod DSX non funzioneranno con ds5haptics.\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "Impossibile aprire la porta 3240 su 127.0.0.1 (la sta usando un altro programma USB/IP?).\n"},
    {"D-pad: move and change",
     "D-pad: sposta e modifica"},
    {"Circle or mic button: save and close",
     "Cerchio o tasto mic: salva e chiudi"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Controller Bluetooth ricollegato dopo %.1f s (%s).\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide: %s. Impostazioni del gioco reinviate: %zu report.\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] Connessione al controller Bluetooth persa (%s). In attesa che torni...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] Dopo la riconnessione: %d report completi (0x31), %d base (0x01)%s\n"},
    {" — STUCK IN BASIC MODE",
     " — BLOCCATO IN MODALITÀ BASE"},
    {"\nController battery: %d%%%s\n",
     "\nBatteria del controller: %d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\nBatteria scarica (%d%%): la luce del tasto microfono continuerà a pulsare.\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\nBatteria: la luce del tasto microfono è tornata normale (%d%%).\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\nATTENZIONE: impossibile avviare l'encoder Opus; solo feedback aptico.\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\nLuce schermo: attiva (immagine %dx%d).\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "Altoparlante attivato (sperimentale): feedback aptico + audio dell'altoparlante nel report 0x36 (Opus).\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "Modalità diretta: ogni report aptico (%d byte, %.1f ms) viene inviato appena c'è l'audio.\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "Server USB/IP in ascolto su 127.0.0.1:3240 (dispositivo 1-1).\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "usbip.exe non trovato. Installa usbip-win2 o collegalo a mano con:\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "Connessione tramite usbip-win2...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "usbip attach è terminato con codice %d. Se dice 'access denied', esegui ds5haptics come amministratore.\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4): vibrazione classica, senza feedback aptico né grilletti adattivi"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360: vibrazione classica, senza feedback aptico né grilletti adattivi"},
    {"PS5 (full DualSense)",
     "PS5 (DualSense completo)"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\nPassaggio del controller virtuale alla modalità %s...\n"},
    {"Virtual controller mode: %s.\n",
     "Modalità del controller virtuale: %s.\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "Finché questo resta aperto, Windows vede il controller di compatibilità selezionato.\nCtrl+C per fermare.\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "Finché questo resta aperto, Windows vede un DualSense via cavo, con altoparlante.\n"
     "Il microfono del controller NON funziona via Bluetooth: scegli il tuo microfono in Discord e nelle altre app.\n"
     "Il feedback aptico nativo del gioco (canali 3 e 4 dell'altoparlante) viene inviato al controller via Bluetooth.\n"
     "Se Windows sceglie il controller come uscita audio o microfono, ds5haptics ripristina quello\n"
     "che avevi (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C per fermare.\n"
     "Nascondi il vero controller Bluetooth con HidHide, così i giochi non vedono due controller.\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\nstats_hotkey = \"%s\" non riconosciuto; nessuna scorciatoia da tastiera.\n"},
    {"\nStart with Windows %s%s.\n",
     "\nAvvio con Windows: %s%s.\n"},
    {"on",
     "attivo"},
    {" (could not be changed)",
     " (impossibile modificarlo)"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\nProfilo %s%s%s: modalità %s, altoparlante x%.1f, feedback aptico x%.1f%s\n"},
    {" for ",
     " per "},
    {", controller volume at maximum",
     ", volume del controller al massimo"},
    {"game sound only",
     "solo l'audio del gioco"},
    {"all Windows sound (this Windows can't capture a single program)",
     "tutto l'audio di Windows (questo Windows non può catturare un singolo programma)"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\nImpossibile catturare l'audio del gioco: niente feedback aptico simulato né altoparlante.\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\nFeedback aptico simulato%s usando %s (sensibilità %d).\n"},
    {", plus the sound with voices on the speaker,",
     ", più l'audio con le voci sull'altoparlante,"},
    {", plus high-pitched sounds on the speaker,",
     ", più i suoni acuti sull'altoparlante,"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\nMenu impostazioni: %zu modifica/che salvata/e in ds5haptics.ini, in %s.\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\nMenu impostazioni: impossibile salvare in ds5haptics.ini; sono tornati i valori precedenti.\n"},
    {"\nController shaken: switching to %s mode",
     "\nController scosso: passaggio alla modalità %s"},
    {" and saving it in the [%s] profile.\n",
     " e salvataggio nel profilo [%s].\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "Se il gioco non rileva il controller, riavvialo.\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nWindows aveva scelto il controller come dispositivo audio: ripristino di %s.\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini modificato: profili ricaricati.\n"},
    {"\n%s closed: back to the general profile.\n",
     "\n%s chiuso: ritorno al profilo generale.\n"},
    {"\nGame in the foreground: %s\n",
     "\nGioco in primo piano: %s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "Gioco senza profilo: controllo se usa il DualSense mentre giochi (%u s di uso del controller; le schermate di caricamento non contano). Altrimenti, passaggio alla modalità %s.\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s usa il DualSense: resta la modalità PS5.\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s non usa controller: nessuna modifica.\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s non ha usato il DualSense in %u s di gioco: passaggio alla modalità %s"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     " e salvataggio in ds5haptics.ini come [%s].\n"},
    {" (could not save it in ds5haptics.ini).\n",
     " (impossibile salvarlo in ds5haptics.ini).\n"},
    {"virtual controller connected",
     "controller virtuale collegato"},
    {"connecting the virtual controller...",
     "collegamento controller virtuale..."},
    {"waiting for usbip-win2",
     "in attesa di usbip-win2"},
    {"simulated",
     "simulato"},
    {"silent",
     "silenzio"},
    {"game sends none",
     "il gioco non ne invia"},
    {"no audio",
     "nessun audio"},
    {" | gaps %u%s",
     " | buchi %u%s"},
    {" | speaker: Opus ERROR",
     " | altoparlante: ERRORE Opus"},
    {" | speaker",
     " | altoparlante"},
    {" | buffer %2.0fms dropouts %u",
     " | buffer %2.0fms interruzioni %u"},
    {"waiting",
     "in attesa"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | modalità %s | BT %s %3.0fHz%s | output %-5u%s | %s colpi %u altoparlante %u      "},
    {"simulated haptics",
     "feedback aptico simulato"},
    {"classic rumble",
     "vibrazione classica"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fHz%s | output %-5u%s | aptico [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\nChiusura del controller virtuale...\n"},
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
     "ds5haptics — DualSense via Bluetooth con feedback aptico\n"
     "\n"
     "Uso:\n"
     "  ds5haptics list                      Elenca i controller DualSense collegati\n"
     "  ds5haptics info                      Verifica la modalità completa e la scrittura (barra luminosa verde)\n"
     "  ds5haptics test sine [Hz] [sec]      Sinusoide (predefinito 150 Hz, 3 s)\n"
     "  ds5haptics test sweep [sec]          Sweep da 40 a 400 Hz\n"
     "  ds5haptics test pulses [sec]         Colpi alternati sinistra/destra\n"
     "  ds5haptics play file.wav             Riproduce un file WAV come feedback aptico\n"
     "  ds5haptics raw file.raw              s8 stereo grezzo a 3000 Hz (formato SAxense)\n"
     "  ds5haptics sources                   Elenca le uscite audio di Windows\n"
     "  ds5haptics live                      Trasforma in feedback aptico ciò che suona sul PC\n"
     "  ds5haptics virtual                   Crea un DualSense USB virtuale (richiede usbip-win2)\n"
     "  ds5haptics background               Come 'virtual --speaker', senza finestra\n"
     "  ds5haptics stop                      Ferma l'istanza in background\n"
     "  ds5haptics autostart on|off|status   Avvio automatico con Windows\n"
     "  ds5haptics hidhide-setup             Configura HidHide automaticamente\n"
     "  ds5haptics config                    Apre i profili per gioco (modalità, altoparlante, feedback aptico, batteria)\n"
     "  ds5haptics battery                   Mostra la batteria del controller\n"
     "\n"
     "Opzioni generali:\n"
     "  --device N      Usa il controller N di 'list'\n"
     "  --gain G        Guadagno extra (1.0; live senza AGC: 2.0)\n"
     "  --ch L,R        Canali da usare, a partire da 1 (WAV a 4 canali: 3,4; live: 1,2)\n"
     "  --loop          Ripete il file fino a Ctrl+C\n"
     "  --setreport     Invia con HidD_SetOutputReport invece di WriteFile\n"
     "  --seq           Sperimentale: numera i report nel nibble alto del byte 1\n"
     "  --no-lightbar   Non cambia il colore della barra luminosa\n"
     "  --lang CODE     Lingua: en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (predefinita: la lingua di Windows)\n"
     "\n"
     "Opzioni di 'live':\n"
     "  --source N      Uscita da catturare, da 'sources' (predefinita: l'uscita predefinita)\n"
     "  --lowpass Hz    Passa-basso per tenere bassi e colpi (300; 0 = disattivato)\n"
     "  --gate X        Sotto questo livello non c'è vibrazione (0.001 con AGC, 0.01 senza; 0 = disattivato)\n"
     "  --latency ms    Pre-buffer: meno = più reattivo, più = meno interruzioni (25)\n"
     "  --level X       Intensità fissa del feedback aptico, 0.05-1.0 (0.9 = 90%%)\n"
     "  --agc-release ms  Rapidità di adattamento quando il volume cala (1000)\n"
     "  --no-agc        Nessuna intensità fissa: il feedback aptico segue il volume dell'audio\n"
     "  --no-volcomp    Non compensa il volume di Windows\n"
     "\n"
     "Opzioni di 'virtual':\n"
     "  --mode M        ps5, ps4 o xbox: come i giochi vedono il controller (altrimenti decidono i profili)\n"
     "  --no-attach     Non esegue 'usbip attach' (collegalo a mano)\n"
     "  --wait          Attende l'accensione del controller invece di uscire\n"
     "  --no-tray       Nessuna icona nell'area di notifica né pannello statistiche\n"
     "  --log file      Scrive l'output su un file (senza riga di stato)\n"
     "  --no-output     Diagnostica: non inoltra al controller gli output del gioco\n"
     "  --no-haptics    Non trasforma l'audio del gioco in feedback aptico\n"
     "  --strip-audio-flags  Diagnostica: non inoltra le impostazioni audio del gioco\n"
     "  --gain G        Guadagno del feedback aptico nativo (1.0)\n"
     "  --speaker       Sperimentale: anche l'audio dell'altoparlante del controller\n"
     "  --normal        Modalità con pre-buffer (la predefinita è quella diretta, con meno latenza)\n"
     "  --report-bytes N  Sperimentale, modalità diretta: 32 = un report ogni 5.3 ms (predefinito 64)\n"
     "  --latency ms    Pre-buffer per la modalità normale (20)\n"},
    {"Missing value for %s\n",
     "Manca il valore per %s\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode deve essere ps5, ps4 o xbox\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes deve essere compreso tra 16 e 64\n"},
    {"--ch expects L,R\n",
     "--ch richiede L,R\n"},
    {"ds5haptics in the background\n",
     "ds5haptics in background\n"},
    {"Unknown test: %s\n",
     "Test sconosciuto: %s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV: %u Hz, %u canali, %.2f s -> uso dei canali %d e %d\n"},
    {"No samples to send.\n",
     "Nessun campione da inviare.\n"},
    {"Haptics",
     "Aptico"},
    {"Speaker",
     "Altoparlante"},
    {"Mode",
     "Modalità"},
    {"Light bar",
     "Barra luminosa"},
    {"Screen light",
     "Luce schermo"},
    {"Sensitivity",
     "Sensibilità"},
    {"Notice sounds",
     "Suoni di avviso"},
    {"Notice volume",
     "Volume avvisi"},
    {" (on close)",
     " (alla chiusura)"},
    {"light|off",
     "spenta"},
    {"yes",
     "sì"},
    {"Saves to [general] (all games)",
     "Salva in [general] (tutti i giochi)"},
    {"Saves to [",
     "Salva in ["},
    {"]   * = all games",
     "]   * = tutti i giochi"},
    {"not set",
     "non impostati"},
    {"no effect",
     "nessun effetto"},
    {"effect on",
     "effetto attivo"},
    {"PS4 mode",
     "Modalità PS4"},
    {"Xbox mode",
     "Modalità Xbox"},
    {"PS5 mode",
     "Modalità PS5"},
    {" - battery ",
     " - batteria "},
    {" (full)",
     " (carica)"},
    {" (LOW)",
     " (SCARICA)"},
    {" - controller disconnected",
     " - controller scollegato"},
    {"Show stats",
     "Mostra statistiche"},
    {"Start with Windows",
     "Avvia con Windows"},
    {"Exit",
     "Esci"},
    {"SETTINGS",
     "IMPOSTAZIONI"},
    {"PS4 MODE",
     "MODALITÀ PS4"},
    {"XBOX MODE",
     "MODALITÀ XBOX"},
    {"PS5 MODE",
     "MODALITÀ PS5"},
    {"unknown",
     "sconosciuto"},
    {"  fully charged",
     "  carica completa"},
    {"  charging",
     "  in carica"},
    {"  LOW BATTERY",
     "  BATTERIA SCARICA"},
    {"Battery",
     "Batteria"},
    {"none",
     "nessuno"},
    {"Game",
     "Gioco"},
    {"Controller",
     "Controller"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth SCOLLEGATO"},
    {"not available (classic rumble only)",
     "non disponibile (solo vibrazione classica)"},
    {"Triggers",
     "Grilletti"},
    {"DSX mod: ",
     "Mod DSX: "},
    {"not available in this mode",
     "non disponibile in questa modalità"},
    {"plural|not available in this mode",
     "non disponibili in questa modalità"},
    {"Latency",
     "Latenza"},
    {"not used by the game",
     "non usato dal gioco"},
    {", volume ",
     ", volume "},
    {" (forced)",
     " (forzato)"},
    {"~%.0f ms added",
     "~%.0f ms aggiunti"},
    {", send %.1f ms",
     ", invio %.1f ms"},
    {", gaps ",
     ", buchi "},
    {"no haptics right now",
     "nessun feedback aptico ora"},
    {"Saver",
     "Risparmio"},
    {"% of sends skipped (silence)",
     "% di invii saltati (silenzio)"},
    {"off (battery_saver = no)",
     "disattivato (battery_saver = no)"},
    {"Mic button",
     "Tasto mic"},
    {" to hide",
     " per nascondere"},
    {" · hold it: settings",
     " · tieni premuto: impostazioni"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     ": impossibile registrare la scorciatoia (la usa un altro programma). Apri le statistiche con il tasto microfono o facendo clic sull'icona."},
    {"Could not create the tray icon.",
     "Impossibile creare l'icona nell'area di notifica."},
    {"USB/IP: unknown command ",
     "USB/IP: comando sconosciuto "},
    {"USB/IP: device imported by the client",
     "USB/IP: dispositivo importato dal client"},
    {"USB/IP: client disconnected",
     "USB/IP: client disconnesso"},
    {"USB/IP: unknown URB command ",
     "USB/IP: comando URB sconosciuto "},
    {"Microphone",
     "Microfono"},
    {": the game started streaming audio",
     ": il gioco ha iniziato a trasmettere audio"},
    {": streaming stopped",
     ": trasmissione interrotta"},
    {"Feature report 0x",
     "Feature report 0x"},
    {" not available on the controller",
     " non disponibile sul controller"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI: impossibile creare l'enumeratore dei dispositivi"},
    {"WASAPI: output device not available",
     "WASAPI: dispositivo di uscita non disponibile"},
    {"WASAPI: Activate failed",
     "WASAPI: Activate non riuscito"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI: GetMixFormat non riuscito"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI: Initialize (loopback) non riuscito"},
    {"WASAPI: GetService failed",
     "WASAPI: GetService non riuscito"},
    {"WASAPI: unsupported format",
     "WASAPI: formato non supportato"},
    {" (using channels ",
     " (uso dei canali "},
    {" and ",
     " e "},
    {"WASAPI: Start failed",
     "WASAPI: Start non riuscito"},
    {"Capturing: ",
     "Cattura: "},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI: dispositivo perso (è cambiata l'uscita predefinita?). Nuovo tentativo..."},
    {"no",
     "no"},
    {"Language",
     "Lingua"},
    {"auto",
     "auto"},
};

}  // namespace ds5
