// SPDX-License-Identifier: MPL-2.0
// lang/zh_hans.h - 简体中文 (Simplified Chinese)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangZhHansEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "未找到 DualSense。\n"
     " - 手柄开机了吗？请按 PS 键。\n"
     " - 是否已在 Windows 设置中通过 Bluetooth 配对？\n"
     " - 如果使用 HidHide：ds5haptics.exe 的当前这个路径是否已在 'Applications' 中允许？\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d 不存在（共有 %zu 个）。\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "已连接 DualSense，但不是通过 Bluetooth（是不是接了 USB？）。请拔掉数据线。\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "警告：有 %d 个 DualSense 手柄通过 Bluetooth 连接；ds5haptics 目前只使用其中一个。\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "使用 [%d] %s  VID %04X PID %04X  %s  （输入 %u / 输出 %u / 特性 %u 字节）\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "警告：本程序用于 Bluetooth；通过 USB 连接时，触觉反馈走音频通道。\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "警告：描述符声明的输出报告为 %u 字节（< %zu）。报告 0x32 可能被拒绝。\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "无法打开手柄（%s）。\n请关闭 DSX、DS4Windows 或其他正在使用手柄的程序。\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "警告：无法读取特性报告 0x05（%s）。\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "警告：灯条报告 0x31 发送失败（%s）。\n"},
    {"  Win MUTED",
     "  Win 已静音"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " 电平 [%s]%s%s%s  缓冲 %4.1f ms  断音 %u"},
    {" CLIPS",
     " 削波"},
    {"\nError writing report 0x32: %s\n",
     "\n写入报告 0x32 出错：%s\n"},
    {"No report could be sent. Try --setreport.\n",
     "没有任何报告发送成功。请尝试 --setreport。\n"},
    {"  failed ",
     "  失败 "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r 已发送 %zu  失败 %zu  写入 %.2f/%.2f ms   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\n完成：已发送 %zu，失败 %zu，延迟 %zu。\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "正在播放 %.2f 秒的触觉反馈（每 %.3f ms 一个报告）%s。按 Ctrl+C 停止。\n"},
    {" in a loop",
     "，循环播放"},
    {"No DualSense found.\n",
     "未找到 DualSense。\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "没有收到输入报告（%s）。请推动摇杆后重试。\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "输入报告：完整 %d 个 (0x31)，基本 %d 个 (0x01)，其他 %d 个。最后一个：0x%02X -> %s\n"},
    {"full mode, OK",
     "完整模式，正常"},
    {"still in basic mode",
     "仍处于基本模式"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "如果灯条变成了绿色，说明通过 Bluetooth 写入正常。\n"},
    {"No audio output devices found.\n",
     "未找到音频输出设备。\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "输出设备（在这些设备上播放的声音都可以转为触觉反馈）：\n"},
    {"   <- default",
     "   <- 默认"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d 不存在。请用 'ds5haptics sources' 查看列表。\n"},
    {"Could not capture audio from the selected output.\n",
     "无法从所选输出捕获音频。\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "固定强度 %.0f%% (AGC) | Windows 音量 %s | 额外增益 %.2f\n"},
    {"not compensated",
     "未补偿"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "增益 %.2f（AGC 关闭）| Windows 音量 %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "低通 %s | 门限 %.3f | 预缓冲 %.0f ms\n"},
    {"off",
     "关闭"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "请播放音乐、视频或游戏。按 Ctrl+C 停止。\n"},
    {"Could not start in the background (%s).\n",
     "无法在后台启动（%s）。\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "ds5haptics 正在后台运行（无窗口）。\n"
     "日志：%s\n"
     "停止方法：ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "ds5haptics 已在运行。\n请在时钟旁边找手柄图标。"},
    {"ds5haptics is not running.\n",
     "ds5haptics 未在运行。\n"},
    {"ds5haptics was asked to stop.\n",
     "已请求 ds5haptics 停止。\n"},
    {"Could not open the registry.\n",
     "无法打开注册表。\n"},
    {"Could not enable start with Windows.\n",
     "无法启用随 Windows 启动。\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "完成：登录 Windows 时 ds5haptics 会自动启动（无窗口）。\n如果把程序移到了其他文件夹，请重新运行此命令。\n"},
    {"Could not disable start with Windows.\n",
     "无法禁用随 Windows 启动。\n"},
    {"Start with Windows disabled.\n",
     "已禁用随 Windows 启动。\n"},
    {"Start with Windows: ON\n  %s\n",
     "随 Windows 启动：开启\n  %s\n"},
    {"Start with Windows: off\n",
     "随 Windows 启动：关闭\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "未安装 HidHide（找不到 HidHideCLI.exe）。\n"},
    {"Hiding from games: %s\n",
     "对游戏隐藏：%s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "未通过 Bluetooth 找到 DualSense：请开启手柄（PS 键）后重新运行 'ds5haptics hidhide-setup'。\n不过本程序已在 HidHide 中设为允许。\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "HidHideCLI 以代码 %d 退出。如果 HidHide 配置窗口开着，请将其关闭\n后重试，或者手动设置（见 README）。\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "完成：已在 HidHide 中允许本程序（%s）%s。\n"},
    {", Bluetooth controller hidden and hiding enabled",
     "，已隐藏 Bluetooth 手柄并启用隐藏功能"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "请将手柄关机再开机一次，使更改生效。\n"},
    {"Controller battery: %d%%%s\n",
     "手柄电量：%d%%%s\n"},
    {" (fully charged)",
     "（已充满）"},
    {" (charging)",
     "（充电中）"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "无法读取电量（手柄没有发送完整报告）。\n"},
    {"Per-game profiles: %s\n",
     "各游戏配置文件：%s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "已用记事本打开。保存后更改会自动生效。\n"},
    {"Open it with Notepad yourself.\n",
     "请自行用记事本打开。\n"},
    {"no instance path",
     "没有实例路径"},
    {"HidHide not installed",
     "未安装 HidHide"},
    {"could not query HidHide",
     "无法查询 HidHide"},
    {"already hidden",
     "已隐藏"},
    {"was NOT hidden: hidden now (",
     "之前未隐藏：现已隐藏 ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "未隐藏且无法隐藏（HidHide 窗口是不是开着？）"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "ds5haptics 已在运行（可能在后台）。停止方法：ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "无法启动 Winsock。\n"},
    {"DualSense over Bluetooth with haptics",
     "Bluetooth DualSense 触觉反馈"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "已在开始菜单中创建 \"ds5haptics\" 快捷方式（方便再次打开）。\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "正在等待你开启 DualSense（PS 键）...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "警告：无法从手柄读取特性报告 0x%02X。\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] 游戏请求了特性报告 0x%02X：%s\n"},
    {"answered from cache",
     "由缓存应答"},
    {"read from the controller",
     "从手柄读取"},
    {"NOT available",
     "不可用"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] 游戏将手柄扬声器音量设为 %d (0x%02X)%s\n"},
    {" -> forced to maximum by the profile",
     " -> 已按配置文件强制设为最大"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] 游戏输出 #%u（%zu 字节）%s：\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — 未转发 (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] 向手柄转发输出时出错：%s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] 游戏试图写入特性报告 0x%02X（%zu 字节），已忽略：\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "警告：此版本不支持扬声器（缺少 libopus）。请安装 CMake 后用 build.bat 构建。\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] 收到无法识别的 UDP 消息：%.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] 已有 DSX 模组连接 (UDP 6969)：%u 个扳机，%u 个灯光。\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] 无法打开 UDP 端口 6969（DSX 是不是在运行？）。DSX 模组将无法配合 ds5haptics 使用。\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "无法打开 127.0.0.1 上的端口 3240（是不是有其他 USB/IP 程序在使用？）。\n"},
    {"D-pad: move and change",
     "方向键：移动和更改"},
    {"Circle or mic button: save and close",
     "○ 或麦克风键：保存并关闭"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Bluetooth 手柄在 %.1f 秒后重新连接（%s）。\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide：%s。已重新发送游戏设置：%zu 个报告。\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] 与 Bluetooth 手柄的连接已断开（%s）。正在等待重新连接...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] 重新连接后：完整报告 %d 个 (0x31)，基本 %d 个 (0x01)%s\n"},
    {" — STUCK IN BASIC MODE",
     " — 卡在基本模式"},
    {"\nController battery: %d%%%s\n",
     "\n手柄电量：%d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\n电量不足 (%d%%)：麦克风键指示灯会持续闪烁。\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\n电量：麦克风键指示灯已恢复正常 (%d%%)。\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\n警告：无法启动 Opus 编码器；仅提供触觉反馈。\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\n屏幕灯光：开启（%dx%d 图像）。\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "已启用扬声器（实验性）：触觉反馈 + 扬声器声音通过报告 0x36 (Opus) 发送。\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "直通模式：音频一到就立即发送触觉反馈报告（%d 字节，%.1f ms）。\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "USB/IP 服务器正在监听 127.0.0.1:3240（设备 1-1）。\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "找不到 usbip.exe。请安装 usbip-win2，或用以下命令手动连接：\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "正在通过 usbip-win2 连接...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "usbip attach 以代码 %d 退出。如果提示 'access denied'，请以管理员身份运行 ds5haptics。\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4)：传统震动，无触觉反馈和自适应扳机"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360：传统震动，无触觉反馈和自适应扳机"},
    {"PS5 (full DualSense)",
     "PS5（完整 DualSense）"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\n正在将虚拟手柄切换到 %s 模式...\n"},
    {"Virtual controller mode: %s.\n",
     "虚拟手柄模式：%s。\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "本程序运行期间，Windows 会识别到所选的兼容手柄。\n按 Ctrl+C 停止。\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "本程序运行期间，Windows 会识别到一个带扬声器的有线 DualSense。\n"
     "手柄麦克风在 Bluetooth 下不可用：请在 Discord 等应用中选择你自己的麦克风。\n"
     "游戏的原生触觉反馈（扬声器声道 3 和 4）会通过 Bluetooth 发送到手柄。\n"
     "如果 Windows 把手柄选为音频输出或麦克风，ds5haptics 会切回你原来使用的\n"
     "设备（ds5haptics.ini 中的 restore_audio）。\n"
     "按 Ctrl+C 停止。\n"
     "请用 HidHide 隐藏真实的 Bluetooth 手柄，以免游戏识别到两个手柄。\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\n无法识别 stats_hotkey = \"%s\"；不启用键盘快捷键。\n"},
    {"\nStart with Windows %s%s.\n",
     "\n随 Windows 启动：%s%s。\n"},
    {"on",
     "开启"},
    {" (could not be changed)",
     "（无法更改）"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\n配置文件 %s%s%s：模式 %s，扬声器 x%.1f，触觉反馈 x%.1f%s\n"},
    {" for ",
     " / 游戏 "},
    {", controller volume at maximum",
     "，手柄音量最大"},
    {"game sound only",
     "仅游戏声音"},
    {"all Windows sound (this Windows can't capture a single program)",
     "Windows 的全部声音（此版本 Windows 无法单独捕获某个程序）"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\n无法捕获游戏声音：没有模拟触觉反馈和扬声器。\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\n模拟触觉反馈%s来源：%s（灵敏度 %d）。\n"},
    {", plus the sound with voices on the speaker,",
     "，外加扬声器播放含人声的声音，"},
    {", plus high-pitched sounds on the speaker,",
     "，外加扬声器播放高音部分，"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\n设置菜单：已将 %zu 项更改保存到 ds5haptics.ini 的 %s。\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\n设置菜单：无法保存到 ds5haptics.ini；已恢复之前的值。\n"},
    {"\nController shaken: switching to %s mode",
     "\n已摇晃手柄：切换到 %s 模式"},
    {" and saving it in the [%s] profile.\n",
     "，并保存到 [%s] 配置文件。\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "如果游戏没有识别到手柄，请重启游戏。\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nWindows 把手柄选成了音频设备：正在切回 %s。\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini 已更改：已重新加载配置文件。\n"},
    {"\n%s closed: back to the general profile.\n",
     "\n%s 已关闭：回到通用配置文件。\n"},
    {"\nGame in the foreground: %s\n",
     "\n前台游戏：%s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "游戏没有配置文件：将在你游玩时观察它是否使用 DualSense（手柄使用 %u 秒；加载画面不计）。如果不使用，将切换到 %s 模式。\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s 使用 DualSense：保持 PS5 模式。\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s 不使用手柄：未做更改。\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s 在 %u 秒的游玩中没有使用 DualSense：切换到 %s 模式"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     "，并以 [%s] 保存到 ds5haptics.ini。\n"},
    {" (could not save it in ds5haptics.ini).\n",
     "（无法保存到 ds5haptics.ini）。\n"},
    {"virtual controller connected",
     "虚拟手柄已连接"},
    {"connecting the virtual controller...",
     "正在连接虚拟手柄..."},
    {"waiting for usbip-win2",
     "等待 usbip-win2"},
    {"simulated",
     "模拟"},
    {"silent",
     "静音"},
    {"game sends none",
     "游戏未发送"},
    {"no audio",
     "无音频"},
    {" | gaps %u%s",
     " | 卡顿 %u%s"},
    {" | speaker: Opus ERROR",
     " | 扬声器：Opus 错误"},
    {" | speaker",
     " | 扬声器"},
    {" | buffer %2.0fms dropouts %u",
     " | 缓冲 %2.0fms 断音 %u"},
    {"waiting",
     "等待中"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | 模式 %s | BT %s %3.0fHz%s | 输出 %-5u%s | %s 打击 %u 扬声器 %u      "},
    {"simulated haptics",
     "模拟触觉反馈"},
    {"classic rumble",
     "传统震动"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fHz%s | 输出 %-5u%s | 触觉反馈 [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\n正在关闭虚拟手柄...\n"},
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
     "ds5haptics — 通过 Bluetooth 使用 DualSense 并支持触觉反馈\n"
     "\n"
     "用法：\n"
     "  ds5haptics list                      列出已连接的 DualSense 手柄\n"
     "  ds5haptics info                      检查完整模式和写入（灯条变绿）\n"
     "  ds5haptics test sine [Hz] [秒]       正弦波（默认 150 Hz，3 秒）\n"
     "  ds5haptics test sweep [秒]           40-400 Hz 扫频\n"
     "  ds5haptics test pulses [秒]          左右交替敲击\n"
     "  ds5haptics play file.wav             将 WAV 文件作为触觉反馈播放\n"
     "  ds5haptics raw file.raw              原始 s8 立体声 3000 Hz（SAxense 格式）\n"
     "  ds5haptics sources                   列出 Windows 音频输出\n"
     "  ds5haptics live                      将电脑上播放的声音转为触觉反馈\n"
     "  ds5haptics virtual                   创建虚拟 USB DualSense（需要 usbip-win2）\n"
     "  ds5haptics background               与 'virtual --speaker' 相同，但没有窗口\n"
     "  ds5haptics stop                      停止后台实例\n"
     "  ds5haptics autostart on|off|status   随 Windows 自动启动\n"
     "  ds5haptics hidhide-setup             自动设置 HidHide\n"
     "  ds5haptics config                    打开各游戏配置文件（模式、扬声器、触觉反馈、电池）\n"
     "  ds5haptics battery                   显示手柄电量\n"
     "\n"
     "通用选项：\n"
     "  --device N      使用 'list' 中的第 N 个手柄\n"
     "  --gain G        额外增益（1.0；不带 AGC 的 live：2.0）\n"
     "  --ch L,R        要使用的声道，从 1 开始（4 声道 WAV：3,4；live：1,2）\n"
     "  --loop          循环播放文件，直到按 Ctrl+C\n"
     "  --setreport     用 HidD_SetOutputReport 代替 WriteFile 发送\n"
     "  --seq           实验性：在字节 1 的高半字节中为报告编号\n"
     "  --no-lightbar   不更改灯条颜色\n"
     "  --lang CODE     语言：en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru（默认：Windows 的语言）\n"
     "\n"
     "'live' 选项：\n"
     "  --source N      要捕获的输出，取自 'sources'（默认：默认输出）\n"
     "  --lowpass Hz    低通滤波，只保留低音和打击感（300；0 = 关闭）\n"
     "  --gate X        低于此电平不振动（带 AGC 为 0.001，不带为 0.01；0 = 关闭）\n"
     "  --latency ms    预缓冲：越小越快，越大断音越少（25）\n"
     "  --level X       固定触觉反馈强度，0.05-1.0（0.9 = 90%%）\n"
     "  --agc-release ms  音量下降时的适应速度（1000）\n"
     "  --no-agc        不固定强度：触觉反馈跟随音频音量\n"
     "  --no-volcomp    不补偿 Windows 音量\n"
     "\n"
     "'virtual' 选项：\n"
     "  --mode M        ps5、ps4 或 xbox：游戏看到的手柄类型（不指定则由配置文件决定）\n"
     "  --no-attach     不运行 'usbip attach'（手动连接）\n"
     "  --wait          等待手柄开机，而不是直接退出\n"
     "  --no-tray       不显示托盘图标和统计面板\n"
     "  --log file      将输出写入文件（无状态行）\n"
     "  --no-output     诊断：不把游戏输出转发给手柄\n"
     "  --no-haptics    不把游戏音频转为触觉反馈\n"
     "  --strip-audio-flags  诊断：不转发游戏的音频设置\n"
     "  --gain G        原生触觉反馈增益（1.0）\n"
     "  --speaker       实验性：同时传输手柄扬声器的声音\n"
     "  --normal        预缓冲模式（默认是延迟更低的直通模式）\n"
     "  --report-bytes N  实验性，直通模式：32 = 每 5.3 ms 一个报告（默认 64）\n"
     "  --latency ms    普通模式的预缓冲（20）\n"},
    {"Missing value for %s\n",
     "缺少 %s 的值\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode 必须是 ps5、ps4 或 xbox\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes 必须在 16 到 64 之间\n"},
    {"--ch expects L,R\n",
     "--ch 的格式应为 L,R\n"},
    {"ds5haptics in the background\n",
     "ds5haptics 后台运行\n"},
    {"Unknown test: %s\n",
     "未知的测试：%s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV：%u Hz，%u 声道，%.2f 秒 -> 使用声道 %d 和 %d\n"},
    {"No samples to send.\n",
     "没有可发送的采样。\n"},
    {"Haptics",
     "触觉反馈"},
    {"Speaker",
     "扬声器"},
    {"Mode",
     "模式"},
    {"Light bar",
     "灯条"},
    {"Screen light",
     "屏幕灯光"},
    {"Sensitivity",
     "灵敏度"},
    {"Notice sounds",
     "提示音"},
    {"Notice volume",
     "提示音量"},
    {" (on close)",
     "（关闭后生效）"},
    {"light|off",
     "关闭"},
    {"yes",
     "是"},
    {"Saves to [general] (all games)",
     "保存到 [general]（所有游戏）"},
    {"Saves to [",
     "保存到 ["},
    {"]   * = all games",
     "]   * = 所有游戏"},
    {"not set",
     "未设置"},
    {"no effect",
     "无效果"},
    {"effect on",
     "效果开启"},
    {"PS4 mode",
     "PS4 模式"},
    {"Xbox mode",
     "Xbox 模式"},
    {"PS5 mode",
     "PS5 模式"},
    {" - battery ",
     " - 电量 "},
    {" (full)",
     "（已满）"},
    {" (LOW)",
     "（不足）"},
    {" - controller disconnected",
     " - 手柄已断开"},
    {"Show stats",
     "显示统计"},
    {"Start with Windows",
     "随 Windows 启动"},
    {"Exit",
     "退出"},
    {"SETTINGS",
     "设置"},
    {"PS4 MODE",
     "PS4 模式"},
    {"XBOX MODE",
     "XBOX 模式"},
    {"PS5 MODE",
     "PS5 模式"},
    {"unknown",
     "未知"},
    {"  fully charged",
     "  已充满"},
    {"  charging",
     "  充电中"},
    {"  LOW BATTERY",
     "  电量不足"},
    {"Battery",
     "电量"},
    {"none",
     "无"},
    {"Game",
     "游戏"},
    {"Controller",
     "手柄"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth 已断开"},
    {"not available (classic rumble only)",
     "不可用（仅传统震动）"},
    {"Triggers",
     "扳机"},
    {"DSX mod: ",
     "DSX 模组："},
    {"not available in this mode",
     "此模式下不可用"},
    {"plural|not available in this mode",
     "此模式下不可用"},
    {"Latency",
     "延迟"},
    {"not used by the game",
     "游戏未使用"},
    {", volume ",
     "，音量 "},
    {" (forced)",
     "（强制）"},
    {"~%.0f ms added",
     "约增加 %.0f ms"},
    {", send %.1f ms",
     "，发送 %.1f ms"},
    {", gaps ",
     "，卡顿 "},
    {"no haptics right now",
     "当前无触觉反馈"},
    {"Saver",
     "省电"},
    {"% of sends skipped (silence)",
     "% 的发送已跳过（静音）"},
    {"off (battery_saver = no)",
     "关闭 (battery_saver = no)"},
    {"Mic button",
     "麦克风键"},
    {" to hide",
     "：隐藏"},
    {" · hold it: settings",
     " · 长按：设置"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     "：无法注册快捷键（已被其他程序占用）。请用麦克风键或点击图标打开统计。"},
    {"Could not create the tray icon.",
     "无法创建托盘图标。"},
    {"USB/IP: unknown command ",
     "USB/IP：未知命令 "},
    {"USB/IP: device imported by the client",
     "USB/IP：客户端已导入设备"},
    {"USB/IP: client disconnected",
     "USB/IP：客户端已断开"},
    {"USB/IP: unknown URB command ",
     "USB/IP：未知 URB 命令 "},
    {"Microphone",
     "麦克风"},
    {": the game started streaming audio",
     "：游戏开始传输音频"},
    {": streaming stopped",
     "：传输已停止"},
    {"Feature report 0x",
     "特性报告 0x"},
    {" not available on the controller",
     " 在手柄上不可用"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI：无法创建设备枚举器"},
    {"WASAPI: output device not available",
     "WASAPI：输出设备不可用"},
    {"WASAPI: Activate failed",
     "WASAPI：Activate 失败"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI：GetMixFormat 失败"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI：Initialize（环回）失败"},
    {"WASAPI: GetService failed",
     "WASAPI：GetService 失败"},
    {"WASAPI: unsupported format",
     "WASAPI：不支持的格式"},
    {" (using channels ",
     " (使用声道 "},
    {" and ",
     " 和 "},
    {"WASAPI: Start failed",
     "WASAPI：Start 失败"},
    {"Capturing: ",
     "正在捕获："},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI：设备丢失（默认输出是不是变了？）。正在重试..."},
    {"no",
     "否"},
    {"Language",
     "语言"},
    {"auto",
     "自动"},
};

}  // namespace ds5
