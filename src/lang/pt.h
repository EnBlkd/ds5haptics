// SPDX-License-Identifier: MPL-2.0
// lang/pt.h - Português (Portuguese, Brazil)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangPtEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "Nenhum DualSense encontrado.\n"
     " - Está ligado? Aperte o botão PS.\n"
     " - Está pareado por Bluetooth nas Configurações do Windows?\n"
     " - Se você usa o HidHide: ESTE caminho do ds5haptics.exe está permitido em 'Applications'?\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d não existe (há %zu).\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "Há um DualSense conectado, mas não por Bluetooth (está no USB?). Desconecte o cabo.\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "AVISO: há %d controles DualSense conectados por Bluetooth; o ds5haptics usa apenas um por enquanto.\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "Usando [%d] %s  VID %04X PID %04X  %s  (entrada %u / saída %u / recurso %u bytes)\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "AVISO: este programa é para Bluetooth; por USB, a háptica vai pelo áudio.\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "AVISO: o descritor declara relatórios de saída de %u bytes (< %zu). O relatório 0x32 pode ser rejeitado.\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "Não foi possível abrir o controle (%s).\nFeche o DSX, o DS4Windows ou qualquer outro programa que o esteja usando.\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "AVISO: não foi possível ler o relatório de recurso 0x05 (%s).\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "AVISO: o relatório 0x31 da barra de luz falhou (%s).\n"},
    {"  Win MUTED",
     "  Win MUDO"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " nível [%s]%s%s%s  buffer %4.1f ms  cortes %u"},
    {" CLIPS",
     " SATURA"},
    {"\nError writing report 0x32: %s\n",
     "\nErro ao gravar o relatório 0x32: %s\n"},
    {"No report could be sent. Try --setreport.\n",
     "Nenhum relatório pôde ser enviado. Tente --setreport.\n"},
    {"  failed ",
     "  falhou "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r enviados %zu  falhas %zu  escrita %.2f/%.2f ms   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\nPronto: %zu enviados, %zu com falha, %zu atrasados.\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "Reproduzindo %.2f s de háptica (um relatório a cada %.3f ms)%s. Ctrl+C para parar.\n"},
    {" in a loop",
     " em loop"},
    {"No DualSense found.\n",
     "Nenhum DualSense encontrado.\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "Nenhum relatório de entrada chegou (%s). Mova um analógico e tente de novo.\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "Relatórios de entrada: %d completos (0x31), %d básicos (0x01), %d outros. Último: 0x%02X -> %s\n"},
    {"full mode, OK",
     "modo completo, OK"},
    {"still in basic mode",
     "ainda no modo básico"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "Se a barra de luz ficou verde, a escrita por Bluetooth funciona.\n"},
    {"No audio output devices found.\n",
     "Nenhum dispositivo de saída de áudio encontrado.\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "Dispositivos de saída (o que tocar neles pode virar háptica):\n"},
    {"   <- default",
     "   <- padrão"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d não existe. Use 'ds5haptics sources' para ver a lista.\n"},
    {"Could not capture audio from the selected output.\n",
     "Não foi possível capturar o áudio da saída selecionada.\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "Intensidade fixa em %.0f%% (AGC) | volume do Windows %s | ganho extra %.2f\n"},
    {"not compensated",
     "não compensado"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "Ganho %.2f (AGC desativado) | volume do Windows %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "Passa-baixa %s | gate %.3f | pré-buffer %.0f ms\n"},
    {"off",
     "desativado"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "Toque uma música, um vídeo ou um jogo. Ctrl+C para parar.\n"},
    {"Could not start in the background (%s).\n",
     "Não foi possível iniciar em segundo plano (%s).\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "O ds5haptics está rodando em segundo plano (sem janela).\n"
     "Log: %s\n"
     "Para encerrar: ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "O ds5haptics já está em execução.\nProcure o ícone do controle ao lado do relógio."},
    {"ds5haptics is not running.\n",
     "O ds5haptics não está em execução.\n"},
    {"ds5haptics was asked to stop.\n",
     "Foi pedido ao ds5haptics que encerre.\n"},
    {"Could not open the registry.\n",
     "Não foi possível abrir o Registro.\n"},
    {"Could not enable start with Windows.\n",
     "Não foi possível ativar o início com o Windows.\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "Pronto: o ds5haptics agora inicia sozinho quando você entra no Windows (sem janela).\nSe mover o programa para outra pasta, execute isto de novo.\n"},
    {"Could not disable start with Windows.\n",
     "Não foi possível desativar o início com o Windows.\n"},
    {"Start with Windows disabled.\n",
     "Início com o Windows desativado.\n"},
    {"Start with Windows: ON\n  %s\n",
     "Iniciar com o Windows: ATIVADO\n  %s\n"},
    {"Start with Windows: off\n",
     "Iniciar com o Windows: desativado\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "O HidHide não está instalado (HidHideCLI.exe não encontrado).\n"},
    {"Hiding from games: %s\n",
     "Ocultando dos jogos: %s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "O DualSense não foi encontrado por Bluetooth: ligue-o (botão PS) e execute 'ds5haptics hidhide-setup' de novo.\nO programa já está permitido no HidHide de qualquer forma.\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "O HidHideCLI terminou com o código %d. Feche a janela de configuração do HidHide, se estiver aberta,\ne tente de novo, ou configure manualmente (README).\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "Pronto: programa permitido no HidHide (%s)%s.\n"},
    {", Bluetooth controller hidden and hiding enabled",
     ", controle Bluetooth oculto e ocultação ativada"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "Desligue e ligue o controle uma vez para a mudança ter efeito.\n"},
    {"Controller battery: %d%%%s\n",
     "Bateria do controle: %d%%%s\n"},
    {" (fully charged)",
     " (carga completa)"},
    {" (charging)",
     " (carregando)"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "Não foi possível ler a bateria (o controle não enviou relatórios completos).\n"},
    {"Per-game profiles: %s\n",
     "Perfis por jogo: %s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "Aberto no Bloco de Notas. As mudanças se aplicam sozinhas quando você salva.\n"},
    {"Open it with Notepad yourself.\n",
     "Abra você mesmo com o Bloco de Notas.\n"},
    {"no instance path",
     "sem caminho de instância"},
    {"HidHide not installed",
     "HidHide não instalado"},
    {"could not query HidHide",
     "não foi possível consultar o HidHide"},
    {"already hidden",
     "já estava oculto"},
    {"was NOT hidden: hidden now (",
     "NÃO estava oculto: agora está ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "NÃO está oculto e não foi possível ocultá-lo (a janela do HidHide está aberta?)"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "O ds5haptics já está em execução (talvez em segundo plano). Para encerrar: ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "Não foi possível iniciar o Winsock.\n"},
    {"DualSense over Bluetooth with haptics",
     "DualSense por Bluetooth com háptica"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "Atalho \"ds5haptics\" criado no menu Iniciar (para abrir de novo).\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "Esperando você ligar o DualSense (botão PS)...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "AVISO: não foi possível ler o relatório de recurso 0x%02X do controle.\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] O jogo pediu o relatório de recurso 0x%02X: %s\n"},
    {"answered from cache",
     "respondido do cache"},
    {"read from the controller",
     "lido do controle"},
    {"NOT available",
     "NÃO disponível"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] O jogo definiu o volume do alto-falante do controle em %d (0x%02X)%s\n"},
    {" -> forced to maximum by the profile",
     " -> forçado ao máximo pelo perfil"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] Saída do jogo #%u (%zu bytes)%s:\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — NÃO repassada (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] Erro ao repassar a saída ao controle: %s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] O jogo tentou gravar o relatório de recurso 0x%02X (%zu bytes), ignorado:\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "AVISO: esta compilação não tem suporte a alto-falante (falta a libopus). Compile com build.bat com o CMake instalado.\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] Chegou uma mensagem UDP que não foi entendida: %.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] Um mod do DSX se conectou (UDP 6969): %u gatilho(s), %u luz(es).\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] Não foi possível abrir a porta UDP 6969 (o DSX está aberto?). Os mods do DSX não vão funcionar com o ds5haptics.\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "Não foi possível abrir a porta 3240 em 127.0.0.1 (outro programa USB/IP está usando?).\n"},
    {"D-pad: move and change",
     "Direcional: mover e alterar"},
    {"Circle or mic button: save and close",
     "Círculo ou botão do mic: salvar e fechar"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Controle Bluetooth reconectado após %.1f s (%s).\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide: %s. Ajustes do jogo reenviados: %zu relatórios.\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] A conexão com o controle Bluetooth caiu (%s). Esperando ele voltar...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] Após reconectar: %d relatórios completos (0x31), %d básicos (0x01)%s\n"},
    {" — STUCK IN BASIC MODE",
     " — PRESO NO MODO BÁSICO"},
    {"\nController battery: %d%%%s\n",
     "\nBateria do controle: %d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\nBateria fraca (%d%%): a luz do botão do microfone vai ficar pulsando.\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\nBateria: a luz do botão do microfone voltou ao normal (%d%%).\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\nAVISO: não foi possível iniciar o codificador Opus; só háptica.\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\nLuz da tela: ativada (imagem de %dx%d).\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "Alto-falante ativado (experimental): háptica + som do alto-falante no relatório 0x36 (Opus).\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "Modo direto: cada relatório de háptica (%d bytes, %.1f ms) é enviado assim que há áudio.\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "Servidor USB/IP escutando em 127.0.0.1:3240 (dispositivo 1-1).\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "usbip.exe não encontrado. Instale o usbip-win2 ou conecte manualmente com:\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "Conectando pelo usbip-win2...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "O usbip attach terminou com o código %d. Se aparecer 'access denied', execute o ds5haptics como administrador.\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4): vibração clássica, sem háptica nem gatilhos adaptáveis"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360: vibração clássica, sem háptica nem gatilhos adaptáveis"},
    {"PS5 (full DualSense)",
     "PS5 (DualSense completo)"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\nMudando o controle virtual para o modo %s...\n"},
    {"Virtual controller mode: %s.\n",
     "Modo do controle virtual: %s.\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "Enquanto isto estiver aberto, o Windows vê o controle de compatibilidade selecionado.\nCtrl+C para parar.\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "Enquanto isto estiver aberto, o Windows vê um DualSense com fio, com alto-falante.\n"
     "O microfone do controle NÃO funciona por Bluetooth: escolha seu próprio microfone no Discord e em outros apps.\n"
     "A háptica nativa do jogo (canais 3 e 4 do alto-falante) é enviada ao controle por Bluetooth.\n"
     "Se o Windows escolher o controle como saída de áudio ou microfone, o ds5haptics volta para o que\n"
     "você tinha (restore_audio no ds5haptics.ini).\n"
     "Ctrl+C para parar.\n"
     "Oculte o controle Bluetooth real com o HidHide para os jogos não verem dois controles.\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\nstats_hotkey = \"%s\" não foi entendido; sem atalho de teclado.\n"},
    {"\nStart with Windows %s%s.\n",
     "\nIniciar com o Windows: %s%s.\n"},
    {"on",
     "ativado"},
    {" (could not be changed)",
     " (não foi possível alterar)"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\nPerfil %s%s%s: modo %s, alto-falante x%.1f, háptica x%.1f%s\n"},
    {" for ",
     " para "},
    {", controller volume at maximum",
     ", volume do controle no máximo"},
    {"game sound only",
     "só o som do jogo"},
    {"all Windows sound (this Windows can't capture a single program)",
     "todo o som do Windows (este Windows não consegue capturar um único programa)"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\nNão foi possível capturar o som do jogo: sem háptica simulada nem alto-falante.\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\nHáptica simulada%s usando %s (sensibilidade %d).\n"},
    {", plus the sound with voices on the speaker,",
     ", mais o som com vozes no alto-falante,"},
    {", plus high-pitched sounds on the speaker,",
     ", mais os sons agudos no alto-falante,"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\nMenu de ajustes: %zu alteração(ões) salva(s) no ds5haptics.ini, em %s.\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\nMenu de ajustes: não foi possível salvar no ds5haptics.ini; os valores anteriores voltaram.\n"},
    {"\nController shaken: switching to %s mode",
     "\nControle sacudido: mudando para o modo %s"},
    {" and saving it in the [%s] profile.\n",
     " e salvando no perfil [%s].\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "Se o jogo não reconhecer o controle, reinicie-o.\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nO Windows tinha escolhido o controle como dispositivo de áudio: voltando para %s.\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini alterado: perfis recarregados.\n"},
    {"\n%s closed: back to the general profile.\n",
     "\n%s fechado: de volta ao perfil geral.\n"},
    {"\nGame in the foreground: %s\n",
     "\nJogo em primeiro plano: %s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "Jogo sem perfil: observando se ele usa o DualSense enquanto você joga (%u s de uso do controle; telas de carregamento não contam). Se não usar, mudando para o modo %s.\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s usa o DualSense: continuando no modo PS5.\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s não usa controles: nada foi alterado.\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s não usou o DualSense em %u s de jogo: mudando para o modo %s"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     " e salvando no ds5haptics.ini como [%s].\n"},
    {" (could not save it in ds5haptics.ini).\n",
     " (não foi possível salvar no ds5haptics.ini).\n"},
    {"virtual controller connected",
     "controle virtual conectado"},
    {"connecting the virtual controller...",
     "conectando o controle virtual..."},
    {"waiting for usbip-win2",
     "aguardando o usbip-win2"},
    {"simulated",
     "simulada"},
    {"silent",
     "em silêncio"},
    {"game sends none",
     "o jogo não envia"},
    {"no audio",
     "sem áudio"},
    {" | gaps %u%s",
     " | lacunas %u%s"},
    {" | speaker: Opus ERROR",
     " | alto-falante: ERRO do Opus"},
    {" | speaker",
     " | alto-falante"},
    {" | buffer %2.0fms dropouts %u",
     " | buffer %2.0fms cortes %u"},
    {"waiting",
     "aguardando"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | modo %s | BT %s %3.0fHz%s | saídas %-5u%s | %s impactos %u alto-falante %u      "},
    {"simulated haptics",
     "háptica simulada"},
    {"classic rumble",
     "vibração clássica"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fHz%s | saídas %-5u%s | háptica [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\nFechando o controle virtual...\n"},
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
     "ds5haptics — DualSense por Bluetooth com háptica\n"
     "\n"
     "Uso:\n"
     "  ds5haptics list                      Lista os controles DualSense conectados\n"
     "  ds5haptics info                      Verifica o modo completo e a escrita (barra de luz verde)\n"
     "  ds5haptics test sine [Hz] [sec]      Senoide (padrão 150 Hz, 3 s)\n"
     "  ds5haptics test sweep [sec]          Varredura de 40 a 400 Hz\n"
     "  ds5haptics test pulses [sec]         Toques alternando esquerda/direita\n"
     "  ds5haptics play file.wav             Reproduz um arquivo WAV como háptica\n"
     "  ds5haptics raw file.raw              s8 estéreo bruto a 3000 Hz (formato SAxense)\n"
     "  ds5haptics sources                   Lista as saídas de áudio do Windows\n"
     "  ds5haptics live                      Transforma em háptica o que estiver tocando no PC\n"
     "  ds5haptics virtual                   Cria um DualSense USB virtual (requer usbip-win2)\n"
     "  ds5haptics background               Igual a 'virtual --speaker', sem janela\n"
     "  ds5haptics stop                      Encerra a instância em segundo plano\n"
     "  ds5haptics autostart on|off|status   Iniciar sozinho com o Windows\n"
     "  ds5haptics hidhide-setup             Configura o HidHide automaticamente\n"
     "  ds5haptics config                    Abre os perfis por jogo (modo, alto-falante, háptica, bateria)\n"
     "  ds5haptics battery                   Mostra a bateria do controle\n"
     "\n"
     "Opções gerais:\n"
     "  --device N      Usa o controle N de 'list'\n"
     "  --gain G        Ganho extra (1.0; live sem AGC: 2.0)\n"
     "  --ch L,R        Canais a usar, a partir de 1 (WAV de 4 canais: 3,4; live: 1,2)\n"
     "  --loop          Repete o arquivo até Ctrl+C\n"
     "  --setreport     Envia com HidD_SetOutputReport em vez de WriteFile\n"
     "  --seq           Experimental: numera os relatórios no nibble alto do byte 1\n"
     "  --no-lightbar   Não muda a cor da barra de luz\n"
     "  --lang CODE     Idioma: en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (padrão: o idioma do Windows)\n"
     "\n"
     "Opções de 'live':\n"
     "  --source N      Saída a capturar, de 'sources' (padrão: a saída padrão)\n"
     "  --lowpass Hz    Passa-baixa para manter graves e impactos (300; 0 = desativado)\n"
     "  --gate X        Abaixo deste nível não há vibração (0.001 com AGC, 0.01 sem; 0 = desativado)\n"
     "  --latency ms    Pré-buffer: menos = mais rápido, mais = menos cortes (25)\n"
     "  --level X       Intensidade fixa da háptica, 0.05-1.0 (0.9 = 90%%)\n"
     "  --agc-release ms  Rapidez com que se adapta quando o volume cai (1000)\n"
     "  --no-agc        Sem intensidade fixa: a háptica acompanha o volume do áudio\n"
     "  --no-volcomp    Não compensa o volume do Windows\n"
     "\n"
     "Opções de 'virtual':\n"
     "  --mode M        ps5, ps4 ou xbox: como os jogos veem o controle (senão, os perfis decidem)\n"
     "  --no-attach     Não executa 'usbip attach' (conecte manualmente)\n"
     "  --wait          Espera o controle ser ligado em vez de sair\n"
     "  --no-tray       Sem ícone na bandeja nem painel de estatísticas\n"
     "  --log file      Grava a saída em um arquivo (sem linha de status)\n"
     "  --no-output     Diagnóstico: não repassa as saídas do jogo ao controle\n"
     "  --no-haptics    Não transforma o áudio do jogo em háptica\n"
     "  --strip-audio-flags  Diagnóstico: não repassa as configurações de áudio do jogo\n"
     "  --gain G        Ganho da háptica nativa (1.0)\n"
     "  --speaker       Experimental: também o som do alto-falante do controle\n"
     "  --normal        Modo com pré-buffer (o padrão é o modo direto, com menor latência)\n"
     "  --report-bytes N  Experimental, modo direto: 32 = um relatório a cada 5.3 ms (padrão 64)\n"
     "  --latency ms    Pré-buffer do modo normal (20)\n"},
    {"Missing value for %s\n",
     "Falta o valor de %s\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode deve ser ps5, ps4 ou xbox\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes deve estar entre 16 e 64\n"},
    {"--ch expects L,R\n",
     "--ch espera L,R\n"},
    {"ds5haptics in the background\n",
     "ds5haptics em segundo plano\n"},
    {"Unknown test: %s\n",
     "Teste desconhecido: %s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV: %u Hz, %u canais, %.2f s -> usando os canais %d e %d\n"},
    {"No samples to send.\n",
     "Não há amostras para enviar.\n"},
    {"Haptics",
     "Háptica"},
    {"Speaker",
     "Alto-falante"},
    {"Mode",
     "Modo"},
    {"Light bar",
     "Barra de luz"},
    {"Screen light",
     "Luz da tela"},
    {"Sensitivity",
     "Sensibilidade"},
    {"Notice sounds",
     "Sons de aviso"},
    {"Notice volume",
     "Volume dos avisos"},
    {" (on close)",
     " (ao fechar)"},
    {"light|off",
     "apagada"},
    {"yes",
     "sim"},
    {"Saves to [general] (all games)",
     "Salva em [general] (todos os jogos)"},
    {"Saves to [",
     "Salva em ["},
    {"]   * = all games",
     "]   * = todos os jogos"},
    {"not set",
     "não definidos"},
    {"no effect",
     "sem efeito"},
    {"effect on",
     "efeito ativo"},
    {"PS4 mode",
     "Modo PS4"},
    {"Xbox mode",
     "Modo Xbox"},
    {"PS5 mode",
     "Modo PS5"},
    {" - battery ",
     " - bateria "},
    {" (full)",
     " (cheia)"},
    {" (LOW)",
     " (FRACA)"},
    {" - controller disconnected",
     " - controle desconectado"},
    {"Show stats",
     "Mostrar estatísticas"},
    {"Start with Windows",
     "Iniciar com o Windows"},
    {"Exit",
     "Sair"},
    {"SETTINGS",
     "AJUSTES"},
    {"PS4 MODE",
     "MODO PS4"},
    {"XBOX MODE",
     "MODO XBOX"},
    {"PS5 MODE",
     "MODO PS5"},
    {"unknown",
     "desconhecido"},
    {"  fully charged",
     "  carga completa"},
    {"  charging",
     "  carregando"},
    {"  LOW BATTERY",
     "  BATERIA FRACA"},
    {"Battery",
     "Bateria"},
    {"none",
     "nenhum"},
    {"Game",
     "Jogo"},
    {"Controller",
     "Controle"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth DESCONECTADO"},
    {"not available (classic rumble only)",
     "indisponível (só vibração clássica)"},
    {"Triggers",
     "Gatilhos"},
    {"DSX mod: ",
     "Mod do DSX: "},
    {"not available in this mode",
     "indisponível neste modo"},
    {"plural|not available in this mode",
     "indisponíveis neste modo"},
    {"Latency",
     "Latência"},
    {"not used by the game",
     "não usado pelo jogo"},
    {", volume ",
     ", volume "},
    {" (forced)",
     " (forçado)"},
    {"~%.0f ms added",
     "~%.0f ms a mais"},
    {", send %.1f ms",
     ", envio %.1f ms"},
    {", gaps ",
     ", lacunas "},
    {"no haptics right now",
     "sem háptica no momento"},
    {"Saver",
     "Economia"},
    {"% of sends skipped (silence)",
     "% dos envios pulados (silêncio)"},
    {"off (battery_saver = no)",
     "desativada (battery_saver = no)"},
    {"Mic button",
     "Botão do mic"},
    {" to hide",
     " para ocultar"},
    {" · hold it: settings",
     " · segure: ajustes"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     ": não foi possível registrar o atalho (outro programa o usa). Abra as estatísticas com o botão do microfone ou clicando no ícone."},
    {"Could not create the tray icon.",
     "Não foi possível criar o ícone da bandeja."},
    {"USB/IP: unknown command ",
     "USB/IP: comando desconhecido "},
    {"USB/IP: device imported by the client",
     "USB/IP: dispositivo importado pelo cliente"},
    {"USB/IP: client disconnected",
     "USB/IP: cliente desconectado"},
    {"USB/IP: unknown URB command ",
     "USB/IP: comando URB desconhecido "},
    {"Microphone",
     "Microfone"},
    {": the game started streaming audio",
     ": o jogo começou a transmitir áudio"},
    {": streaming stopped",
     ": a transmissão parou"},
    {"Feature report 0x",
     "Relatório de recurso 0x"},
    {" not available on the controller",
     " não disponível no controle"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI: não foi possível criar o enumerador de dispositivos"},
    {"WASAPI: output device not available",
     "WASAPI: dispositivo de saída indisponível"},
    {"WASAPI: Activate failed",
     "WASAPI: Activate falhou"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI: GetMixFormat falhou"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI: Initialize (loopback) falhou"},
    {"WASAPI: GetService failed",
     "WASAPI: GetService falhou"},
    {"WASAPI: unsupported format",
     "WASAPI: formato não suportado"},
    {" (using channels ",
     " (usando os canais "},
    {" and ",
     " e "},
    {"WASAPI: Start failed",
     "WASAPI: Start falhou"},
    {"Capturing: ",
     "Capturando: "},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI: dispositivo perdido (a saída padrão mudou?). Tentando de novo..."},
    {"no",
     "não"},
    {"Language",
     "Idioma"},
    {"auto",
     "auto"},
};

}  // namespace ds5
