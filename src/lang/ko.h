// SPDX-License-Identifier: MPL-2.0
// lang/ko.h - 한국어 (Korean)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangKoEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "DualSense를 찾지 못했습니다.\n"
     " - 켜져 있나요? PS 버튼을 누르세요.\n"
     " - Windows 설정에서 Bluetooth로 페어링되어 있나요?\n"
     " - HidHide를 쓴다면: ds5haptics.exe의 지금 이 경로가 'Applications'에 허용되어 있나요?\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d 은(는) 없습니다 (%zu개 있음).\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "DualSense가 연결되어 있지만 Bluetooth가 아닙니다 (USB인가요?). 케이블을 뽑으세요.\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "경고: DualSense %d개가 Bluetooth로 연결되어 있습니다. ds5haptics는 현재 하나만 사용합니다.\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "사용: [%d] %s  VID %04X PID %04X  %s  (입력 %u / 출력 %u / 기능 %u 바이트)\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "경고: 이 프로그램은 Bluetooth용입니다. USB에서는 햅틱이 오디오로 전달됩니다.\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "경고: 디스크립터가 %u바이트 출력 리포트를 선언합니다 (< %zu). 리포트 0x32가 거부될 수 있습니다.\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "컨트롤러를 열 수 없습니다 (%s).\nDSX, DS4Windows 등 컨트롤러를 사용 중인 프로그램을 닫으세요.\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "경고: 기능 리포트 0x05를 읽을 수 없습니다 (%s).\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "경고: 라이트바 리포트 0x31 전송 실패 (%s).\n"},
    {"  Win MUTED",
     "  Win 음소거"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " 레벨 [%s]%s%s%s  버퍼 %4.1f ms  끊김 %u"},
    {" CLIPS",
     " 클리핑"},
    {"\nError writing report 0x32: %s\n",
     "\n리포트 0x32 쓰기 오류: %s\n"},
    {"No report could be sent. Try --setreport.\n",
     "리포트를 하나도 보내지 못했습니다. --setreport 를 써 보세요.\n"},
    {"  failed ",
     "  실패 "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r 전송 %zu  실패 %zu  쓰기 %.2f/%.2f ms   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\n완료: 전송 %zu, 실패 %zu, 지연 %zu.\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "햅틱 %.2f초 재생 중 (리포트 간격 %.3f ms)%s. Ctrl+C로 중지.\n"},
    {" in a loop",
     ", 반복"},
    {"No DualSense found.\n",
     "DualSense를 찾지 못했습니다.\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "입력 리포트가 오지 않았습니다 (%s). 스틱을 움직인 뒤 다시 시도하세요.\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "입력 리포트: 전체 %d개 (0x31), 기본 %d개 (0x01), 기타 %d개. 마지막: 0x%02X -> %s\n"},
    {"full mode, OK",
     "전체 모드, 정상"},
    {"still in basic mode",
     "아직 기본 모드"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "라이트바가 초록색으로 바뀌었다면 Bluetooth 쓰기가 동작하는 것입니다.\n"},
    {"No audio output devices found.\n",
     "오디오 출력 장치를 찾지 못했습니다.\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "출력 장치 (여기서 재생되는 소리를 햅틱으로 바꿀 수 있습니다):\n"},
    {"   <- default",
     "   <- 기본 장치"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d 은(는) 없습니다. 'ds5haptics sources'로 목록을 확인하세요.\n"},
    {"Could not capture audio from the selected output.\n",
     "선택한 출력의 오디오를 캡처할 수 없습니다.\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "고정 세기 %.0f%% (AGC) | Windows 볼륨 %s | 추가 게인 %.2f\n"},
    {"not compensated",
     "보정 안 함"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "게인 %.2f (AGC 끔) | Windows 볼륨 %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "로우패스 %s | 게이트 %.3f | 프리버퍼 %.0f ms\n"},
    {"off",
     "꺼짐"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "음악, 영상, 게임을 재생하세요. Ctrl+C로 중지.\n"},
    {"Could not start in the background (%s).\n",
     "백그라운드로 시작할 수 없습니다 (%s).\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "ds5haptics가 백그라운드에서 실행 중입니다 (창 없음).\n"
     "로그: %s\n"
     "중지하려면: ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "ds5haptics가 이미 실행 중입니다.\n시계 옆의 컨트롤러 아이콘을 찾아보세요."},
    {"ds5haptics is not running.\n",
     "ds5haptics가 실행 중이 아닙니다.\n"},
    {"ds5haptics was asked to stop.\n",
     "ds5haptics에 종료를 요청했습니다.\n"},
    {"Could not open the registry.\n",
     "레지스트리를 열 수 없습니다.\n"},
    {"Could not enable start with Windows.\n",
     "Windows 시작 시 실행을 켤 수 없습니다.\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "완료: 이제 Windows에 로그인하면 ds5haptics가 자동으로 시작됩니다 (창 없음).\n프로그램을 다른 폴더로 옮기면 이 명령을 다시 실행하세요.\n"},
    {"Could not disable start with Windows.\n",
     "Windows 시작 시 실행을 끌 수 없습니다.\n"},
    {"Start with Windows disabled.\n",
     "Windows 시작 시 실행을 껐습니다.\n"},
    {"Start with Windows: ON\n  %s\n",
     "Windows 시작 시 실행: 켜짐\n  %s\n"},
    {"Start with Windows: off\n",
     "Windows 시작 시 실행: 꺼짐\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "HidHide가 설치되어 있지 않습니다 (HidHideCLI.exe를 찾을 수 없음).\n"},
    {"Hiding from games: %s\n",
     "게임에서 숨기기: %s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "Bluetooth에서 DualSense를 찾지 못했습니다: 컨트롤러를 켜고 (PS 버튼) 'ds5haptics hidhide-setup'을 다시 실행하세요.\n프로그램은 HidHide에 허용해 두었습니다.\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "HidHideCLI가 코드 %d(으)로 종료되었습니다. HidHide 설정 창이 열려 있으면 닫고\n다시 시도하거나, 직접 설정하세요 (README).\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "완료: 프로그램을 HidHide에 허용했습니다 (%s)%s.\n"},
    {", Bluetooth controller hidden and hiding enabled",
     ", Bluetooth 컨트롤러를 숨기고 숨김 기능을 켰습니다"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "변경 사항을 적용하려면 컨트롤러를 한 번 껐다 켜세요.\n"},
    {"Controller battery: %d%%%s\n",
     "컨트롤러 배터리: %d%%%s\n"},
    {" (fully charged)",
     " (완전 충전)"},
    {" (charging)",
     " (충전 중)"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "배터리를 읽을 수 없습니다 (컨트롤러가 전체 리포트를 보내지 않음).\n"},
    {"Per-game profiles: %s\n",
     "게임별 프로필: %s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "메모장으로 열었습니다. 저장하면 변경 사항이 자동으로 적용됩니다.\n"},
    {"Open it with Notepad yourself.\n",
     "메모장으로 직접 여세요.\n"},
    {"no instance path",
     "인스턴스 경로 없음"},
    {"HidHide not installed",
     "HidHide 미설치"},
    {"could not query HidHide",
     "HidHide를 조회할 수 없음"},
    {"already hidden",
     "이미 숨겨져 있음"},
    {"was NOT hidden: hidden now (",
     "숨겨져 있지 않았음: 지금 숨김 ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "숨겨져 있지 않고 숨길 수도 없음 (HidHide 창이 열려 있나요?)"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "ds5haptics가 이미 실행 중입니다 (백그라운드일 수 있음). 중지하려면: ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "Winsock을 시작할 수 없습니다.\n"},
    {"DualSense over Bluetooth with haptics",
     "Bluetooth DualSense 햅틱"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "시작 메뉴에 \"ds5haptics\" 바로 가기를 만들었습니다 (다시 열 때 사용).\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "DualSense를 켜기를 기다리는 중 (PS 버튼)...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "경고: 컨트롤러에서 기능 리포트 0x%02X를 읽을 수 없습니다.\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] 게임이 기능 리포트 0x%02X를 요청함: %s\n"},
    {"answered from cache",
     "캐시에서 응답"},
    {"read from the controller",
     "컨트롤러에서 읽음"},
    {"NOT available",
     "사용할 수 없음"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] 게임이 컨트롤러 스피커 볼륨을 %d (0x%02X)(으)로 설정함%s\n"},
    {" -> forced to maximum by the profile",
     " -> 프로필에 따라 최대로 고정"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] 게임 출력 #%u (%zu 바이트)%s:\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — 전달하지 않음 (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] 출력을 컨트롤러로 전달하는 중 오류: %s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] 게임이 기능 리포트 0x%02X (%zu 바이트)를 쓰려 했으나 무시함:\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "경고: 이 빌드에는 스피커 지원이 없습니다 (libopus 없음). CMake를 설치하고 build.bat으로 빌드하세요.\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] 이해할 수 없는 UDP 메시지를 받음: %.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] DSX 모드가 연결됨 (UDP 6969): 트리거 %u개, 라이트 %u개.\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] UDP 포트 6969를 열 수 없습니다 (DSX가 실행 중인가요?). DSX 모드는 ds5haptics에서 동작하지 않습니다.\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "127.0.0.1의 포트 3240을 열 수 없습니다 (다른 USB/IP 프로그램이 사용 중인가요?).\n"},
    {"D-pad: move and change",
     "방향키: 이동 및 변경"},
    {"Circle or mic button: save and close",
     "○ 또는 마이크 버튼: 저장 후 닫기"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Bluetooth 컨트롤러가 %.1f초 만에 다시 연결됨 (%s).\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide: %s. 게임 설정 재전송: 리포트 %zu개.\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] Bluetooth 컨트롤러와의 연결이 끊어짐 (%s). 다시 연결되기를 기다리는 중...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] 재연결 후: 전체 리포트 %d개 (0x31), 기본 %d개 (0x01)%s\n"},
    {" — STUCK IN BASIC MODE",
     " — 기본 모드에 멈춰 있음"},
    {"\nController battery: %d%%%s\n",
     "\n컨트롤러 배터리: %d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\n배터리 부족 (%d%%): 마이크 버튼 표시등이 계속 깜빡입니다.\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\n배터리: 마이크 버튼 표시등이 정상으로 돌아왔습니다 (%d%%).\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\n경고: Opus 인코더를 시작할 수 없습니다. 햅틱만 동작합니다.\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\n화면 색 따라가기: 켜짐 (%dx%d 이미지).\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "스피커 사용 (실험적): 햅틱 + 스피커 소리를 리포트 0x36 (Opus)으로 전송.\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "다이렉트 모드: 오디오가 준비되는 즉시 햅틱 리포트 (%d 바이트, %.1f ms)를 보냅니다.\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "USB/IP 서버가 127.0.0.1:3240에서 대기 중 (장치 1-1).\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "usbip.exe를 찾을 수 없습니다. usbip-win2를 설치하거나 직접 연결하세요:\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "usbip-win2로 연결하는 중...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "usbip attach가 코드 %d(으)로 종료되었습니다. 'access denied'가 나오면 ds5haptics를 관리자 권한으로 실행하세요.\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4): 일반 진동, 햅틱·적응형 트리거 없음"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360: 일반 진동, 햅틱·적응형 트리거 없음"},
    {"PS5 (full DualSense)",
     "PS5 (DualSense 전체 기능)"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\n가상 컨트롤러를 %s 모드로 전환하는 중...\n"},
    {"Virtual controller mode: %s.\n",
     "가상 컨트롤러 모드: %s.\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "이 프로그램이 실행되는 동안 Windows는 선택한 호환 컨트롤러를 인식합니다.\nCtrl+C로 중지.\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "이 프로그램이 실행되는 동안 Windows는 스피커가 달린 유선 DualSense를 인식합니다.\n"
     "컨트롤러 마이크는 Bluetooth에서 동작하지 않습니다: Discord 등에서는 다른 마이크를 선택하세요.\n"
     "게임의 네이티브 햅틱 (스피커 채널 3, 4)을 Bluetooth로 컨트롤러에 보냅니다.\n"
     "Windows가 컨트롤러를 오디오 출력이나 마이크로 선택하면, ds5haptics가 원래 쓰던 장치로\n"
     "되돌립니다 (ds5haptics.ini의 restore_audio).\n"
     "Ctrl+C로 중지.\n"
     "게임에 컨트롤러가 두 개로 보이지 않도록 실제 Bluetooth 컨트롤러를 HidHide로 숨기세요.\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\nstats_hotkey = \"%s\" 을(를) 이해할 수 없습니다. 키보드 단축키 없음.\n"},
    {"\nStart with Windows %s%s.\n",
     "\nWindows 시작 시 실행 %s%s.\n"},
    {"on",
     "켜짐"},
    {" (could not be changed)",
     " (변경할 수 없음)"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\n프로필 %s%s%s: 모드 %s, 스피커 x%.1f, 햅틱 x%.1f%s\n"},
    {" for ",
     " / 게임: "},
    {", controller volume at maximum",
     ", 컨트롤러 볼륨 최대"},
    {"game sound only",
     "게임 소리만"},
    {"all Windows sound (this Windows can't capture a single program)",
     "Windows의 모든 소리 (이 Windows는 프로그램 하나만 캡처할 수 없음)"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\n게임 소리를 캡처할 수 없습니다: 시뮬레이션 햅틱·스피커 없음.\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\n시뮬레이션 햅틱%s 소스: %s (감도 %d).\n"},
    {", plus the sound with voices on the speaker,",
     ", 음성이 포함된 소리를 스피커로,"},
    {", plus high-pitched sounds on the speaker,",
     ", 고음역 소리를 스피커로,"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\n설정 메뉴: 변경 %zu건을 ds5haptics.ini의 %s에 저장했습니다.\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\n설정 메뉴: ds5haptics.ini에 저장할 수 없습니다. 이전 값으로 되돌렸습니다.\n"},
    {"\nController shaken: switching to %s mode",
     "\n컨트롤러를 흔듦: %s 모드로 전환"},
    {" and saving it in the [%s] profile.\n",
     "하고 [%s] 프로필에 저장합니다.\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "게임이 컨트롤러를 인식하지 못하면 게임을 다시 시작하세요.\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nWindows가 컨트롤러를 오디오 장치로 선택했습니다: %s(으)로 되돌립니다.\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini가 변경됨: 프로필을 다시 불러왔습니다.\n"},
    {"\n%s closed: back to the general profile.\n",
     "\n%s 종료됨: 일반 프로필로 돌아갑니다.\n"},
    {"\nGame in the foreground: %s\n",
     "\n포그라운드 게임: %s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "프로필이 없는 게임: 플레이하는 동안 DualSense를 쓰는지 지켜봅니다 (컨트롤러 사용 %u초, 로딩 화면 제외). 쓰지 않으면 %s 모드로 전환합니다.\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s은(는) DualSense를 사용합니다: PS5 모드를 유지합니다.\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s은(는) 컨트롤러를 사용하지 않습니다: 변경 없음.\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s이(가) 플레이 %u초 동안 DualSense를 사용하지 않았습니다: %s 모드로 전환"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     "하고 ds5haptics.ini에 [%s](으)로 저장합니다.\n"},
    {" (could not save it in ds5haptics.ini).\n",
     " (ds5haptics.ini에 저장할 수 없음).\n"},
    {"virtual controller connected",
     "가상 컨트롤러 연결됨"},
    {"connecting the virtual controller...",
     "가상 컨트롤러 연결 중..."},
    {"waiting for usbip-win2",
     "usbip-win2 대기 중"},
    {"simulated",
     "시뮬레이션"},
    {"silent",
     "무음"},
    {"game sends none",
     "게임이 보내지 않음"},
    {"no audio",
     "소리 없음"},
    {" | gaps %u%s",
     " | 끊김 %u%s"},
    {" | speaker: Opus ERROR",
     " | 스피커: Opus 오류"},
    {" | speaker",
     " | 스피커"},
    {" | buffer %2.0fms dropouts %u",
     " | 버퍼 %2.0fms 끊김 %u"},
    {"waiting",
     "대기 중"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | 모드 %s | BT %s %3.0fHz%s | 출력 %-5u%s | %s 타격 %u 스피커 %u      "},
    {"simulated haptics",
     "시뮬레이션 햅틱"},
    {"classic rumble",
     "일반 진동"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fHz%s | 출력 %-5u%s | 햅틱 [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\n가상 컨트롤러를 닫는 중...\n"},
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
     "ds5haptics — Bluetooth DualSense 햅틱\n"
     "\n"
     "사용법:\n"
     "  ds5haptics list                      연결된 DualSense 컨트롤러 목록\n"
     "  ds5haptics info                      전체 모드와 쓰기 확인 (라이트바 초록색)\n"
     "  ds5haptics test sine [Hz] [초]       사인파 (기본 150 Hz, 3초)\n"
     "  ds5haptics test sweep [초]           40-400 Hz 스윕\n"
     "  ds5haptics test pulses [초]          좌우 번갈아 두드림\n"
     "  ds5haptics play file.wav             WAV 파일을 햅틱으로 재생\n"
     "  ds5haptics raw file.raw              원시 s8 스테레오 3000 Hz (SAxense 형식)\n"
     "  ds5haptics sources                   Windows 오디오 출력 목록\n"
     "  ds5haptics live                      PC에서 재생되는 소리를 햅틱으로 변환\n"
     "  ds5haptics virtual                   가상 USB DualSense 생성 (usbip-win2 필요)\n"
     "  ds5haptics background               'virtual --speaker'와 같음, 창 없이 실행\n"
     "  ds5haptics stop                      백그라운드 인스턴스 중지\n"
     "  ds5haptics autostart on|off|status   Windows 시작 시 자동 실행\n"
     "  ds5haptics hidhide-setup             HidHide 자동 설정\n"
     "  ds5haptics config                    게임별 프로필 열기 (모드, 스피커, 햅틱, 배터리)\n"
     "  ds5haptics battery                   컨트롤러 배터리 표시\n"
     "\n"
     "일반 옵션:\n"
     "  --device N      'list'의 N번 컨트롤러 사용\n"
     "  --gain G        추가 게인 (1.0; AGC 없는 live: 2.0)\n"
     "  --ch L,R        사용할 채널, 1부터 (4채널 WAV: 3,4; live: 1,2)\n"
     "  --loop          Ctrl+C까지 파일 반복\n"
     "  --setreport     WriteFile 대신 HidD_SetOutputReport로 전송\n"
     "  --seq           실험적: 바이트 1의 상위 니블에 리포트 번호 기록\n"
     "  --no-lightbar   라이트바 색을 바꾸지 않음\n"
     "  --lang CODE     언어: en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (기본: Windows 언어)\n"
     "\n"
     "'live' 옵션:\n"
     "  --source N      캡처할 출력, 'sources'의 번호 (기본: 기본 출력)\n"
     "  --lowpass Hz    저음과 타격만 남기는 로우패스 (300; 0 = 끔)\n"
     "  --gate X        이 레벨 아래에서는 진동 없음 (AGC 사용 시 0.001, 미사용 시 0.01; 0 = 끔)\n"
     "  --latency ms    프리버퍼: 작을수록 빠르고, 클수록 끊김이 적음 (25)\n"
     "  --level X       고정 햅틱 세기, 0.05-1.0 (0.9 = 90%%)\n"
     "  --agc-release ms  볼륨이 내려갈 때 적응하는 속도 (1000)\n"
     "  --no-agc        고정 세기 없음: 햅틱이 오디오 볼륨을 따라감\n"
     "  --no-volcomp    Windows 볼륨을 보정하지 않음\n"
     "\n"
     "'virtual' 옵션:\n"
     "  --mode M        ps5, ps4, xbox: 게임에 보이는 컨트롤러 종류 (없으면 프로필이 결정)\n"
     "  --no-attach     'usbip attach'를 실행하지 않음 (직접 연결)\n"
     "  --wait          종료하지 않고 컨트롤러가 켜지기를 기다림\n"
     "  --no-tray       트레이 아이콘과 통계 패널 없음\n"
     "  --log file      출력을 파일에 기록 (상태 줄 없음)\n"
     "  --no-output     진단: 게임 출력을 컨트롤러로 전달하지 않음\n"
     "  --no-haptics    게임 오디오를 햅틱으로 바꾸지 않음\n"
     "  --strip-audio-flags  진단: 게임의 오디오 설정을 전달하지 않음\n"
     "  --gain G        네이티브 햅틱 게인 (1.0)\n"
     "  --speaker       실험적: 컨트롤러 스피커 소리도 전송\n"
     "  --normal        프리버퍼 모드 (기본은 지연이 더 적은 다이렉트 모드)\n"
     "  --report-bytes N  실험적, 다이렉트 모드: 32 = 5.3 ms마다 리포트 (기본 64)\n"
     "  --latency ms    일반 모드의 프리버퍼 (20)\n"},
    {"Missing value for %s\n",
     "%s 의 값이 없습니다\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode 는 ps5, ps4, xbox 중 하나여야 합니다\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes 는 16에서 64 사이여야 합니다\n"},
    {"--ch expects L,R\n",
     "--ch 는 L,R 형식이어야 합니다\n"},
    {"ds5haptics in the background\n",
     "ds5haptics 백그라운드 실행\n"},
    {"Unknown test: %s\n",
     "알 수 없는 테스트: %s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV: %u Hz, %u 채널, %.2f초 -> 채널 %d, %d 사용\n"},
    {"No samples to send.\n",
     "보낼 샘플이 없습니다.\n"},
    {"Haptics",
     "햅틱"},
    {"Speaker",
     "스피커"},
    {"Mode",
     "모드"},
    {"Light bar",
     "라이트바"},
    {"Screen light",
     "화면 색 따라가기"},
    {"Sensitivity",
     "감도"},
    {"Notice sounds",
     "알림음"},
    {"Notice volume",
     "알림음 크기"},
    {" (on close)",
     " (닫을 때 적용)"},
    {"light|off",
     "끔"},
    {"yes",
     "예"},
    {"Saves to [general] (all games)",
     "[general]에 저장 (모든 게임)"},
    {"Saves to [",
     "저장 위치: ["},
    {"]   * = all games",
     "]   * = 모든 게임"},
    {"not set",
     "설정 안 됨"},
    {"no effect",
     "효과 없음"},
    {"effect on",
     "효과 있음"},
    {"PS4 mode",
     "PS4 모드"},
    {"Xbox mode",
     "Xbox 모드"},
    {"PS5 mode",
     "PS5 모드"},
    {" - battery ",
     " - 배터리 "},
    {" (full)",
     " (완충)"},
    {" (LOW)",
     " (부족)"},
    {" - controller disconnected",
     " - 컨트롤러 연결 끊김"},
    {"Show stats",
     "통계 보기"},
    {"Start with Windows",
     "Windows 시작 시 실행"},
    {"Exit",
     "종료"},
    {"SETTINGS",
     "설정"},
    {"PS4 MODE",
     "PS4 모드"},
    {"XBOX MODE",
     "XBOX 모드"},
    {"PS5 MODE",
     "PS5 모드"},
    {"unknown",
     "알 수 없음"},
    {"  fully charged",
     "  완전 충전"},
    {"  charging",
     "  충전 중"},
    {"  LOW BATTERY",
     "  배터리 부족"},
    {"Battery",
     "배터리"},
    {"none",
     "없음"},
    {"Game",
     "게임"},
    {"Controller",
     "컨트롤러"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth 연결 끊김"},
    {"not available (classic rumble only)",
     "사용할 수 없음 (일반 진동만)"},
    {"Triggers",
     "트리거"},
    {"DSX mod: ",
     "DSX 모드: "},
    {"not available in this mode",
     "이 모드에서는 사용할 수 없음"},
    {"plural|not available in this mode",
     "이 모드에서는 사용할 수 없음"},
    {"Latency",
     "지연"},
    {"not used by the game",
     "게임이 사용하지 않음"},
    {", volume ",
     ", 볼륨 "},
    {" (forced)",
     " (고정)"},
    {"~%.0f ms added",
     "약 %.0f ms 추가"},
    {", send %.1f ms",
     ", 전송 %.1f ms"},
    {", gaps ",
     ", 끊김 "},
    {"no haptics right now",
     "지금은 햅틱 없음"},
    {"Saver",
     "절전"},
    {"% of sends skipped (silence)",
     "% 전송 생략 (무음)"},
    {"off (battery_saver = no)",
     "꺼짐 (battery_saver = no)"},
    {"Mic button",
     "마이크 버튼"},
    {" to hide",
     ": 숨기기"},
    {" · hold it: settings",
     " · 길게 누르기: 설정"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     ": 단축키를 등록할 수 없습니다 (다른 프로그램이 사용 중). 마이크 버튼이나 아이콘 클릭으로 통계를 여세요."},
    {"Could not create the tray icon.",
     "트레이 아이콘을 만들 수 없습니다."},
    {"USB/IP: unknown command ",
     "USB/IP: 알 수 없는 명령 "},
    {"USB/IP: device imported by the client",
     "USB/IP: 클라이언트가 장치를 가져감"},
    {"USB/IP: client disconnected",
     "USB/IP: 클라이언트 연결 끊김"},
    {"USB/IP: unknown URB command ",
     "USB/IP: 알 수 없는 URB 명령 "},
    {"Microphone",
     "마이크"},
    {": the game started streaming audio",
     ": 게임이 오디오 스트리밍을 시작함"},
    {": streaming stopped",
     ": 스트리밍 중지됨"},
    {"Feature report 0x",
     "기능 리포트 0x"},
    {" not available on the controller",
     " 은(는) 컨트롤러에서 사용할 수 없음"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI: 장치 열거자를 만들 수 없음"},
    {"WASAPI: output device not available",
     "WASAPI: 출력 장치를 사용할 수 없음"},
    {"WASAPI: Activate failed",
     "WASAPI: Activate 실패"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI: GetMixFormat 실패"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI: Initialize (루프백) 실패"},
    {"WASAPI: GetService failed",
     "WASAPI: GetService 실패"},
    {"WASAPI: unsupported format",
     "WASAPI: 지원하지 않는 형식"},
    {" (using channels ",
     " (사용 채널 "},
    {" and ",
     ", "},
    {"WASAPI: Start failed",
     "WASAPI: Start 실패"},
    {"Capturing: ",
     "캡처 중: "},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI: 장치가 사라짐 (기본 출력이 바뀌었나요?). 다시 시도하는 중..."},
    {"no",
     "아니요"},
    {"Language",
     "언어"},
    {"auto",
     "자동"},
};

}  // namespace ds5
