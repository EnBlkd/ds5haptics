// SPDX-License-Identifier: MPL-2.0
// lang/ru.h - Русский (Russian)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangRuEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "DualSense не найден.\n"
     " - Он включён? Нажмите кнопку PS.\n"
     " - Он сопряжён по Bluetooth в параметрах Windows?\n"
     " - Если вы используете HidHide: разрешён ли ИМЕННО ЭТОТ путь к ds5haptics.exe в разделе 'Applications'?\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d не существует (всего их %zu).\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "DualSense подключён, но не по Bluetooth (по USB?). Отсоедините кабель.\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "ВНИМАНИЕ: по Bluetooth подключено контроллеров DualSense: %d; ds5haptics пока использует только один.\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "Используется [%d] %s  VID %04X PID %04X  %s  (вход %u / выход %u / feature %u байт)\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "ВНИМАНИЕ: эта программа рассчитана на Bluetooth; по USB тактильная отдача идёт через аудио.\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "ВНИМАНИЕ: дескриптор объявляет выходные отчёты по %u байт (< %zu). Отчёт 0x32 может быть отклонён.\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "Не удалось открыть контроллер (%s).\nЗакройте DSX, DS4Windows и любые другие программы, которые его используют.\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "ВНИМАНИЕ: не удалось прочитать feature-отчёт 0x05 (%s).\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "ВНИМАНИЕ: отчёт световой панели 0x31 не прошёл (%s).\n"},
    {"  Win MUTED",
     "  Win БЕЗ ЗВУКА"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " уровень [%s]%s%s%s  буфер %4.1f мс  провалы %u"},
    {" CLIPS",
     " КЛИППИНГ"},
    {"\nError writing report 0x32: %s\n",
     "\nОшибка записи отчёта 0x32: %s\n"},
    {"No report could be sent. Try --setreport.\n",
     "Не удалось отправить ни одного отчёта. Попробуйте --setreport.\n"},
    {"  failed ",
     "  сбой "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r отправлено %zu  сбоев %zu  запись %.2f/%.2f мс   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\nГотово: отправлено %zu, сбоев %zu, с опозданием %zu.\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "Воспроизведение %.2f с тактильной отдачи (отчёт каждые %.3f мс)%s. Ctrl+C — остановить.\n"},
    {" in a loop",
     " по кругу"},
    {"No DualSense found.\n",
     "DualSense не найден.\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "Не пришло ни одного входного отчёта (%s). Подвигайте стик и попробуйте снова.\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "Входные отчёты: полных (0x31) %d, базовых (0x01) %d, прочих %d. Последний: 0x%02X -> %s\n"},
    {"full mode, OK",
     "полный режим, OK"},
    {"still in basic mode",
     "всё ещё в базовом режиме"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "Если световая панель стала зелёной, запись по Bluetooth работает.\n"},
    {"No audio output devices found.\n",
     "Устройства вывода звука не найдены.\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "Устройства вывода (всё, что на них звучит, можно превратить в тактильную отдачу):\n"},
    {"   <- default",
     "   <- по умолчанию"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d не существует. Список: 'ds5haptics sources'.\n"},
    {"Could not capture audio from the selected output.\n",
     "Не удалось захватить звук с выбранного выхода.\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "Фиксированная сила %.0f%% (AGC) | громкость Windows %s | доп. усиление %.2f\n"},
    {"not compensated",
     "не компенсируется"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "Усиление %.2f (AGC выкл) | громкость Windows %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "ФНЧ %s | гейт %.3f | предбуфер %.0f мс\n"},
    {"off",
     "выкл"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "Включите музыку, видео или игру. Ctrl+C — остановить.\n"},
    {"Could not start in the background (%s).\n",
     "Не удалось запустить в фоне (%s).\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "ds5haptics работает в фоне (без окна).\n"
     "Журнал: %s\n"
     "Чтобы остановить: ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "ds5haptics уже запущен.\nИщите значок контроллера рядом с часами."},
    {"ds5haptics is not running.\n",
     "ds5haptics не запущен.\n"},
    {"ds5haptics was asked to stop.\n",
     "ds5haptics получил команду на остановку.\n"},
    {"Could not open the registry.\n",
     "Не удалось открыть реестр.\n"},
    {"Could not enable start with Windows.\n",
     "Не удалось включить автозапуск с Windows.\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "Готово: теперь ds5haptics запускается сам при входе в Windows (без окна).\nЕсли перенесёте программу в другую папку, выполните эту команду снова.\n"},
    {"Could not disable start with Windows.\n",
     "Не удалось отключить автозапуск с Windows.\n"},
    {"Start with Windows disabled.\n",
     "Автозапуск с Windows отключён.\n"},
    {"Start with Windows: ON\n  %s\n",
     "Автозапуск с Windows: ВКЛ\n  %s\n"},
    {"Start with Windows: off\n",
     "Автозапуск с Windows: выкл\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "HidHide не установлен (HidHideCLI.exe не найден).\n"},
    {"Hiding from games: %s\n",
     "Скрытие от игр: %s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "DualSense не найден по Bluetooth: включите его (кнопка PS) и снова выполните 'ds5haptics hidhide-setup'.\nПрограмма в любом случае разрешена в HidHide.\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "HidHideCLI завершился с кодом %d. Закройте окно настройки HidHide, если оно открыто,\nи попробуйте снова или настройте вручную (README).\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "Готово: программа разрешена в HidHide (%s)%s.\n"},
    {", Bluetooth controller hidden and hiding enabled",
     ", Bluetooth-контроллер скрыт, скрытие включено"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "Выключите и включите контроллер один раз, чтобы изменение вступило в силу.\n"},
    {"Controller battery: %d%%%s\n",
     "Заряд контроллера: %d%%%s\n"},
    {" (fully charged)",
     " (полностью заряжен)"},
    {" (charging)",
     " (заряжается)"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "Не удалось узнать заряд (контроллер не прислал полных отчётов).\n"},
    {"Per-game profiles: %s\n",
     "Профили игр: %s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "Открыто в Блокноте. Изменения применяются сами при сохранении.\n"},
    {"Open it with Notepad yourself.\n",
     "Откройте его в Блокноте сами.\n"},
    {"no instance path",
     "нет пути экземпляра"},
    {"HidHide not installed",
     "HidHide не установлен"},
    {"could not query HidHide",
     "не удалось опросить HidHide"},
    {"already hidden",
     "уже скрыт"},
    {"was NOT hidden: hidden now (",
     "НЕ был скрыт: теперь скрыт ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "НЕ скрыт, и скрыть не удалось (открыто окно HidHide?)"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "ds5haptics уже запущен (возможно, в фоне). Чтобы остановить: ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "Не удалось запустить Winsock.\n"},
    {"DualSense over Bluetooth with haptics",
     "DualSense по Bluetooth с тактильной отдачей"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "В меню «Пуск» создан ярлык \"ds5haptics\" (чтобы открыть снова).\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "Жду, пока вы включите DualSense (кнопка PS)...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "ВНИМАНИЕ: не удалось прочитать feature-отчёт 0x%02X с контроллера.\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] Игра запросила feature-отчёт 0x%02X: %s\n"},
    {"answered from cache",
     "ответ из кэша"},
    {"read from the controller",
     "прочитан с контроллера"},
    {"NOT available",
     "НЕДОСТУПЕН"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] Игра установила громкость динамика контроллера на %d (0x%02X)%s\n"},
    {" -> forced to maximum by the profile",
     " -> профиль принудительно ставит максимум"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] Выходные данные игры #%u (%zu байт)%s:\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — НЕ переданы (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] Ошибка передачи выходных данных контроллеру: %s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] Игра попыталась записать feature-отчёт 0x%02X (%zu байт), проигнорировано:\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "ВНИМАНИЕ: в этой сборке нет поддержки динамика (нет libopus). Соберите через build.bat с установленным CMake.\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] Получено непонятное UDP-сообщение: %.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] Подключился мод DSX (UDP 6969): триггеров %u, световых эффектов %u.\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] Не удалось открыть UDP-порт 6969 (запущен DSX?). Моды DSX не будут работать с ds5haptics.\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "Не удалось открыть порт 3240 на 127.0.0.1 (его использует другая программа USB/IP?).\n"},
    {"D-pad: move and change",
     "Крестовина: выбор и изменение"},
    {"Circle or mic button: save and close",
     "Круг или микрофон: сохранить и закрыть"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Bluetooth-контроллер переподключился через %.1f с (%s).\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide: %s. Настройки игры отправлены заново: отчётов %zu.\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] Связь с Bluetooth-контроллером потеряна (%s). Жду, пока он вернётся...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] После переподключения: полных отчётов (0x31) %d, базовых (0x01) %d%s\n"},
    {" — STUCK IN BASIC MODE",
     " — ЗАСТРЯЛ В БАЗОВОМ РЕЖИМЕ"},
    {"\nController battery: %d%%%s\n",
     "\nЗаряд контроллера: %d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\nНизкий заряд (%d%%): индикатор кнопки микрофона будет мигать.\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\nЗаряд: индикатор кнопки микрофона снова в обычном режиме (%d%%).\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\nВНИМАНИЕ: не удалось запустить кодировщик Opus; только тактильная отдача.\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\nСвет с экрана: вкл (изображение %dx%d).\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "Динамик включён (экспериментально): тактильная отдача + звук динамика в отчёте 0x36 (Opus).\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "Прямой режим: каждый отчёт отдачи (%d байт, %.1f мс) отправляется, как только есть звук.\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "Сервер USB/IP слушает 127.0.0.1:3240 (устройство 1-1).\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "usbip.exe не найден. Установите usbip-win2 или подключите вручную:\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "Подключение через usbip-win2...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "usbip attach завершился с кодом %d. Если он пишет 'access denied', запустите ds5haptics от имени администратора.\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4): обычная вибрация, без тактильной отдачи и адаптивных триггеров"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360: обычная вибрация, без тактильной отдачи и адаптивных триггеров"},
    {"PS5 (full DualSense)",
     "PS5 (полноценный DualSense)"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\nПереключение виртуального контроллера в режим %s...\n"},
    {"Virtual controller mode: %s.\n",
     "Режим виртуального контроллера: %s.\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "Пока это окно открыто, Windows видит выбранный контроллер совместимости.\nCtrl+C — остановить.\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "Пока это окно открыто, Windows видит проводной DualSense с динамиком.\n"
     "Микрофон контроллера по Bluetooth НЕ работает: выберите свой микрофон в Discord и других приложениях.\n"
     "Родная тактильная отдача игры (каналы 3 и 4 динамика) передаётся контроллеру по Bluetooth.\n"
     "Если Windows выберет контроллер как аудиовыход или микрофон, ds5haptics вернёт то устройство,\n"
     "которое было у вас (restore_audio в ds5haptics.ini).\n"
     "Ctrl+C — остановить.\n"
     "Скройте настоящий Bluetooth-контроллер через HidHide, чтобы игры не видели два контроллера.\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\nstats_hotkey = \"%s\" не распознано; сочетание клавиш не назначено.\n"},
    {"\nStart with Windows %s%s.\n",
     "\nАвтозапуск с Windows: %s%s.\n"},
    {"on",
     "вкл"},
    {" (could not be changed)",
     " (изменить не удалось)"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\nПрофиль %s%s%s: режим %s, динамик x%.1f, отдача x%.1f%s\n"},
    {" for ",
     " для "},
    {", controller volume at maximum",
     ", громкость контроллера на максимуме"},
    {"game sound only",
     "только звук игры"},
    {"all Windows sound (this Windows can't capture a single program)",
     "весь звук Windows (эта версия Windows не умеет захватывать одну программу)"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\nНе удалось захватить звук игры: ни имитации отдачи, ни динамика.\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\nИмитация отдачи%s из источника: %s (чувствительность %d).\n"},
    {", plus the sound with voices on the speaker,",
     ", а также звук с голосами в динамике,"},
    {", plus high-pitched sounds on the speaker,",
     ", а также высокие звуки в динамике,"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\nМеню настроек: сохранено изменений в ds5haptics.ini: %zu, раздел %s.\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\nМеню настроек: не удалось сохранить в ds5haptics.ini; возвращены прежние значения.\n"},
    {"\nController shaken: switching to %s mode",
     "\nКонтроллер встряхнули: переключение в режим %s"},
    {" and saving it in the [%s] profile.\n",
     " с сохранением в профиле [%s].\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "Если игра не увидит контроллер, перезапустите её.\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nWindows выбрала контроллер как аудиоустройство: возвращаю %s.\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini изменён: профили перезагружены.\n"},
    {"\n%s closed: back to the general profile.\n",
     "\nИгра %s закрыта: возврат к общему профилю.\n"},
    {"\nGame in the foreground: %s\n",
     "\nИгра на переднем плане: %s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "Игра без профиля: проверяю, использует ли она DualSense, пока вы играете (%u с работы с контроллером; экраны загрузки не считаются). Если нет — переключение в режим %s.\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s использует DualSense: остаёмся в режиме PS5.\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s не использует контроллеры: ничего не изменено.\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s не использует DualSense (%u с игры): переключение в режим %s"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     " с сохранением в ds5haptics.ini как [%s].\n"},
    {" (could not save it in ds5haptics.ini).\n",
     " (сохранить в ds5haptics.ini не удалось).\n"},
    {"virtual controller connected",
     "вирт. контроллер подключён"},
    {"connecting the virtual controller...",
     "подключение вирт. контроллера..."},
    {"waiting for usbip-win2",
     "ожидание usbip-win2"},
    {"simulated",
     "имитация"},
    {"silent",
     "тишина"},
    {"game sends none",
     "игра не шлёт"},
    {"no audio",
     "нет звука"},
    {" | gaps %u%s",
     " | пропуски %u%s"},
    {" | speaker: Opus ERROR",
     " | динамик: ОШИБКА Opus"},
    {" | speaker",
     " | динамик"},
    {" | buffer %2.0fms dropouts %u",
     " | буфер %2.0fмс провалы %u"},
    {"waiting",
     "ожидание"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | режим %s | BT %s %3.0fГц%s | выходы %-5u%s | %s удары %u динамик %u      "},
    {"simulated haptics",
     "имитация отдачи"},
    {"classic rumble",
     "обычная вибрация"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fГц%s | выходы %-5u%s | отдача [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\nЗакрытие виртуального контроллера...\n"},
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
     "ds5haptics — DualSense по Bluetooth с тактильной отдачей\n"
     "\n"
     "Использование:\n"
     "  ds5haptics list                      Список подключённых контроллеров DualSense\n"
     "  ds5haptics info                      Проверка полного режима и записи (зелёная световая панель)\n"
     "  ds5haptics test sine [Hz] [sec]      Синус (по умолчанию 150 Гц, 3 с)\n"
     "  ds5haptics test sweep [sec]          Свип 40-400 Гц\n"
     "  ds5haptics test pulses [sec]         Удары поочерёдно слева/справа\n"
     "  ds5haptics play file.wav             Воспроизвести WAV-файл как тактильную отдачу\n"
     "  ds5haptics raw file.raw              Сырые данные s8 стерео 3000 Гц (формат SAxense)\n"
     "  ds5haptics sources                   Список аудиовыходов Windows\n"
     "  ds5haptics live                      Превращать в отдачу всё, что звучит на ПК\n"
     "  ds5haptics virtual                   Создать виртуальный USB-DualSense (нужен usbip-win2)\n"
     "  ds5haptics background               То же, что 'virtual --speaker', без окна\n"
     "  ds5haptics stop                      Остановить фоновый экземпляр\n"
     "  ds5haptics autostart on|off|status   Автозапуск вместе с Windows\n"
     "  ds5haptics hidhide-setup             Автоматически настроить HidHide\n"
     "  ds5haptics config                    Открыть профили игр (режим, динамик, отдача, батарея)\n"
     "  ds5haptics battery                   Показать заряд контроллера\n"
     "\n"
     "Общие параметры:\n"
     "  --device N      Использовать контроллер N из 'list'\n"
     "  --gain G        Дополнительное усиление (1.0; live без AGC: 2.0)\n"
     "  --ch L,R        Используемые каналы, считая с 1 (4-канальный WAV: 3,4; live: 1,2)\n"
     "  --loop          Повторять файл до Ctrl+C\n"
     "  --setreport     Отправлять через HidD_SetOutputReport вместо WriteFile\n"
     "  --seq           Экспериментально: нумеровать отчёты в старшем полубайте байта 1\n"
     "  --no-lightbar   Не менять цвет световой панели\n"
     "  --lang CODE     Язык: en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (по умолчанию: язык Windows)\n"
     "\n"
     "Параметры 'live':\n"
     "  --source N      Выход для захвата, из 'sources' (по умолчанию: выход по умолчанию)\n"
     "  --lowpass Hz    ФНЧ, чтобы оставить басы и удары (300; 0 = выкл)\n"
     "  --gate X        Ниже этого уровня вибрации нет (0.001 с AGC, 0.01 без; 0 = выкл)\n"
     "  --latency ms    Предбуфер: меньше = быстрее, больше = меньше провалов (25)\n"
     "  --level X       Фиксированная сила отдачи, 0.05-1.0 (0.9 = 90%%)\n"
     "  --agc-release ms  Скорость адаптации при падении громкости (1000)\n"
     "  --no-agc        Без фиксированной силы: отдача следует за громкостью звука\n"
     "  --no-volcomp    Не компенсировать громкость Windows\n"
     "\n"
     "Параметры 'virtual':\n"
     "  --mode M        ps5, ps4 или xbox: каким игры видят контроллер (иначе решают профили)\n"
     "  --no-attach     Не запускать 'usbip attach' (подключите вручную)\n"
     "  --wait          Ждать включения контроллера, а не завершаться\n"
     "  --no-tray       Без значка в трее и панели статистики\n"
     "  --log file      Писать вывод в файл (без строки состояния)\n"
     "  --no-output     Диагностика: не передавать контроллеру выходные данные игры\n"
     "  --no-haptics    Не превращать звук игры в тактильную отдачу\n"
     "  --strip-audio-flags  Диагностика: не передавать настройки звука игры\n"
     "  --gain G        Усиление родной тактильной отдачи (1.0)\n"
     "  --speaker       Экспериментально: ещё и звук динамика контроллера\n"
     "  --normal        Режим с предбуфером (по умолчанию прямой режим, с меньшей задержкой)\n"
     "  --report-bytes N  Экспериментально, прямой режим: 32 = отчёт каждые 5.3 мс (по умолчанию 64)\n"
     "  --latency ms    Предбуфер для обычного режима (20)\n"},
    {"Missing value for %s\n",
     "Не указано значение для %s\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode должен быть ps5, ps4 или xbox\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes должен быть от 16 до 64\n"},
    {"--ch expects L,R\n",
     "--ch ожидает L,R\n"},
    {"ds5haptics in the background\n",
     "ds5haptics в фоне\n"},
    {"Unknown test: %s\n",
     "Неизвестный тест: %s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV: %u Гц, каналов: %u, %.2f с -> используются каналы %d и %d\n"},
    {"No samples to send.\n",
     "Нет сэмплов для отправки.\n"},
    {"Haptics",
     "Отдача"},
    {"Speaker",
     "Динамик"},
    {"Mode",
     "Режим"},
    {"Light bar",
     "Световая панель"},
    {"Screen light",
     "Свет с экрана"},
    {"Sensitivity",
     "Чувствительность"},
    {"Notice sounds",
     "Оповещения"},
    {"Notice volume",
     "Громкость"},
    {" (on close)",
     " (при закрытии)"},
    {"light|off",
     "выкл"},
    {"yes",
     "да"},
    {"Saves to [general] (all games)",
     "Сохраняется в [general] (все игры)"},
    {"Saves to [",
     "Сохраняется в ["},
    {"]   * = all games",
     "]   * = все игры"},
    {"not set",
     "не заданы"},
    {"no effect",
     "нет эффекта"},
    {"effect on",
     "эффект активен"},
    {"PS4 mode",
     "Режим PS4"},
    {"Xbox mode",
     "Режим Xbox"},
    {"PS5 mode",
     "Режим PS5"},
    {" - battery ",
     " - заряд "},
    {" (full)",
     " (полный)"},
    {" (LOW)",
     " (НИЗКИЙ)"},
    {" - controller disconnected",
     " - контроллер отключён"},
    {"Show stats",
     "Показать статистику"},
    {"Start with Windows",
     "Автозапуск с Windows"},
    {"Exit",
     "Выход"},
    {"SETTINGS",
     "НАСТРОЙКИ"},
    {"PS4 MODE",
     "РЕЖИМ PS4"},
    {"XBOX MODE",
     "РЕЖИМ XBOX"},
    {"PS5 MODE",
     "РЕЖИМ PS5"},
    {"unknown",
     "неизвестно"},
    {"  fully charged",
     "  полностью заряжен"},
    {"  charging",
     "  заряжается"},
    {"  LOW BATTERY",
     "  НИЗКИЙ ЗАРЯД"},
    {"Battery",
     "Батарея"},
    {"none",
     "нет"},
    {"Game",
     "Игра"},
    {"Controller",
     "Контроллер"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth ОТКЛЮЧЁН"},
    {"not available (classic rumble only)",
     "недоступно (только обычная вибрация)"},
    {"Triggers",
     "Триггеры"},
    {"DSX mod: ",
     "Мод DSX: "},
    {"not available in this mode",
     "недоступно в этом режиме"},
    {"plural|not available in this mode",
     "недоступны в этом режиме"},
    {"Latency",
     "Задержка"},
    {"not used by the game",
     "игра не использует"},
    {", volume ",
     ", громкость "},
    {" (forced)",
     " (принудительно)"},
    {"~%.0f ms added",
     "+~%.0f мс"},
    {", send %.1f ms",
     ", отправка %.1f мс"},
    {", gaps ",
     ", пропуски "},
    {"no haptics right now",
     "сейчас отдачи нет"},
    {"Saver",
     "Экономия"},
    {"% of sends skipped (silence)",
     "% отправок пропущено (тишина)"},
    {"off (battery_saver = no)",
     "выкл (battery_saver = no)"},
    {"Mic button",
     "Кнопка микрофона"},
    {" to hide",
     " — скрыть"},
    {" · hold it: settings",
     " · удержание: настройки"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     ": не удалось зарегистрировать сочетание клавиш (его использует другая программа). Открывайте статистику кнопкой микрофона или щелчком по значку."},
    {"Could not create the tray icon.",
     "Не удалось создать значок в трее."},
    {"USB/IP: unknown command ",
     "USB/IP: неизвестная команда "},
    {"USB/IP: device imported by the client",
     "USB/IP: клиент импортировал устройство"},
    {"USB/IP: client disconnected",
     "USB/IP: клиент отключился"},
    {"USB/IP: unknown URB command ",
     "USB/IP: неизвестная команда URB "},
    {"Microphone",
     "Микрофон"},
    {": the game started streaming audio",
     ": игра начала передавать звук"},
    {": streaming stopped",
     ": передача остановлена"},
    {"Feature report 0x",
     "Feature-отчёт 0x"},
    {" not available on the controller",
     " недоступен на контроллере"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI: не удалось создать перечислитель устройств"},
    {"WASAPI: output device not available",
     "WASAPI: устройство вывода недоступно"},
    {"WASAPI: Activate failed",
     "WASAPI: сбой Activate"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI: сбой GetMixFormat"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI: сбой Initialize (loopback)"},
    {"WASAPI: GetService failed",
     "WASAPI: сбой GetService"},
    {"WASAPI: unsupported format",
     "WASAPI: формат не поддерживается"},
    {" (using channels ",
     " (используются каналы "},
    {" and ",
     " и "},
    {"WASAPI: Start failed",
     "WASAPI: сбой Start"},
    {"Capturing: ",
     "Захват: "},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI: устройство потеряно (сменился выход по умолчанию?). Повторная попытка..."},
    {"no",
     "нет"},
    {"Language",
     "Язык"},
    {"auto",
     "авто"},
};

}  // namespace ds5
