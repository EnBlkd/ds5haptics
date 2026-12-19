// SPDX-License-Identifier: MPL-2.0
// lang/ja.h - 日本語 (Japanese)
// Catalog: English text (exactly as in the code) -> translation. See src/i18n.h.
// A text that is not here is shown in English.
#pragma once

namespace ds5 {

static const LangEntry kLangJaEntries[] = {
    {"No DualSense found.\n"
     " - Is it on? Press the PS button.\n"
     " - Is it paired over Bluetooth in Windows Settings?\n"
     " - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n",
     "DualSense が見つかりません。\n"
     " - 電源は入っていますか? PS ボタンを押してください。\n"
     " - Windows の設定で Bluetooth ペアリングされていますか?\n"
     " - HidHide を使っている場合: ds5haptics.exe のこのパスが 'Applications' で許可されていますか?\n"},
    {"--device %d does not exist (there are %zu).\n",
     "--device %d は存在しません (%zu 台あります)。\n"},
    {"A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n",
     "DualSense は接続されていますが、Bluetooth ではありません (USB 接続ですか?)。ケーブルを抜いてください。\n"},
    {"WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n",
     "警告: DualSense が %d 台 Bluetooth で接続されています。ds5haptics は現在 1 台だけ使用します。\n"},
    {"Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n",
     "使用: [%d] %s  VID %04X PID %04X  %s  (入力 %u / 出力 %u / フィーチャー %u バイト)\n"},
    {"WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n",
     "警告: このプログラムは Bluetooth 用です。USB ではハプティクスはオーディオ経由で送られます。\n"},
    {"WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n",
     "警告: ディスクリプターが %u バイトの出力レポートを宣言しています (< %zu)。レポート 0x32 が拒否される可能性があります。\n"},
    {"Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n",
     "コントローラーを開けませんでした (%s)。\nDSX、DS4Windows など、コントローラーを使用中のプログラムを閉じてください。\n"},
    {"WARNING: could not read feature report 0x05 (%s).\n",
     "警告: フィーチャーレポート 0x05 を読み取れませんでした (%s)。\n"},
    {"WARNING: light bar report 0x31 failed (%s).\n",
     "警告: ライトバーのレポート 0x31 の送信に失敗しました (%s)。\n"},
    {"  Win MUTED",
     "  Win ミュート"},
    {" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u",
     " レベル [%s]%s%s%s  バッファ %4.1f ms  音切れ %u"},
    {" CLIPS",
     " クリップ"},
    {"\nError writing report 0x32: %s\n",
     "\nレポート 0x32 の書き込みエラー: %s\n"},
    {"No report could be sent. Try --setreport.\n",
     "レポートを 1 件も送信できませんでした。--setreport を試してください。\n"},
    {"  failed ",
     "  失敗 "},
    {"\r sent %zu  failed %zu  write %.2f/%.2f ms   ",
     "\r 送信 %zu  失敗 %zu  書き込み %.2f/%.2f ms   "},
    {"\nDone: sent %zu, failed %zu, late %zu.\n",
     "\n完了: 送信 %zu、失敗 %zu、遅延 %zu。\n"},
    {"Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n",
     "ハプティクスを %.2f 秒再生中 (レポート間隔 %.3f ms)%s。Ctrl+C で停止。\n"},
    {" in a loop",
     "、ループ再生"},
    {"No DualSense found.\n",
     "DualSense が見つかりません。\n"},
    {"No input report arrived (%s). Move a stick and try again.\n",
     "入力レポートが届きませんでした (%s)。スティックを動かしてからもう一度試してください。\n"},
    {"Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n",
     "入力レポート: フル %d 件 (0x31)、ベーシック %d 件 (0x01)、その他 %d 件。最後: 0x%02X -> %s\n"},
    {"full mode, OK",
     "フルモード、OK"},
    {"still in basic mode",
     "まだベーシックモード"},
    {"If the light bar turned green, writing over Bluetooth works.\n",
     "ライトバーが緑色になっていれば、Bluetooth での書き込みは動作しています。\n"},
    {"No audio output devices found.\n",
     "オーディオ出力デバイスが見つかりません。\n"},
    {"Output devices (whatever plays on them can be turned into haptics):\n",
     "出力デバイス (ここで再生される音をハプティクスに変換できます):\n"},
    {"   <- default",
     "   <- 既定"},
    {"--source %d does not exist. Use 'ds5haptics sources' to see the list.\n",
     "--source %d は存在しません。'ds5haptics sources' で一覧を確認してください。\n"},
    {"Could not capture audio from the selected output.\n",
     "選択した出力のオーディオをキャプチャできませんでした。\n"},
    {"Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n",
     "固定強度 %.0f%% (AGC) | Windows 音量 %s | 追加ゲイン %.2f\n"},
    {"not compensated",
     "補正なし"},
    {"Gain %.2f (AGC off) | Windows volume %s\n",
     "ゲイン %.2f (AGC オフ) | Windows 音量 %s\n"},
    {"Low-pass %s | gate %.3f | pre-buffer %.0f ms\n",
     "ローパス %s | ゲート %.3f | プリバッファ %.0f ms\n"},
    {"off",
     "オフ"},
    {"Play music, a video or a game. Ctrl+C to stop.\n",
     "音楽、動画、ゲームを再生してください。Ctrl+C で停止。\n"},
    {"Could not start in the background (%s).\n",
     "バックグラウンドで起動できませんでした (%s)。\n"},
    {"ds5haptics is running in the background (no window).\n"
     "Log: %s\n"
     "To stop it: ds5haptics stop\n",
     "ds5haptics はバックグラウンドで実行中です (ウィンドウなし)。\n"
     "ログ: %s\n"
     "停止するには: ds5haptics stop\n"},
    {"ds5haptics is already running.\nLook for the controller icon next to the clock.",
     "ds5haptics はすでに実行中です。\n時計の横にあるコントローラーのアイコンを探してください。"},
    {"ds5haptics is not running.\n",
     "ds5haptics は実行されていません。\n"},
    {"ds5haptics was asked to stop.\n",
     "ds5haptics に停止を要求しました。\n"},
    {"Could not open the registry.\n",
     "レジストリを開けませんでした。\n"},
    {"Could not enable start with Windows.\n",
     "Windows 起動時の自動実行を有効にできませんでした。\n"},
    {"Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n",
     "完了: Windows にサインインすると ds5haptics が自動で起動します (ウィンドウなし)。\nプログラムを別のフォルダーに移動した場合は、もう一度実行してください。\n"},
    {"Could not disable start with Windows.\n",
     "Windows 起動時の自動実行を無効にできませんでした。\n"},
    {"Start with Windows disabled.\n",
     "Windows 起動時の自動実行を無効にしました。\n"},
    {"Start with Windows: ON\n  %s\n",
     "Windows 起動時に実行: オン\n  %s\n"},
    {"Start with Windows: off\n",
     "Windows 起動時に実行: オフ\n"},
    {"HidHide is not installed (HidHideCLI.exe not found).\n",
     "HidHide がインストールされていません (HidHideCLI.exe が見つかりません)。\n"},
    {"Hiding from games: %s\n",
     "ゲームから隠す: %s\n"},
    {"The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n",
     "Bluetooth で DualSense が見つかりませんでした: 電源を入れて (PS ボタン)、'ds5haptics hidhide-setup' をもう一度実行してください。\nプログラムは HidHide で許可済みです。\n"},
    {"HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n",
     "HidHideCLI がコード %d で終了しました。HidHide の設定ウィンドウが開いていれば閉じて\nもう一度試すか、手動で設定してください (README)。\n"},
    {"Done: program allowed in HidHide (%s)%s.\n",
     "完了: プログラムを HidHide で許可しました (%s)%s。\n"},
    {", Bluetooth controller hidden and hiding enabled",
     "、Bluetooth コントローラーを非表示にして非表示機能を有効にしました"},
    {"Turn the controller off and on once for the change to take effect.\n",
     "変更を反映するには、コントローラーの電源を一度入れ直してください。\n"},
    {"Controller battery: %d%%%s\n",
     "コントローラーのバッテリー: %d%%%s\n"},
    {" (fully charged)",
     " (フル充電)"},
    {" (charging)",
     " (充電中)"},
    {"Could not read the battery (the controller sent no full reports).\n",
     "バッテリーを読み取れませんでした (コントローラーがフルレポートを送信していません)。\n"},
    {"Per-game profiles: %s\n",
     "ゲーム別プロファイル: %s\n"},
    {"Opened in Notepad. Changes apply by themselves when you save.\n",
     "メモ帳で開きました。保存すると変更が自動で反映されます。\n"},
    {"Open it with Notepad yourself.\n",
     "メモ帳で手動で開いてください。\n"},
    {"no instance path",
     "インスタンスパスなし"},
    {"HidHide not installed",
     "HidHide 未インストール"},
    {"could not query HidHide",
     "HidHide に問い合わせできません"},
    {"already hidden",
     "すでに非表示"},
    {"was NOT hidden: hidden now (",
     "非表示ではありませんでした: 今非表示にしました ("},
    {"is NOT hidden and could not be hidden (is the HidHide window open?)",
     "非表示ではなく、非表示にもできませんでした (HidHide のウィンドウが開いていますか?)"},
    {"ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n",
     "ds5haptics はすでに実行中です (バックグラウンドかもしれません)。停止するには: ds5haptics stop\n"},
    {"Could not start Winsock.\n",
     "Winsock を開始できませんでした。\n"},
    {"DualSense over Bluetooth with haptics",
     "Bluetooth の DualSense でハプティクス"},
    {"Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n",
     "スタートメニューに \"ds5haptics\" のショートカットを作成しました (次回の起動用)。\n"},
    {"Waiting for you to turn on the DualSense (PS button)...\n",
     "DualSense の電源が入るのを待っています (PS ボタン)...\n"},
    {"WARNING: could not read feature report 0x%02X from the controller.\n",
     "警告: コントローラーからフィーチャーレポート 0x%02X を読み取れませんでした。\n"},
    {"\n[diag] The game requested feature report 0x%02X: %s\n",
     "\n[diag] ゲームがフィーチャーレポート 0x%02X を要求しました: %s\n"},
    {"answered from cache",
     "キャッシュから応答"},
    {"read from the controller",
     "コントローラーから読み取り"},
    {"NOT available",
     "利用不可"},
    {"\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n",
     "\n[diag] ゲームがコントローラースピーカーの音量を %d (0x%02X) に設定しました%s\n"},
    {" -> forced to maximum by the profile",
     " -> プロファイルにより最大に固定"},
    {"\n"
     "[diag] Game output #%u (%zu bytes)%s:\n"
     "      %s\n",
     "\n"
     "[diag] ゲーム出力 #%u (%zu バイト)%s:\n"
     "      %s\n"},
    {" — NOT forwarded (--no-output)",
     " — 転送しません (--no-output)"},
    {"\n[diag] Error forwarding the output to the controller: %s\n",
     "\n[diag] 出力をコントローラーへ転送中にエラー: %s\n"},
    {"\n"
     "[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n"
     "      %s\n",
     "\n"
     "[diag] ゲームがフィーチャーレポート 0x%02X (%zu バイト) を書き込もうとしましたが、無視しました:\n"
     "      %s\n"},
    {"WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n",
     "警告: このビルドはスピーカーに対応していません (libopus なし)。CMake をインストールして build.bat でビルドしてください。\n"},
    {"\n[mods] Got a UDP message that could not be understood: %.80s\n",
     "\n[mods] 解釈できない UDP メッセージを受信しました: %.80s\n"},
    {"\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n",
     "\n[mods] DSX の Mod が接続しました (UDP 6969): トリガー %u 個、ライト %u 個。\n"},
    {"\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n",
     "\n[mods] UDP ポート 6969 を開けませんでした (DSX が起動していますか?)。DSX の Mod は ds5haptics では動作しません。\n"},
    {"Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n",
     "127.0.0.1 のポート 3240 を開けませんでした (別の USB/IP プログラムが使用中ですか?)。\n"},
    {"D-pad: move and change",
     "方向キー: 移動と変更"},
    {"Circle or mic button: save and close",
     "○ かマイクボタン: 保存して閉じる"},
    {"\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n",
     "\n[diag] Bluetooth コントローラーが %.1f 秒後に再接続しました (%s)。\n"},
    {"[diag] HidHide: %s. Game settings re-sent: %zu reports.\n",
     "[diag] HidHide: %s。ゲームの設定を再送信: レポート %zu 件。\n"},
    {"\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n",
     "\n[diag] Bluetooth コントローラーとの接続が切れました (%s)。再接続を待っています...\n"},
    {"\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n",
     "\n[diag] 再接続後: フルレポート %d 件 (0x31)、ベーシック %d 件 (0x01)%s\n"},
    {" — STUCK IN BASIC MODE",
     " — ベーシックモードのまま"},
    {"\nController battery: %d%%%s\n",
     "\nコントローラーのバッテリー: %d%%%s\n"},
    {"\nLow battery (%d%%): the mic button light will keep pulsing.\n",
     "\nバッテリー残量低下 (%d%%): マイクボタンのライトが点滅し続けます。\n"},
    {"\nBattery: the mic button light is back to normal (%d%%).\n",
     "\nバッテリー: マイクボタンのライトが通常に戻りました (%d%%)。\n"},
    {"\nWARNING: could not start the Opus encoder; haptics only.\n",
     "\n警告: Opus エンコーダーを開始できませんでした。ハプティクスのみ動作します。\n"},
    {"\nScreen light: on (%dx%d image).\n",
     "\n画面連動ライト: オン (%dx%d の画像)。\n"},
    {"Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n",
     "スピーカー有効 (実験的): ハプティクス + スピーカー音をレポート 0x36 (Opus) で送信します。\n"},
    {"Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n",
     "ダイレクトモード: 各ハプティクスレポート (%d バイト、%.1f ms) をオーディオが届き次第送信します。\n"},
    {"USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n",
     "USB/IP サーバーが 127.0.0.1:3240 で待機中 (デバイス 1-1)。\n"},
    {"usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n",
     "usbip.exe が見つかりません。usbip-win2 をインストールするか、手動で接続してください:\n  usbip attach -r 127.0.0.1 -b 1-1\n"},
    {"Connecting through usbip-win2...\n",
     "usbip-win2 経由で接続中...\n"},
    {"usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n",
     "usbip attach がコード %d で終了しました。'access denied' と表示される場合は、ds5haptics を管理者として実行してください。\n"},
    {"PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers",
     "PS4 (DualShock 4): 従来の振動のみ、ハプティクスとアダプティブトリガーなし"},
    {"Xbox 360: classic rumble, no haptics or adaptive triggers",
     "Xbox 360: 従来の振動のみ、ハプティクスとアダプティブトリガーなし"},
    {"PS5 (full DualSense)",
     "PS5 (DualSense フル機能)"},
    {"\nSwitching the virtual controller to %s mode...\n",
     "\n仮想コントローラーを %s モードに切り替えています...\n"},
    {"Virtual controller mode: %s.\n",
     "仮想コントローラーのモード: %s。\n"},
    {"While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n",
     "これを開いている間、Windows には選択した互換コントローラーが見えます。\nCtrl+C で停止。\n"},
    {"While this is open, Windows sees a wired DualSense, with speaker.\n"
     "The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
     "The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
     "If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
     "you had (restore_audio in ds5haptics.ini).\n"
     "Ctrl+C to stop.\n"
     "Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n"
     "\n",
     "これを開いている間、Windows にはスピーカー付きの有線 DualSense が見えます。\n"
     "コントローラーのマイクは Bluetooth では動作しません: Discord などでは別のマイクを選んでください。\n"
     "ゲームのネイティブハプティクス (スピーカーのチャンネル 3 と 4) は Bluetooth でコントローラーに送られます。\n"
     "Windows がコントローラーをオーディオ出力やマイクに選んだ場合、ds5haptics が元のデバイスに\n"
     "戻します (ds5haptics.ini の restore_audio)。\n"
     "Ctrl+C で停止。\n"
     "ゲームにコントローラーが 2 台見えないよう、実際の Bluetooth コントローラーを HidHide で隠してください。\n"
     "\n"},
    {"\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n",
     "\nstats_hotkey = \"%s\" を解釈できません。キーボードショートカットなし。\n"},
    {"\nStart with Windows %s%s.\n",
     "\nWindows 起動時に実行: %s%s。\n"},
    {"on",
     "オン"},
    {" (could not be changed)",
     " (変更できませんでした)"},
    {"\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n",
     "\nプロファイル %s%s%s: モード %s、スピーカー x%.1f、ハプティクス x%.1f%s\n"},
    {" for ",
     " / ゲーム: "},
    {", controller volume at maximum",
     "、コントローラー音量は最大"},
    {"game sound only",
     "ゲームの音のみ"},
    {"all Windows sound (this Windows can't capture a single program)",
     "Windows の全サウンド (この Windows では単一プログラムをキャプチャできません)"},
    {"\nCould not capture the game's sound: no simulated haptics or speaker.\n",
     "\nゲームの音をキャプチャできませんでした: 疑似ハプティクスとスピーカーはありません。\n"},
    {"\nSimulated haptics%s from %s (sensitivity %d).\n",
     "\n疑似ハプティクス%s: 音源は%s (感度 %d)。\n"},
    {", plus the sound with voices on the speaker,",
     " + スピーカーで音声を含むサウンド"},
    {", plus high-pitched sounds on the speaker,",
     " + スピーカーで高音域のサウンド"},
    {"\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n",
     "\n設定メニュー: %zu 件の変更を ds5haptics.ini の %s に保存しました。\n"},
    {"\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n",
     "\n設定メニュー: ds5haptics.ini に保存できませんでした。以前の値に戻しました。\n"},
    {"\nController shaken: switching to %s mode",
     "\nコントローラーが振られました: %s モードに切り替え"},
    {" and saving it in the [%s] profile.\n",
     "、[%s] プロファイルに保存します。\n"},
    {"If the game does not pick up the controller, restart it.\n",
     "ゲームがコントローラーを認識しない場合は、ゲームを再起動してください。\n"},
    {"\nWindows had picked the controller as an audio device: switching back to %s.\n",
     "\nWindows がコントローラーをオーディオデバイスに選びました: %s に戻します。\n"},
    {"\nds5haptics.ini changed: profiles reloaded.\n",
     "\nds5haptics.ini が変更されました: プロファイルを再読み込みしました。\n"},
    {"\n%s closed: back to the general profile.\n",
     "\n%s が終了しました: 全般プロファイルに戻ります。\n"},
    {"\nGame in the foreground: %s\n",
     "\n前面のゲーム: %s\n"},
    {"Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n",
     "プロファイルのないゲーム: プレイ中に DualSense を使うか監視します (コントローラー使用 %u 秒、ロード画面は除く)。使わない場合は %s モードに切り替えます。\n"},
    {"\n%s uses the DualSense: staying in PS5 mode.\n",
     "\n%s は DualSense を使用します: PS5 モードを維持します。\n"},
    {"\n%s does not use controllers: nothing changed.\n",
     "\n%s はコントローラーを使用しません: 変更なし。\n"},
    {"\n%s did not use the DualSense in %u s of play: switching to %s mode",
     "\n%s はプレイ %u 秒間 DualSense を使用しませんでした: %s モードに切り替え"},
    {" and saving it in ds5haptics.ini as [%s].\n",
     "、ds5haptics.ini に [%s] として保存します。\n"},
    {" (could not save it in ds5haptics.ini).\n",
     " (ds5haptics.ini に保存できませんでした)。\n"},
    {"virtual controller connected",
     "仮想コントローラー接続済み"},
    {"connecting the virtual controller...",
     "仮想コントローラーを接続中..."},
    {"waiting for usbip-win2",
     "usbip-win2 を待機中"},
    {"simulated",
     "疑似"},
    {"silent",
     "無音"},
    {"game sends none",
     "ゲームが送信なし"},
    {"no audio",
     "音声なし"},
    {" | gaps %u%s",
     " | 途切れ %u%s"},
    {" | speaker: Opus ERROR",
     " | スピーカー: Opus エラー"},
    {" | speaker",
     " | スピーカー"},
    {" | buffer %2.0fms dropouts %u",
     " | バッファ %2.0fms 音切れ %u"},
    {"waiting",
     "待機中"},
    {"\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      ",
     "\r %s | モード %s | BT %s %3.0fHz%s | 出力 %-5u%s | %s ヒット %u スピーカー %u      "},
    {"simulated haptics",
     "疑似ハプティクス"},
    {"classic rumble",
     "従来の振動"},
    {"\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    ",
     "\r %s | BT %s %3.0fHz%s | 出力 %-5u%s | ハプティクス [%s] %-9s%s    "},
    {"\nClosing the virtual controller...\n",
     "\n仮想コントローラーを閉じています...\n"},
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
     "ds5haptics — Bluetooth の DualSense でハプティクス\n"
     "\n"
     "使い方:\n"
     "  ds5haptics list                      接続中の DualSense コントローラーを一覧表示\n"
     "  ds5haptics info                      フルモードと書き込みを確認 (ライトバーが緑色)\n"
     "  ds5haptics test sine [Hz] [秒]       サイン波 (既定 150 Hz、3 秒)\n"
     "  ds5haptics test sweep [秒]           40-400 Hz スイープ\n"
     "  ds5haptics test pulses [秒]          左右交互のタップ\n"
     "  ds5haptics play file.wav             WAV ファイルをハプティクスとして再生\n"
     "  ds5haptics raw file.raw              Raw s8 ステレオ 3000 Hz (SAxense 形式)\n"
     "  ds5haptics sources                   Windows のオーディオ出力を一覧表示\n"
     "  ds5haptics live                      PC で再生中の音をハプティクスに変換\n"
     "  ds5haptics virtual                   仮想 USB DualSense を作成 (usbip-win2 が必要)\n"
     "  ds5haptics background               'virtual --speaker' と同じ、ウィンドウなし\n"
     "  ds5haptics stop                      バックグラウンドのインスタンスを停止\n"
     "  ds5haptics autostart on|off|status   Windows 起動時に自動実行\n"
     "  ds5haptics hidhide-setup             HidHide を自動設定\n"
     "  ds5haptics config                    ゲーム別プロファイルを開く (モード、スピーカー、ハプティクス、バッテリー)\n"
     "  ds5haptics battery                   コントローラーのバッテリーを表示\n"
     "\n"
     "共通オプション:\n"
     "  --device N      'list' の N 番のコントローラーを使用\n"
     "  --gain G        追加ゲイン (1.0; AGC なしの live: 2.0)\n"
     "  --ch L,R        使用するチャンネル、1 から (4 チャンネル WAV: 3,4; live: 1,2)\n"
     "  --loop          Ctrl+C までファイルを繰り返す\n"
     "  --setreport     WriteFile の代わりに HidD_SetOutputReport で送信\n"
     "  --seq           実験的: バイト 1 の上位ニブルにレポート番号を付ける\n"
     "  --no-lightbar   ライトバーの色を変更しない\n"
     "  --lang CODE     言語: en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (既定: Windows の言語)\n"
     "\n"
     "'live' のオプション:\n"
     "  --source N      キャプチャする出力、'sources' の番号 (既定: 既定の出力)\n"
     "  --lowpass Hz    低音と打撃音を残すローパス (300; 0 = オフ)\n"
     "  --gate X        このレベル未満では振動なし (AGC ありで 0.001、なしで 0.01; 0 = オフ)\n"
     "  --latency ms    プリバッファ: 小さいほど速く、大きいほど音切れが少ない (25)\n"
     "  --level X       ハプティクスの固定強度、0.05-1.0 (0.9 = 90%%)\n"
     "  --agc-release ms  音量が下がったときの追従の速さ (1000)\n"
     "  --no-agc        固定強度なし: ハプティクスがオーディオの音量に従う\n"
     "  --no-volcomp    Windows の音量を補正しない\n"
     "\n"
     "'virtual' のオプション:\n"
     "  --mode M        ps5、ps4、xbox: ゲームから見えるコントローラーの種類 (指定なしならプロファイルが決定)\n"
     "  --no-attach     'usbip attach' を実行しない (手動で接続)\n"
     "  --wait          終了せずにコントローラーの電源が入るのを待つ\n"
     "  --no-tray       トレイアイコンと統計パネルなし\n"
     "  --log file      出力をファイルに書き込む (ステータス行なし)\n"
     "  --no-output     診断: ゲームの出力をコントローラーへ転送しない\n"
     "  --no-haptics    ゲームのオーディオをハプティクスに変換しない\n"
     "  --strip-audio-flags  診断: ゲームのオーディオ設定を転送しない\n"
     "  --gain G        ネイティブハプティクスのゲイン (1.0)\n"
     "  --speaker       実験的: コントローラースピーカーの音も送信\n"
     "  --normal        プリバッファモード (既定は低遅延のダイレクトモード)\n"
     "  --report-bytes N  実験的、ダイレクトモード: 32 = 5.3 ms ごとにレポート (既定 64)\n"
     "  --latency ms    通常モードのプリバッファ (20)\n"},
    {"Missing value for %s\n",
     "%s の値がありません\n"},
    {"--mode must be ps5, ps4 or xbox\n",
     "--mode は ps5、ps4、xbox のいずれかを指定してください\n"},
    {"--report-bytes must be between 16 and 64\n",
     "--report-bytes は 16 から 64 の間で指定してください\n"},
    {"--ch expects L,R\n",
     "--ch は L,R の形式で指定してください\n"},
    {"ds5haptics in the background\n",
     "ds5haptics バックグラウンド実行\n"},
    {"Unknown test: %s\n",
     "不明なテスト: %s\n"},
    {"WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n",
     "WAV: %u Hz、%u チャンネル、%.2f 秒 -> チャンネル %d と %d を使用\n"},
    {"No samples to send.\n",
     "送信するサンプルがありません。\n"},
    {"Haptics",
     "ハプティクス"},
    {"Speaker",
     "スピーカー"},
    {"Mode",
     "モード"},
    {"Light bar",
     "ライトバー"},
    {"Screen light",
     "画面連動ライト"},
    {"Sensitivity",
     "感度"},
    {"Notice sounds",
     "通知音"},
    {"Notice volume",
     "通知音量"},
    {" (on close)",
     " (閉じると適用)"},
    {"light|off",
     "消灯"},
    {"yes",
     "はい"},
    {"Saves to [general] (all games)",
     "[general] に保存 (全ゲーム)"},
    {"Saves to [",
     "保存先: ["},
    {"]   * = all games",
     "]   * = 全ゲーム"},
    {"not set",
     "未設定"},
    {"no effect",
     "エフェクトなし"},
    {"effect on",
     "エフェクトあり"},
    {"PS4 mode",
     "PS4 モード"},
    {"Xbox mode",
     "Xbox モード"},
    {"PS5 mode",
     "PS5 モード"},
    {" - battery ",
     " - バッテリー "},
    {" (full)",
     " (満充電)"},
    {" (LOW)",
     " (残量低下)"},
    {" - controller disconnected",
     " - コントローラー切断"},
    {"Show stats",
     "統計を表示"},
    {"Start with Windows",
     "Windows 起動時に実行"},
    {"Exit",
     "終了"},
    {"SETTINGS",
     "設定"},
    {"PS4 MODE",
     "PS4 モード"},
    {"XBOX MODE",
     "XBOX モード"},
    {"PS5 MODE",
     "PS5 モード"},
    {"unknown",
     "不明"},
    {"  fully charged",
     "  フル充電"},
    {"  charging",
     "  充電中"},
    {"  LOW BATTERY",
     "  バッテリー残量低下"},
    {"Battery",
     "バッテリー"},
    {"none",
     "なし"},
    {"Game",
     "ゲーム"},
    {"Controller",
     "コントローラー"},
    {"Bluetooth DISCONNECTED",
     "Bluetooth 切断"},
    {"not available (classic rumble only)",
     "利用不可 (従来の振動のみ)"},
    {"Triggers",
     "トリガー"},
    {"DSX mod: ",
     "DSX Mod: "},
    {"not available in this mode",
     "このモードでは利用不可"},
    {"plural|not available in this mode",
     "このモードでは利用不可"},
    {"Latency",
     "遅延"},
    {"not used by the game",
     "ゲームが未使用"},
    {", volume ",
     "、音量 "},
    {" (forced)",
     " (固定)"},
    {"~%.0f ms added",
     "約 %.0f ms 追加"},
    {", send %.1f ms",
     "、送信 %.1f ms"},
    {", gaps ",
     "、途切れ "},
    {"no haptics right now",
     "現在ハプティクスなし"},
    {"Saver",
     "省電力"},
    {"% of sends skipped (silence)",
     "% の送信を省略 (無音)"},
    {"off (battery_saver = no)",
     "オフ (battery_saver = no)"},
    {"Mic button",
     "マイクボタン"},
    {" to hide",
     "で非表示"},
    {" · hold it: settings",
     " · 長押し: 設定"},
    {": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon.",
     ": ショートカットを登録できませんでした (別のプログラムが使用中です)。統計はマイクボタンかアイコンのクリックで開いてください。"},
    {"Could not create the tray icon.",
     "トレイアイコンを作成できませんでした。"},
    {"USB/IP: unknown command ",
     "USB/IP: 不明なコマンド "},
    {"USB/IP: device imported by the client",
     "USB/IP: クライアントがデバイスをインポートしました"},
    {"USB/IP: client disconnected",
     "USB/IP: クライアントが切断しました"},
    {"USB/IP: unknown URB command ",
     "USB/IP: 不明な URB コマンド "},
    {"Microphone",
     "マイク"},
    {": the game started streaming audio",
     ": ゲームがオーディオのストリーミングを開始しました"},
    {": streaming stopped",
     ": ストリーミングが停止しました"},
    {"Feature report 0x",
     "フィーチャーレポート 0x"},
    {" not available on the controller",
     " はコントローラーで利用できません"},
    {"WASAPI: could not create the device enumerator",
     "WASAPI: デバイス列挙子を作成できませんでした"},
    {"WASAPI: output device not available",
     "WASAPI: 出力デバイスを利用できません"},
    {"WASAPI: Activate failed",
     "WASAPI: Activate に失敗"},
    {"WASAPI: GetMixFormat failed",
     "WASAPI: GetMixFormat に失敗"},
    {"WASAPI: Initialize (loopback) failed",
     "WASAPI: Initialize (ループバック) に失敗"},
    {"WASAPI: GetService failed",
     "WASAPI: GetService に失敗"},
    {"WASAPI: unsupported format",
     "WASAPI: 未対応の形式"},
    {" (using channels ",
     " (使用チャンネル "},
    {" and ",
     " と "},
    {"WASAPI: Start failed",
     "WASAPI: Start に失敗"},
    {"Capturing: ",
     "キャプチャ中: "},
    {"WASAPI: device lost (did the default output change?). Retrying...",
     "WASAPI: デバイスが失われました (既定の出力が変わりましたか?)。再試行中..."},
    {"no",
     "いいえ"},
    {"Language",
     "言語"},
    {"auto",
     "自動"},
};

}  // namespace ds5
