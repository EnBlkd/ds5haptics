// SPDX-License-Identifier: MPL-2.0
// lang/zh_hant.h - 繁體中文 (Traditional Chinese)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangZhHantEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "找不到 DualSense。\n"
     " - 控制器開機了嗎？請按 PS 鍵。\n"
     " - 是否已在 Windows 設定中透過 Bluetooth 配對？\n"
     " - 如果使用 HidHide：ds5haptics.exe 目前這個路徑是否已在 'Applications' 中允許？\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d 不存在（共有 %zu 個）。\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "已連接 DualSense，但不是透過 Bluetooth（是不是接了 USB？）。請拔掉傳輸線。\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "警告：有 %d 個 DualSense 控制器透過 Bluetooth 連線；ds5haptics 目前只使用其中一個。\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "使用 [%d] %s  VID %04X PID %04X  %s  （輸入 %u / 輸出 %u / 特性 %u 位元組）\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "警告：本程式用於 Bluetooth；透過 USB 連接時，觸覺回饋走音訊通道。\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "警告：描述元宣告的輸出報告為 %u 位元組（< %zu）。報告 0x32 可能被拒絕。\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "無法開啟控制器（%s）。\n請關閉 DSX、DS4Windows 或其他正在使用控制器的程式。\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "警告：無法讀取特性報告 0x05（%s）。\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "警告：燈條報告 0x31 傳送失敗（%s）。\n"},
    {"  Win MUTED",
     "  Win 已靜音"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " 音量 [%s]%s%s%s  緩衝 %4.1f ms  斷音 %u"},
    {" CLIPS",
     " 破音"},
    {"\nError writing report 0x32: %s\n",
     "\n寫入報告 0x32 時發生錯誤：%s\n"},
    {"No report could be sent. Try --setreport.\n",
     "沒有任何報告傳送成功。請試試 --setreport。\n"},
    {"  failed ",
     "  失敗 "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r 已傳送 %zu  失敗 %zu  寫入 %.2f/%.2f ms   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\n完成：已傳送 %zu，失敗 %zu，延遲 %zu。\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "正在播放 %.2f 秒的觸覺回饋（每 %.3f ms 一個報告）%s。按 Ctrl+C 停止。\n"},
    {" in a loop",
     "，循環播放"},
    {"No DualSense found.\n",
     "找不到 DualSense。\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "沒有收到輸入報告（%s）。請推動搖桿後再試一次。\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "輸入報告：完整 %d 個 (0x31)，基本 %d 個 (0x01)，其他 %d 個。最後一個：0x%02X -> %s\n"},
    {"full mode, OK",
     "完整模式，正常"},
    {"still in basic mode",
     "仍在基本模式"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "如果燈條變成綠色，表示透過 Bluetooth 寫入正常。\n"},
    {"No audio output devices found.\n",
     "找不到音訊輸出裝置。\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "輸出裝置（在這些裝置上播放的聲音都可以轉成觸覺回饋）：\n"},
    {"   <- default",
     "   <- 預設"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d 不存在。請用 'ds5haptics sources' 查看清單。\n"},
    {"Could not capture audio from the selected output.\n",
     "無法從所選的輸出擷取音訊。\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "固定強度 %.0f%% (AGC) | Windows 音量 %s | 額外增益 %.2f\n"},
    {"not compensated",
     "未補償"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "增益 %.2f（AGC 關閉）| Windows 音量 %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "低通 %s | 門檻 %.3f | 預先緩衝 %.0f ms\n"},
    {"off",
     "關閉"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "請播放音樂、影片或遊戲。按 Ctrl+C 停止。\n"},
    {"Could not start in the background (%s).\n",
     "無法在背景啟動（%s）。\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "ds5haptics 正在背景執行（沒有視窗）。\n"
     "記錄檔：%s\n"
     "停止方式：ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "ds5haptics 已在執行中。\n請在時鐘旁邊找控制器圖示。"},
    {"ds5haptics is not running.\n",
     "ds5haptics 未在執行。\n"},
    {"ds5haptics was asked to stop.\n",
     "已要求 ds5haptics 停止。\n"},
    {"Could not open the registry.\n",
     "無法開啟登錄檔。\n"},
    {"Could not enable start with Windows.\n",
     "無法啟用隨 Windows 啟動。\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "完成：登入 Windows 時 ds5haptics 會自動啟動（沒有視窗）。\n如果把程式移到其他資料夾，請重新執行此命令。\n"},
    {"Could not disable start with Windows.\n",
     "無法停用隨 Windows 啟動。\n"},
    {"Start with Windows disabled.\n",
     "已停用隨 Windows 啟動。\n"},
    {"Start with Windows: ON\n  %s\n",
     "隨 Windows 啟動：開啟\n  %s\n"},
    {"Start with Windows: off\n",
     "隨 Windows 啟動：關閉\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "未安裝 HidHide（找不到 HidHideCLI.exe）。\n"},
    {"Hiding from games: %s\n",
     "對遊戲隱藏：%s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "未透過 Bluetooth 找到 DualSense：請開啟控制器（PS 鍵）後重新執行 'ds5haptics hidhide-setup'。\n不過本程式已在 HidHide 中設為允許。\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "HidHideCLI 以代碼 %d 結束。如果 HidHide 設定視窗開著，請將它關閉\n後再試一次，或是手動設定（見 README）。\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "完成：已在 HidHide 中允許本程式（%s）%s。\n"},
    {", Bluetooth controller hidden and hiding enabled",
     "，已隱藏 Bluetooth 控制器並啟用隱藏功能"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "請將控制器關機再開機一次，讓變更生效。\n"},
    {"Controller battery: %d%%%s\n",
     "控制器電量：%d%%%s\n"},
    {" (fully charged)",
     "（已充飽）"},
    {" (charging)",
     "（充電中）"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "無法讀取電量（控制器沒有傳送完整報告）。\n"},
    {"Per-game profiles: %s\n",
     "各遊戲設定檔：%s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "已用記事本開啟。儲存後變更會自動套用。\n"},
    {"Open it with Notepad yourself.\n",
     "請自行用記事本開啟。\n"},
    {"no instance path",
     "沒有執行個體路徑"},
    {"HidHide not installed",
     "未安裝 HidHide"},
    {"could not query HidHide",
     "無法查詢 HidHide"},
    {"already hidden",
     "已隱藏"},
    {"was NOT hidden: hidden now (",
     "先前未隱藏：現已隱藏 ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "未隱藏且無法隱藏（HidHide 視窗是不是開著？）"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "ds5haptics 已在執行中（可能在背景）。停止方式：ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "無法啟動 Winsock。\n"},
    {"DualSense over Bluetooth with haptics",
     "Bluetooth DualSense 觸覺回饋"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "已在開始功能表中建立 \"ds5haptics\" 捷徑（方便再次開啟）。\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "正在等待你開啟 DualSense（PS 鍵）...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "警告：無法從控制器讀取特性報告 0x%02X。\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] 遊戲要求了特性報告 0x%02X：%s\n"},
    {"answered from cache",
     "由快取回應"},
    {"read from the controller",
     "從控制器讀取"},
    {"NOT available",
     "無法使用"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] 遊戲將控制器揚聲器音量設為 %d (0x%02X)%s\n"},
    {" -> forced to maximum by the profile",
     " -> 已依設定檔強制設為最大"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] 遊戲輸出 #%u（%zu 位元組）%s：\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — 未轉送 (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] 將輸出轉送到控制器時發生錯誤：%s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] 遊戲嘗試寫入特性報告 0x%02X（%zu 位元組），已忽略：\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "警告：此版本不支援揚聲器（缺少 libopus）。請安裝 CMake 後用 build.bat 建置。\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] 收到無法辨識的 UDP 訊息：%.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] 已有 DSX 模組連線 (UDP 6969)：%u 個扳機，%u 個燈光。\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] 無法開啟 UDP 連接埠 6969（DSX 是不是正在執行？）。DSX 模組將無法搭配 ds5haptics 使用。\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "無法開啟 127.0.0.1 上的連接埠 3240（是不是有其他 USB/IP 程式在使用？）。\n"},
    {"D-pad: move and change",
     "方向鍵：移動與變更"},
    {"Circle or mic button: save and close",
     "○ 或麥克風鍵：儲存並關閉"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Bluetooth 控制器在 %.1f 秒後重新連線（%s）。\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide：%s。已重新傳送遊戲設定：%zu 個報告。\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] 與 Bluetooth 控制器的連線已中斷（%s）。正在等待重新連線...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] 重新連線後：完整報告 %d 個 (0x31)，基本 %d 個 (0x01)%s\n"},
    {" — STUCK IN BASIC MODE",
     " — 卡在基本模式"},
    {"\nController battery: %d%%%s\n",
     "\n控制器電量：%d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\n電量不足 (%d%%)：麥克風鍵指示燈會持續閃爍。\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\n電量：麥克風鍵指示燈已恢復正常 (%d%%)。\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\n警告：無法啟動 Opus 編碼器；僅提供觸覺回饋。\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\n螢幕燈光：開啟（%dx%d 影像）。\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "已啟用揚聲器（實驗性）：觸覺回饋 + 揚聲器聲音透過報告 0x36 (Opus) 傳送。\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "直通模式：音訊一到就立即傳送觸覺回饋報告（%d 位元組，%.1f ms）。\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "USB/IP 伺服器正在接聽 127.0.0.1:3240（裝置 1-1）。\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "找不到 usbip.exe。請安裝 usbip-win2，或用以下命令手動連接：\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "正在透過 usbip-win2 連線...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "usbip attach 以代碼 %d 結束。如果顯示 'access denied'，請以系統管理員身分執行 ds5haptics。\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4)：傳統震動，沒有觸覺回饋和自適應扳機"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360：傳統震動，沒有觸覺回饋和自適應扳機"},
    {"PS5 (full DualSense)",
     "PS5（完整 DualSense）"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\n正在將虛擬控制器切換到 %s 模式...\n"},
    {"Virtual controller mode: %s.\n",
     "虛擬控制器模式：%s。\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "本程式執行期間，Windows 會偵測到所選的相容控制器。\n按 Ctrl+C 停止。\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "本程式執行期間，Windows 會偵測到一個附揚聲器的有線 DualSense。\n"
     "控制器麥克風在 Bluetooth 下無法使用：請在 Discord 等應用程式中選擇你自己的麥克風。\n"
     "遊戲的原生觸覺回饋（揚聲器聲道 3 和 4）會透過 Bluetooth 傳送到控制器。\n"
     "如果 Windows 把控制器選為音訊輸出或麥克風，ds5haptics 會切回你原本使用的\n"
     "裝置（ds5haptics.ini 中的 restore_audio）。\n"
     "按 Ctrl+C 停止。\n"
     "請用 HidHide 隱藏實體的 Bluetooth 控制器，以免遊戲偵測到兩個控制器。\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\n無法辨識 stats_hotkey = \"%s\"；不啟用鍵盤快速鍵。\n"},
    {"\nStart with Windows %s%s.\n",
     "\n隨 Windows 啟動：%s%s。\n"},
    {"on",
     "開啟"},
    {" (could not be changed)",
     "（無法變更）"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\n設定檔 %s%s%s：模式 %s，揚聲器 x%.1f，觸覺回饋 x%.1f%s\n"},
    {" for ",
     " / 遊戲 "},
    {", controller volume at maximum",
     "，控制器音量最大"},
    {"game sound only",
     "僅遊戲聲音"},
    {"all Windows sound (this Windows can't capture a single program)",
     "Windows 的所有聲音（此版本 Windows 無法單獨擷取某個程式）"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\n無法擷取遊戲聲音：沒有模擬觸覺回饋和揚聲器。\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\n模擬觸覺回饋%s來源：%s（靈敏度 %d）。\n"},
    {", plus the sound with voices on the speaker,",
     "，外加揚聲器播放含人聲的聲音，"},
    {", plus high-pitched sounds on the speaker,",
     "，外加揚聲器播放高音部分，"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\n設定選單：已將 %zu 項變更儲存到 ds5haptics.ini 的 %s。\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\n設定選單：無法儲存到 ds5haptics.ini；已還原先前的值。\n"},
    {"\nController shaken: switching to %s mode",
     "\n已搖晃控制器：切換到 %s 模式"},
    {" and saving it in the [%s] profile.\n",
     "，並儲存到 [%s] 設定檔。\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "如果遊戲沒有偵測到控制器，請重新啟動遊戲。\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nWindows 把控制器選成了音訊裝置：正在切回 %s。\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini 已變更：已重新載入設定檔。\n"},
    {"\n%s closed: back to the general profile.\n",
     "\n%s 已關閉：回到一般設定檔。\n"},
    {"\nGame in the foreground: %s\n",
     "\n前景遊戲：%s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "遊戲沒有設定檔：將在你遊玩時觀察它是否使用 DualSense（控制器使用 %u 秒；載入畫面不計）。如果沒有使用，將切換到 %s 模式。\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s 使用 DualSense：維持 PS5 模式。\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s 不使用控制器：未做變更。\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s 在 %u 秒的遊玩中沒有使用 DualSense：切換到 %s 模式"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     "，並以 [%s] 儲存到 ds5haptics.ini。\n"},
    {" (could not save it in ds5haptics.ini).\n",
     "（無法儲存到 ds5haptics.ini）。\n"},
    {"virtual controller connected",
     "虛擬控制器已連線"},
    {"connecting the virtual controller...",
     "正在連接虛擬控制器..."},
    {"waiting for usbip-win2",
     "等待 usbip-win2"},
    {"simulated",
     "模擬"},
    {"silent",
     "靜音"},
    {"game sends none",
     "遊戲未傳送"},
    {"no audio",
     "無音訊"},
    {" | gaps %u%s",
     " | 卡頓 %u%s"},
    {" | speaker: Opus ERROR",
     " | 揚聲器：Opus 錯誤"},
    {" | speaker",
     " | 揚聲器"},
    {" | buffer %2.0fms dropouts %u",
     " | 緩衝 %2.0fms 斷音 %u"},
    {"waiting",
     "等待中"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | 模式 %s | BT %s %3.0fHz%s | 輸出 %-5u%s | %s 打擊 %u 揚聲器 %u      "},
    {"simulated haptics",
     "模擬觸覺回饋"},
    {"classic rumble",
     "傳統震動"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fHz%s | 輸出 %-5u%s | 觸覺回饋 [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\n正在關閉虛擬控制器...\n"},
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
     "ds5haptics — 透過 Bluetooth 使用 DualSense 並支援觸覺回饋\n"
     "\n"
     "用法：\n"
     "  ds5haptics list                      列出已連線的 DualSense 控制器\n"
     "  ds5haptics info                      檢查完整模式和寫入（燈條變綠）\n"
     "  ds5haptics test sine [Hz] [秒]       正弦波（預設 150 Hz，3 秒）\n"
     "  ds5haptics test sweep [秒]           40-400 Hz 掃頻\n"
     "  ds5haptics test pulses [秒]          左右交替敲擊\n"
     "  ds5haptics play file.wav             將 WAV 檔案當作觸覺回饋播放\n"
     "  ds5haptics raw file.raw              原始 s8 立體聲 3000 Hz（SAxense 格式）\n"
     "  ds5haptics sources                   列出 Windows 音訊輸出\n"
     "  ds5haptics live                      將電腦上播放的聲音轉成觸覺回饋\n"
     "  ds5haptics virtual                   建立虛擬 USB DualSense（需要 usbip-win2）\n"
     "  ds5haptics background               與 'virtual --speaker' 相同，但沒有視窗\n"
     "  ds5haptics stop                      停止背景執行個體\n"
     "  ds5haptics autostart on|off|status   隨 Windows 自動啟動\n"
     "  ds5haptics hidhide-setup             自動設定 HidHide\n"
     "  ds5haptics config                    開啟各遊戲設定檔（模式、揚聲器、觸覺回饋、電池）\n"
     "  ds5haptics battery                   顯示控制器電量\n"
     "\n"
     "一般選項：\n"
     "  --device N      使用 'list' 中的第 N 個控制器\n"
     "  --gain G        額外增益（1.0；不使用 AGC 的 live：2.0）\n"
     "  --ch L,R        要使用的聲道，從 1 開始（4 聲道 WAV：3,4；live：1,2）\n"
     "  --loop          循環播放檔案，直到按下 Ctrl+C\n"
     "  --setreport     用 HidD_SetOutputReport 取代 WriteFile 傳送\n"
     "  --seq           實驗性：在位元組 1 的高半位元組中為報告編號\n"
     "  --no-lightbar   不變更燈條顏色\n"
     "  --lang CODE     語言：en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru（預設：Windows 的語言）\n"
     "\n"
     "'live' 選項：\n"
     "  --source N      要擷取的輸出，取自 'sources'（預設：預設輸出）\n"
     "  --lowpass Hz    低通濾波，只保留低音和打擊感（300；0 = 關閉）\n"
     "  --gate X        低於此音量不震動（使用 AGC 為 0.001，不使用為 0.01；0 = 關閉）\n"
     "  --latency ms    預先緩衝：越小越快，越大斷音越少（25）\n"
     "  --level X       固定觸覺回饋強度，0.05-1.0（0.9 = 90%%）\n"
     "  --agc-release ms  音量下降時的適應速度（1000）\n"
     "  --no-agc        不固定強度：觸覺回饋跟隨音訊音量\n"
     "  --no-volcomp    不補償 Windows 音量\n"
     "\n"
     "'virtual' 選項：\n"
     "  --mode M        ps5、ps4 或 xbox：遊戲看到的控制器類型（未指定則由設定檔決定）\n"
     "  --no-attach     不執行 'usbip attach'（手動連接）\n"
     "  --wait          等待控制器開機，而不是直接結束\n"
     "  --no-tray       不顯示系統匣圖示和統計面板\n"
     "  --log file      將輸出寫入檔案（沒有狀態列）\n"
     "  --no-output     診斷：不把遊戲輸出轉送給控制器\n"
     "  --no-haptics    不把遊戲音訊轉成觸覺回饋\n"
     "  --strip-audio-flags  診斷：不轉送遊戲的音訊設定\n"
     "  --gain G        原生觸覺回饋增益（1.0）\n"
     "  --speaker       實驗性：同時傳輸控制器揚聲器的聲音\n"
     "  --normal        預先緩衝模式（預設是延遲更低的直通模式）\n"
     "  --report-bytes N  實驗性，直通模式：32 = 每 5.3 ms 一個報告（預設 64）\n"
     "  --latency ms    一般模式的預先緩衝（20）\n"},
    {"Missing value for %s\n",
     "缺少 %s 的值\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode 必須是 ps5、ps4 或 xbox\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes 必須介於 16 到 64 之間\n"},
    {"--ch expects L,R\n",
     "--ch 的格式應為 L,R\n"},
    {"ds5haptics in the background\n",
     "ds5haptics 背景執行\n"},
    {"Unknown test: %s\n",
     "未知的測試：%s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV：%u Hz，%u 聲道，%.2f 秒 -> 使用聲道 %d 和 %d\n"},
    {"No samples to send.\n",
     "沒有可傳送的取樣。\n"},
    {"Haptics",
     "觸覺回饋"},
    {"Speaker",
     "揚聲器"},
    {"Mode",
     "模式"},
    {"Light bar",
     "燈條"},
    {"Screen light",
     "螢幕燈光"},
    {"Sensitivity",
     "靈敏度"},
    {"Notice sounds",
     "提示音"},
    {"Notice volume",
     "提示音量"},
    {" (on close)",
     "（關閉後生效）"},
    {"light|off",
     "關閉"},
    {"yes",
     "是"},
    {"Saves to [general] (all games)",
     "儲存到 [general]（所有遊戲）"},
    {"Saves to [",
     "儲存到 ["},
    {"]   * = all games",
     "]   * = 所有遊戲"},
    {"not set",
     "未設定"},
    {"no effect",
     "無效果"},
    {"effect on",
     "效果開啟"},
    {"PS4 mode",
     "PS4 模式"},
    {"Xbox mode",
     "Xbox 模式"},
    {"PS5 mode",
     "PS5 模式"},
    {" - battery ",
     " - 電量 "},
    {" (full)",
     "（已滿）"},
    {" (LOW)",
     "（不足）"},
    {" - controller disconnected",
     " - 控制器已中斷連線"},
    {"Show stats",
     "顯示統計"},
    {"Start with Windows",
     "隨 Windows 啟動"},
    {"Exit",
     "結束"},
    {"SETTINGS",
     "設定"},
    {"PS4 MODE",
     "PS4 模式"},
    {"XBOX MODE",
     "XBOX 模式"},
    {"PS5 MODE",
     "PS5 模式"},
    {"unknown",
     "未知"},
    {"  fully charged",
     "  已充飽"},
    {"  charging",
     "  充電中"},
    {"  LOW BATTERY",
     "  電量不足"},
    {"Battery",
     "電量"},
    {"none",
     "無"},
    {"Game",
     "遊戲"},
    {"Controller",
     "控制器"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth 已中斷連線"},
    {"not available (classic rumble only)",
     "無法使用（僅傳統震動）"},
    {"Triggers",
     "扳機"},
    {"DSX mod: ",
     "DSX 模組："},
    {"not available in this mode",
     "此模式下無法使用"},
    {"plural|not available in this mode",
     "此模式下無法使用"},
    {"Latency",
     "延遲"},
    {"not used by the game",
     "遊戲未使用"},
    {", volume ",
     "，音量 "},
    {" (forced)",
     "（強制）"},
    {"~%.0f ms added",
     "約增加 %.0f ms"},
    {", send %.1f ms",
     "，傳送 %.1f ms"},
    {", gaps ",
     "，卡頓 "},
    {"no haptics right now",
     "目前沒有觸覺回饋"},
    {"Saver",
     "省電"},
    {"% of sends skipped (silence)",
     "% 的傳送已略過（靜音）"},
    {"off (battery_saver = no)",
     "關閉 (battery_saver = no)"},
    {"Mic button",
     "麥克風鍵"},
    {" to hide",
     "：隱藏"},
    {" · hold it: settings",
     " · 長按：設定"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     "：無法註冊快速鍵（已被其他程式占用）。請用麥克風鍵或點選圖示開啟統計。"},
    {"Could not create the tray icon.",
     "無法建立系統匣圖示。"},
    {"USB/IP: unknown command ",
     "USB/IP：未知的命令 "},
    {"USB/IP: device imported by the client",
     "USB/IP：用戶端已匯入裝置"},
    {"USB/IP: client disconnected",
     "USB/IP：用戶端已中斷連線"},
    {"USB/IP: unknown URB command ",
     "USB/IP：未知的 URB 命令 "},
    {"Microphone",
     "麥克風"},
    {": the game started streaming audio",
     "：遊戲開始串流音訊"},
    {": streaming stopped",
     "：串流已停止"},
    {"Feature report 0x",
     "特性報告 0x"},
    {" not available on the controller",
     " 在控制器上無法使用"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI：無法建立裝置列舉程式"},
    {"WASAPI: output device not available",
     "WASAPI：輸出裝置無法使用"},
    {"WASAPI: Activate failed",
     "WASAPI：Activate 失敗"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI：GetMixFormat 失敗"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI：Initialize（回送）失敗"},
    {"WASAPI: GetService failed",
     "WASAPI：GetService 失敗"},
    {"WASAPI: unsupported format",
     "WASAPI：不支援的格式"},
    {" (using channels ",
     " (使用聲道 "},
    {" and ",
     " 和 "},
    {"WASAPI: Start failed",
     "WASAPI：Start 失敗"},
    {"Capturing: ",
     "正在擷取："},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI：裝置已遺失（預設輸出是不是變了？）。正在重試..."},
    {"no",
     "否"},
    {"Language",
     "語言"},
    {"auto",
     "自動"},
};

}  // namespace ds5
