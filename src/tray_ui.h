// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
//
// tray_ui.h — Ícono en la bandeja del sistema y cuadro de estadísticas (solo Windows).
//
//   - Ícono "ds5haptics" junto al reloj. Clic izquierdo, el botón de micrófono del mando o
//     un atajo de teclado (si se configuró): muestra u oculta las estadísticas. Clic derecho: Ver estadísticas / Iniciar con Windows / Salir.
//   - Cuadro semitransparente arriba a la derecha, siempre visible, que deja pasar los clics
//     al juego y no le quita el foco.
//
// Hecho con la API nativa de Windows (GDI), sin frameworks: usa muy poca memoria.
// Nada depende solo del color: cada estado se dice con texto.
// Incluir después de <windows.h>.
#pragma once
#include <shellapi.h>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "i18n.h"

#ifdef _MSC_VER
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "gdi32.lib")
#endif

namespace ds5ui {

using ds5::tr;
using ds5::trw;
using ds5::trc;

struct Stats {
    // Conexión
    std::string winState = "esperando";   // estado del mando virtual en Windows
    bool btOk = false;
    double inputHz = 0;
    int mode = 0;                          // 0 PS5, 1 PS4, 2 Xbox
    std::string game, profile;
    // Batería
    int battery = -1;
    bool charging = false, full = false, lowWarn = false;
    // Háptica
    std::string hapticState = "sin audio";
    float hapticLevel = 0;
    float hapticGain = 1;
    double ownLatencyMs = -1, writeMs = -1;
    unsigned gaps = 0;
    // Ahorro de batería: % de envíos al mando evitados porque todo estaba en silencio
    bool saverOn = true;
    int savedPct = 0;
    // Parlante
    bool speakerEnabled = false, speakerStreaming = false, volumeForced = false;
    int gameVolume = -1;
    float speakerGain = 1;
    // Gatillos adaptativos (modo de efecto que pidió el juego; -1 = nunca los configuró)
    int trigR = -1, trigL = -1;
    bool dsxMod = false;                   // un mod para DSX mandó gatillos o luces hace poco
    unsigned gameOutputs = 0;
    bool menuHint = false;                 // mantener el botón de micrófono abre el menú de ajustes
};

// Menú de ajustes (lo arma el que llama a partir de ds5::SettingsMenu): mientras 'open', el
// cuadro lo muestra en lugar de las estadísticas.
struct MenuRow {
    std::string label, value;
    float bar = -1;          // 0..1 = barra de nivel; -1 = sin barra
    wchar_t icon = 0;        // símbolo de "Segoe MDL2 Assets" delante de la etiqueta (0 = ninguno)
    bool selected = false;
};
struct MenuView {
    bool open = false;
    std::string scope;       // dónde se guardan los cambios
    std::vector<MenuRow> rows;
    std::string hint1, hint2;
};

class Tray {
public:
    struct Callbacks {
        std::function<void()> exit;
        std::function<bool()> autostartOn;
        std::function<void(bool)> setAutostart;
        std::function<void(const std::string&)> log;
    };

    ~Tray() { stop(); }

    void start(Callbacks cb) {
        cb_ = std::move(cb);
        thread_ = std::thread([this] { run(); });
    }

    void stop() {
        HWND h = hidden_.load();
        if (h) PostMessageW(h, WM_CLOSE, 0, 0);
        if (thread_.joinable()) thread_.join();
    }

    void update(const Stats& s) {
        std::lock_guard<std::mutex> lk(mu_);
        stats_ = s;
    }

    // Muestra u oculta las estadísticas (se puede llamar desde cualquier hilo)
    void toggleStats() {
        HWND h = hidden_.load();
        if (h) PostMessageW(h, kToggleMsg, 0, 0);
    }

    // Muestra, actualiza o cierra el menú de ajustes (se puede llamar desde cualquier hilo).
    // Al abrirlo el cuadro aparece aunque las estadísticas estuvieran ocultas.
    void setMenu(const MenuView& v) {
        {
            std::lock_guard<std::mutex> lk(mu_);
            menu_ = v;
        }
        HWND h = hidden_.load();
        if (h) PostMessageW(h, kMenuMsg, 0, 0);
    }

    // Atajo de teclado (mods = bits de MOD_ALT/MOD_CONTROL/MOD_SHIFT/MOD_WIN). Antes de start()
    // o mientras corre: si cambia, se vuelve a registrar.
    void setHotkey(unsigned mods, unsigned vk, const std::string& label) {
        {
            std::lock_guard<std::mutex> lk(mu_);
            if (mods == hkMods_ && vk == hkVk_) return;
            hkMods_ = mods;
            hkVk_ = vk;
            hkLabel_ = w(label);
        }
        HWND h = hidden_.load();
        if (h) PostMessageW(h, kRehotkeyMsg, 0, 0);
    }

private:
    enum : UINT { kTrayMsg = WM_APP + 1, kToggleMsg = WM_APP + 2, kRehotkeyMsg = WM_APP + 3, kMenuMsg = WM_APP + 4,
                  kIdStats = 101, kIdAutostart = 102, kIdExit = 103,
                  kTimerOverlay = 1, kTimerTip = 2, kHotkey = 1 };

    static std::string trigName(int m) {   // modo de efecto de un gatillo, en palabras
        if (m < 0) return tr("not set");
        if (m == 0 || m == 5) return tr("no effect");
        return tr("effect on");
    }
    static std::wstring w(const std::string& s) {
        if (s.empty()) return {};
        int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
        std::wstring r(n > 0 ? n - 1 : 0, L'\0');
        if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &r[0], n);
        return r;
    }
    void log(const std::string& m) { if (cb_.log) cb_.log(m); }

    Stats snapshot() {
        std::lock_guard<std::mutex> lk(mu_);
        return stats_;
    }

    // ------------------------------------------------------------------ ícono ----
    // Silueta de un mando dibujada con GDI (sin archivos .ico). El relleno cambia según el
    // modo, pero la forma es siempre la misma; con batería baja se le dibuja una raya debajo.
    HICON makeIcon(int mode, bool low) {
        int sz = GetSystemMetrics(SM_CXSMICON);
        if (sz <= 0) sz = 16;
        HDC screen = GetDC(nullptr);
        HDC dc = CreateCompatibleDC(screen);
        HBITMAP color = CreateCompatibleBitmap(screen, sz, sz);
        HBITMAP mask = CreateBitmap(sz, sz, 1, 1, nullptr);
        ReleaseDC(nullptr, screen);
        COLORREF fill = mode == 1 ? RGB(150, 90, 230) : mode == 2 ? RGB(60, 190, 80) : RGB(40, 120, 240);
        auto shape = [&](HDC d, HBRUSH body, HBRUSH dots, bool drawLow) {
            const double k = sz / 16.0;
            auto R = [&](double v) { return int(std::lround(v * k)); };
            HGDIOBJ oldPen = SelectObject(d, GetStockObject(NULL_PEN));
            HGDIOBJ oldBr = SelectObject(d, body);
            RoundRect(d, R(1), R(4), R(15) + 1, R(10) + 1, R(5), R(5));   // cuerpo
            Ellipse(d, R(0), R(6), R(6) + 1, R(14) + 1);                 // empuñadura izquierda
            Ellipse(d, R(10), R(6), R(16) + 1, R(14) + 1);               // empuñadura derecha
            if (dots) {
                SelectObject(d, dots);
                Ellipse(d, R(3), R(6), R(5) + 1, R(8) + 1);              // cruceta
                Ellipse(d, R(11), R(6), R(13) + 1, R(8) + 1);            // botones
            }
            if (drawLow) {
                SelectObject(d, body);
                Rectangle(d, R(2), R(15), R(14) + 1, R(16) + 1);         // batería baja
            }
            SelectObject(d, oldBr);
            SelectObject(d, oldPen);
        };
        // Máscara: negro = opaco, blanco = transparente
        HGDIOBJ old = SelectObject(dc, mask);
        PatBlt(dc, 0, 0, sz, sz, WHITENESS);
        shape(dc, (HBRUSH)GetStockObject(BLACK_BRUSH), nullptr, low);
        // Color: la figura sobre fondo negro
        SelectObject(dc, color);
        PatBlt(dc, 0, 0, sz, sz, BLACKNESS);
        HBRUSH body = CreateSolidBrush(fill);
        HBRUSH dots = CreateSolidBrush(RGB(255, 255, 255));
        shape(dc, body, dots, low);
        SelectObject(dc, old);
        DeleteObject(body);
        DeleteObject(dots);
        DeleteDC(dc);
        ICONINFO ii{};
        ii.fIcon = TRUE;
        ii.hbmMask = mask;
        ii.hbmColor = color;
        HICON icon = CreateIconIndirect(&ii);
        DeleteObject(mask);
        DeleteObject(color);
        return icon;
    }

    std::wstring tipText(const Stats& s) {
        std::string t = "ds5haptics - ";
        t += s.mode == 1 ? tr("PS4 mode") : s.mode == 2 ? tr("Xbox mode") : tr("PS5 mode");
        if (s.battery >= 0) {
            t += tr(" - battery ") + std::to_string(s.battery) + "%";
            if (s.full) t += tr(" (full)");
            else if (s.charging) t += tr(" (charging)");
            else if (s.lowWarn) t += tr(" (LOW)");
        }
        if (!s.btOk) t += tr(" - controller disconnected");
        std::wstring r = w(t);
        if (r.size() > 127) r.resize(127);
        return r;
    }

    void addIcon() {
        Stats s = snapshot();
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hidden_;
        nid.uID = 1;
        nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
        nid.uCallbackMessage = kTrayMsg;
        iconMode_ = s.mode;
        iconLow_ = s.lowWarn;
        if (icon_) DestroyIcon(icon_);
        icon_ = makeIcon(iconMode_, iconLow_);
        nid.hIcon = icon_;
        std::wstring tip = tipText(s);
        wcsncpy(nid.szTip, tip.c_str(), 127);
        lastTip_ = tip;
        Shell_NotifyIconW(NIM_ADD, &nid);
    }

    void refreshIcon() {
        Stats s = snapshot();
        std::wstring tip = tipText(s);
        bool iconChanged = s.mode != iconMode_ || s.lowWarn != iconLow_;
        if (!iconChanged && tip == lastTip_) return;
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hidden_;
        nid.uID = 1;
        nid.uFlags = NIF_TIP;
        if (iconChanged) {
            iconMode_ = s.mode;
            iconLow_ = s.lowWarn;
            HICON old = icon_;
            icon_ = makeIcon(iconMode_, iconLow_);
            nid.uFlags |= NIF_ICON;
            nid.hIcon = icon_;
            Shell_NotifyIconW(NIM_MODIFY, &nid);
            if (old) DestroyIcon(old);
            nid.uFlags = NIF_TIP;
        }
        wcsncpy(nid.szTip, tip.c_str(), 127);
        lastTip_ = tip;
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    }

    void removeIcon() {
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hidden_;
        nid.uID = 1;
        Shell_NotifyIconW(NIM_DELETE, &nid);
        if (icon_) { DestroyIcon(icon_); icon_ = nullptr; }
    }

    void showMenu() {
        HMENU m = CreatePopupMenu();
        std::wstring statsItem = trw(L"Show stats");
        if (!hotkeyLabel().empty()) statsItem += L"\t" + hotkeyLabel();
        AppendMenuW(m, MF_STRING | (overlayVisible_ ? MF_CHECKED : 0), kIdStats, statsItem.c_str());
        bool autoOn = cb_.autostartOn && cb_.autostartOn();
        AppendMenuW(m, MF_STRING | (autoOn ? MF_CHECKED : 0), kIdAutostart, trw(L"Start with Windows"));
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING, kIdExit, trw(L"Exit"));
        POINT p;
        GetCursorPos(&p);
        SetForegroundWindow(hidden_);   // si no, el menú no se cierra al hacer clic afuera
        UINT cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, p.x, p.y, 0, hidden_, nullptr);
        PostMessageW(hidden_, WM_NULL, 0, 0);
        DestroyMenu(m);
        if (cmd == kIdStats) toggleOverlay();
        else if (cmd == kIdAutostart && cb_.setAutostart) cb_.setAutostart(!autoOn);
        else if (cmd == kIdExit && cb_.exit) cb_.exit();
    }

    // -------------------------------------------------------------- estadísticas ----
    int px(int v) const { return MulDiv(v, dpi_, 96); }

    void toggleOverlay() {
        overlayVisible_ = !overlayVisible_;
        syncOverlay();
    }

    MenuView menuSnapshot() {
        std::lock_guard<std::mutex> lk(mu_);
        return menu_;
    }

    // El cuadro se ve si las estadísticas están activadas o si el menú de ajustes está abierto
    void syncOverlay() {
        if (!overlay_) return;
        const MenuView mv = menuSnapshot();
        const bool show = overlayVisible_ || mv.open;
        if (show) {
            // Mover la ventana solo cuando aparece o cambia de tamaño (no en cada tecla del menú)
            const int rows = mv.open ? int(mv.rows.size()) : -1;
            if (!overlayShown_ || rows != placedRows_) placeOverlay(rows);
            placedRows_ = rows;
            if (!overlayShown_) {
                ShowWindow(overlay_, SW_SHOWNOACTIVATE);
                SetTimer(overlay_, kTimerOverlay, 500, nullptr);
                overlayShown_ = true;
            }
            InvalidateRect(overlay_, nullptr, FALSE);
        } else if (overlayShown_) {
            KillTimer(overlay_, kTimerOverlay);
            ShowWindow(overlay_, SW_HIDE);
            overlayShown_ = false;
        }
    }

    // Arriba a la derecha del monitor donde está el juego (la ventana en primer plano).
    // menuRows < 0: tamaño de las estadísticas; si no, el del menú con esa cantidad de filas.
    void placeOverlay(int menuRows) {
        HMONITOR mon = MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(mon, &mi);
        const int width = menuRows < 0 ? px(340) : px(364);   // el menú lleva además los símbolos
        const int height = menuRows < 0 ? px(42) + lineH() * kLines + px(34)
                                        : px(66) + menuLineH() * menuRows + px(50);
        SetWindowPos(overlay_, HWND_TOPMOST, mi.rcMonitor.right - width - px(16), mi.rcMonitor.top + px(16),
                     width, height, SWP_NOACTIVATE);
    }

    static constexpr int kLines = 9;   // filas debajo del título
    int lineH() const { return px(21); }
    int menuLineH() const { return px(26); }

    static constexpr COLORREF kBg = RGB(18, 20, 26), kFg = RGB(240, 242, 246), kDim = RGB(150, 156, 168);

    void paintOverlay(HDC target, const RECT& rc) {
        Stats s = snapshot();
        const MenuView mv = menuSnapshot();
        HDC dc = CreateCompatibleDC(target);
        HBITMAP bmp = CreateCompatibleBitmap(target, rc.right, rc.bottom);
        HGDIOBJ oldBmp = SelectObject(dc, bmp);
        HBRUSH bgBr = CreateSolidBrush(kBg);
        FillRect(dc, &rc, bgBr);
        DeleteObject(bgBr);
        HPEN border = CreatePen(PS_SOLID, 1, RGB(70, 76, 90));
        HGDIOBJ oldPen = SelectObject(dc, border);
        HGDIOBJ oldBr = SelectObject(dc, GetStockObject(NULL_BRUSH));
        Rectangle(dc, 0, 0, rc.right, rc.bottom);
        SetBkMode(dc, TRANSPARENT);
        HGDIOBJ oldFont = SelectObject(dc, fontTitle_);

        if (mv.open) paintMenu(dc, rc, mv);
        else paintStats(dc, rc, s, border);

        SelectObject(dc, oldFont);
        SelectObject(dc, oldBr);
        SelectObject(dc, oldPen);
        DeleteObject(border);
        BitBlt(target, 0, 0, rc.right, rc.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, oldBmp);
        DeleteObject(bmp);
        DeleteDC(dc);
    }

    // Menú de ajustes: una fila por ajuste. La fila elegida se marca con ">" y con los
    // signos "<  >" alrededor del valor, además del fondo (nada depende solo del color).
    void paintMenu(HDC dc, const RECT& rc, const MenuView& mv) {
        const COLORREF fg = kFg, dim = kDim;
        const int x0 = px(14), xi = px(28), xl = px(52), xv = px(172);
        int y = px(12);
        SelectObject(dc, fontTitle_);
        SetTextColor(dc, fg);
        TextOutW(dc, x0, y, L"ds5haptics", 10);
        const wchar_t* badge = trw(L"SETTINGS");
        SIZE bs;
        SelectObject(dc, fontBold_);
        GetTextExtentPoint32W(dc, badge, int(wcslen(badge)), &bs);
        TextOutW(dc, rc.right - x0 - bs.cx, y + px(3), badge, int(wcslen(badge)));
        y += px(28);

        SelectObject(dc, fontSmall_);
        SetTextColor(dc, dim);
        {
            std::wstring sc = w(mv.scope);
            RECT r{x0, y, rc.right - x0, y + px(18)};
            DrawTextW(dc, sc.c_str(), int(sc.size()), &r, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        }
        y += px(26);

        HBRUSH selBr = CreateSolidBrush(RGB(44, 70, 124));
        HBRUSH fgBr = CreateSolidBrush(fg);
        HBRUSH dimBr = CreateSolidBrush(RGB(70, 76, 90));
        const int lh = menuLineH();
        for (const MenuRow& row : mv.rows) {
            if (row.selected) {
                RECT sel{px(6), y - px(3), rc.right - px(6), y + lh - px(5)};
                FillRect(dc, &sel, selBr);
                SelectObject(dc, fontBold_);
                SetTextColor(dc, fg);
                TextOutW(dc, x0, y, L">", 1);
            } else {
                SelectObject(dc, fontNormal_);
                SetTextColor(dc, dim);
            }
            if (row.icon && fontIcon_) {
                HGDIOBJ textFont = SelectObject(dc, fontIcon_);
                RECT ir{xi, y, xl - px(4), y + lh - px(8)};
                DrawTextW(dc, &row.icon, 1, &ir, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
                SelectObject(dc, textFont);
            }
            std::wstring lab = w(row.label);
            RECT lr{xl, y, xv - px(6), y + lh};
            DrawTextW(dc, lab.c_str(), int(lab.size()), &lr, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            int xt = xv;
            if (row.bar >= 0) {
                const int mw = px(64), mh = px(8), my = y + px(6);
                RECT back{xv, my, xv + mw, my + mh};
                FillRect(dc, &back, dimBr);
                RECT lvl{xv, my, xv + int(mw * std::max(0.0f, std::min(1.0f, row.bar))), my + mh};
                FillRect(dc, &lvl, fgBr);
                xt = xv + mw + px(10);
            }
            SetTextColor(dc, fg);
            std::wstring val = w(row.value);
            if (row.selected) val = L"<  " + val + L"  >";
            RECT vr{xt, y, rc.right - x0, y + lh};
            DrawTextW(dc, val.c_str(), int(val.size()), &vr, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            y += lh;
        }
        DeleteObject(selBr);
        DeleteObject(fgBr);
        DeleteObject(dimBr);

        SelectObject(dc, fontSmall_);
        SetTextColor(dc, dim);
        std::wstring h1 = w(mv.hint1), h2 = w(mv.hint2);
        TextOutW(dc, x0, rc.bottom - px(40), h1.c_str(), int(h1.size()));
        TextOutW(dc, x0, rc.bottom - px(22), h2.c_str(), int(h2.size()));
    }

    void paintStats(HDC dc, const RECT& rc, const Stats& s, HPEN border) {
        const COLORREF fg = kFg, dim = kDim;
        const int x0 = px(14);
        // La columna de valores empieza después de la etiqueta más ancha (en algunos idiomas
        // las etiquetas son bastante más largas que en inglés)
        int x1 = px(110);
        {
            HGDIOBJ oldF = SelectObject(dc, fontNormal_);
            const wchar_t* labels[] = {trw(L"Battery"), trw(L"Game"), trw(L"Controller"), L"Windows", trw(L"Haptics"),
                                       trw(L"Triggers"), trw(L"Speaker"), trw(L"Latency"), trw(L"Saver")};
            for (const wchar_t* l : labels) {
                SIZE sz{};
                if (GetTextExtentPoint32W(dc, l, int(wcslen(l)), &sz)) x1 = std::max(x1, x0 + int(sz.cx) + px(12));
            }
            x1 = std::min(x1, px(160));
            SelectObject(dc, oldF);
        }
        int y = px(12);
        SelectObject(dc, fontTitle_);
        SetTextColor(dc, fg);
        TextOutW(dc, x0, y, L"ds5haptics", 10);
        std::wstring badge = s.mode == 1 ? trw(L"PS4 MODE") : s.mode == 2 ? trw(L"XBOX MODE")
                                                                    : trw(L"PS5 MODE");
        SIZE bs;
        SelectObject(dc, fontBold_);
        GetTextExtentPoint32W(dc, badge.c_str(), int(badge.size()), &bs);
        TextOutW(dc, rc.right - x0 - bs.cx, y + px(3), badge.c_str(), int(badge.size()));
        y += px(30);

        auto row = [&](const wchar_t* label, const std::wstring& value, int indent = 0) {
            SelectObject(dc, fontNormal_);
            SetTextColor(dc, dim);
            TextOutW(dc, x0, y, label, int(wcslen(label)));
            SetTextColor(dc, fg);
            RECT r{x1 + indent, y, rc.right - x0, y + lineH()};
            DrawTextW(dc, value.c_str(), int(value.size()), &r, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            y += lineH();
        };

        // Batería: dibujo + texto
        {
            const int bw = px(34), bh = px(14), by = y + px(3);
            HPEN pen = CreatePen(PS_SOLID, px(1) < 1 ? 1 : px(1), fg);
            SelectObject(dc, pen);
            SelectObject(dc, GetStockObject(NULL_BRUSH));
            Rectangle(dc, x1, by, x1 + bw, by + bh);
            HBRUSH fgBr = CreateSolidBrush(fg);
            RECT tip{x1 + bw, by + bh / 4, x1 + bw + px(3), by + bh - bh / 4};
            FillRect(dc, &tip, fgBr);
            if (s.battery >= 0) {
                int fillW = (bw - px(4)) * std::max(0, std::min(100, s.battery)) / 100;
                RECT f{x1 + px(2), by + px(2), x1 + px(2) + std::max(fillW, px(2)), by + bh - px(2)};
                FillRect(dc, &f, fgBr);
            }
            DeleteObject(fgBr);
            SelectObject(dc, border);
            DeleteObject(pen);
            std::string t = s.battery < 0 ? std::string(tr("unknown")) : std::to_string(s.battery) + "%";
            if (s.full) t += tr("  fully charged");
            else if (s.charging) t += tr("  charging");
            else if (s.lowWarn) t += tr("  LOW BATTERY");
            SelectObject(dc, fontNormal_);
            SetTextColor(dc, dim);
            const wchar_t* lb = trw(L"Battery");
            TextOutW(dc, x0, y, lb, int(wcslen(lb)));
            SetTextColor(dc, fg);
            if (s.lowWarn) SelectObject(dc, fontBold_);
            std::wstring wt = w(t);
            TextOutW(dc, x1 + bw + px(10), y, wt.c_str(), int(wt.size()));
            y += lineH();
        }

        std::string game = s.game.empty() ? std::string(tr("none")) : s.game;
        if (!s.profile.empty()) game += "  [" + s.profile + "]";
        row(trw(L"Game"), w(game));
        row(trw(L"Controller"), w(s.btOk ? "Bluetooth ok, " + std::to_string(int(s.inputHz + 0.5)) + " Hz"
                                                   : std::string(tr("Bluetooth DISCONNECTED"))));
        row(L"Windows", w(s.winState));

        if (s.mode != 0) {
            row(trw(L"Haptics"), trw(L"not available (classic rumble only)"));
            if (s.dsxMod) row(trw(L"Triggers"), w(std::string(tr("DSX mod: ")) + "L2 " + trigName(s.trigL) + ", R2 " + trigName(s.trigR)));
            else row(trw(L"Triggers"), w(trc("plural", "not available in this mode")));
            row(trw(L"Speaker"), trw(L"not available in this mode"));
            row(trw(L"Latency"), L"-");
        } else {
            // Háptica con barra de nivel
            {
                std::string h = s.hapticState;
                if (s.hapticGain != 1.0f) { char b[24]; std::snprintf(b, sizeof(b), "  x%.1f", s.hapticGain); h += b; }
                SelectObject(dc, fontNormal_);
                SetTextColor(dc, dim);
                const wchar_t* lh = trw(L"Haptics");
                TextOutW(dc, x0, y, lh, int(wcslen(lh)));
                const int mw = px(60), mh = px(8), my = y + px(6);
                HBRUSH fgBr = CreateSolidBrush(fg);
                HBRUSH dimBr = CreateSolidBrush(RGB(60, 64, 76));
                RECT back{x1, my, x1 + mw, my + mh};
                FillRect(dc, &back, dimBr);
                RECT lvl{x1, my, x1 + int(mw * std::max(0.0f, std::min(1.0f, s.hapticLevel))), my + mh};
                FillRect(dc, &lvl, fgBr);
                DeleteObject(fgBr);
                DeleteObject(dimBr);
                SetTextColor(dc, fg);
                std::wstring wh = w(h);
                RECT r{x1 + mw + px(10), y, rc.right - x0, y + lineH()};
                DrawTextW(dc, wh.c_str(), int(wh.size()), &r, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
                y += lineH();
            }
            std::string trg = s.trigL < 0 && s.trigR < 0 ? std::string(tr("not used by the game"))
                              : (s.dsxMod ? std::string(tr("DSX mod: ")) : std::string()) +
                                    "L2 " + trigName(s.trigL) + ", R2 " + trigName(s.trigR);
            row(trw(L"Triggers"), w(trg));
            std::string sp;
            if (!s.speakerEnabled) sp = tr("off");
            else {
                sp = s.speakerStreaming ? tr("on") : tr("no audio");
                if (s.gameVolume >= 0)
                    sp += tr(", volume ") + std::to_string(s.volumeForced ? 100 : s.gameVolume) + "%" +
                          (s.volumeForced ? tr(" (forced)") : "");
                if (s.speakerGain != 1.0f) { char b[24]; std::snprintf(b, sizeof(b), ", x%.2g", s.speakerGain); sp += b; }
            }
            row(trw(L"Speaker"), w(sp));
            std::string lat;
            if (s.ownLatencyMs >= 0) {
                char b[96];
                std::snprintf(b, sizeof(b), tr("~%.0f ms added"), s.ownLatencyMs);
                lat = b;
                if (s.writeMs >= 0) { std::snprintf(b, sizeof(b), tr(", send %.1f ms"), s.writeMs); lat += b; }
                if (s.gaps) lat += tr(", gaps ") + std::to_string(s.gaps);
            } else {
                lat = tr("no haptics right now");
            }
            row(trw(L"Latency"), w(lat));
        }
        row(trw(L"Saver"),
            s.saverOn ? w(std::to_string(s.savedPct) + tr("% of sends skipped (silence)"))
                      : trw(L"off (battery_saver = no)"));

        SelectObject(dc, fontSmall_);
        SetTextColor(dc, dim);
        std::wstring hk = hotkeyLabel();
        std::wstring footS = std::wstring(trw(L"Mic button")) + (hk.empty() ? L"" : L" / " + hk) +
                             trw(L" to hide");
        if (s.menuHint) footS += trw(L" · hold it: settings");
        const wchar_t* foot = footS.c_str();
        TextOutW(dc, x0, rc.bottom - px(22), foot, int(wcslen(foot)));
    }

    void makeFonts() {
        auto font = [&](int pt, int weight) {
            return CreateFontW(-MulDiv(pt, dpi_, 72), 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        };
        fontTitle_ = font(12, FW_SEMIBOLD);
        fontBold_ = font(10, FW_BOLD);
        fontNormal_ = font(10, FW_NORMAL);
        fontSmall_ = font(8, FW_NORMAL);
        // Símbolos del menú de ajustes: la fuente de íconos de Windows 10 y 11
        fontIcon_ = CreateFontW(-MulDiv(10, dpi_, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe MDL2 Assets");
    }
    void deleteFonts() {
        for (HFONT* f : {&fontTitle_, &fontBold_, &fontNormal_, &fontSmall_, &fontIcon_})
            if (*f) { DeleteObject(*f); *f = nullptr; }
    }

    std::wstring hotkeyLabel() {
        std::lock_guard<std::mutex> lk(mu_);
        return hkLabel_;
    }

    void registerHotkey(HWND h) {
        unsigned mods, vk;
        std::wstring lab;
        {
            std::lock_guard<std::mutex> lk(mu_);
            mods = hkMods_;
            vk = hkVk_;
            lab = hkLabel_;
        }
        UnregisterHotKey(h, kHotkey);
        if (!vk) return;
        if (!RegisterHotKey(h, kHotkey, mods | MOD_NOREPEAT, vk)) {
            std::string l8;
            int n = WideCharToMultiByte(CP_UTF8, 0, lab.c_str(), -1, nullptr, 0, nullptr, nullptr);
            if (n > 1) { l8.resize(size_t(n - 1)); WideCharToMultiByte(CP_UTF8, 0, lab.c_str(), -1, &l8[0], n, nullptr, nullptr); }
            log(l8 + tr(": could not register the shortcut (another program uses it). Open the stats with the mic button or by clicking the icon."));
        }
    }

    // ------------------------------------------------------------ ventanas ----
    static LRESULT CALLBACK hiddenProc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
        Tray* t = reinterpret_cast<Tray*>(GetWindowLongPtrW(h, GWLP_USERDATA));
        if (!t) return DefWindowProcW(h, m, wp, lp);
        if (m == t->taskbarCreated_ && m != 0) { t->addIcon(); return 0; }   // se reinició el Explorador
        switch (m) {
        case kTrayMsg:
            if (LOWORD(lp) == WM_LBUTTONUP) t->toggleOverlay();
            else if (LOWORD(lp) == WM_RBUTTONUP || LOWORD(lp) == WM_CONTEXTMENU) t->showMenu();
            return 0;
        case WM_HOTKEY:
            if (wp == kHotkey) t->toggleOverlay();
            return 0;
        case kToggleMsg:
            t->toggleOverlay();
            return 0;
        case kRehotkeyMsg:
            t->registerHotkey(h);
            return 0;
        case kMenuMsg:
            t->syncOverlay();
            return 0;
        case WM_TIMER:
            if (wp == kTimerTip) t->refreshIcon();
            return 0;
        case WM_CLOSE:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(h, m, wp, lp);
    }

    static LRESULT CALLBACK overlayProc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
        Tray* t = reinterpret_cast<Tray*>(GetWindowLongPtrW(h, GWLP_USERDATA));
        switch (m) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            if (t) t->paintOverlay(dc, rc);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER:
            if (t && wp == kTimerOverlay) {
                // Algunos juegos se ponen encima: volver a quedar arriba, sin tomar el foco
                SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        }
        return DefWindowProcW(h, m, wp, lp);
    }

    void run() {
        SetProcessDPIAware();
        HDC screen = GetDC(nullptr);
        dpi_ = GetDeviceCaps(screen, LOGPIXELSY);
        ReleaseDC(nullptr, screen);
        if (dpi_ <= 0) dpi_ = 96;
        makeFonts();
        HINSTANCE inst = GetModuleHandleW(nullptr);
        taskbarCreated_ = RegisterWindowMessageW(L"TaskbarCreated");

        WNDCLASSW wc{};
        wc.lpfnWndProc = hiddenProc;
        wc.hInstance = inst;
        wc.lpszClassName = L"ds5haptics-tray";
        RegisterClassW(&wc);
        WNDCLASSW oc{};
        oc.lpfnWndProc = overlayProc;
        oc.hInstance = inst;
        oc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        oc.lpszClassName = L"ds5haptics-stats";
        RegisterClassW(&oc);

        HWND hidden = CreateWindowExW(0, wc.lpszClassName, L"ds5haptics", WS_POPUP, 0, 0, 0, 0,
                                      nullptr, nullptr, inst, nullptr);
        overlay_ = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
                                   oc.lpszClassName, L"ds5haptics", WS_POPUP, 0, 0, 10, 10,
                                   nullptr, nullptr, inst, nullptr);
        if (!hidden || !overlay_) {
            log(tr("Could not create the tray icon."));
            deleteFonts();
            return;
        }
        SetWindowLongPtrW(hidden, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
        SetWindowLongPtrW(overlay_, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
        SetLayeredWindowAttributes(overlay_, 0, 215, LWA_ALPHA);   // semitransparente
        hidden_ = hidden;

        addIcon();
        SetTimer(hidden, kTimerTip, 2000, nullptr);
        registerHotkey(hidden);

        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        UnregisterHotKey(hidden, kHotkey);
        removeIcon();
        if (overlay_) { DestroyWindow(overlay_); overlay_ = nullptr; }
        hidden_ = nullptr;
        deleteFonts();
    }

    Callbacks cb_;
    std::thread thread_;
    std::mutex mu_;
    Stats stats_;
    unsigned hkMods_ = 0, hkVk_ = 0;   // sin atajo por defecto
    std::wstring hkLabel_;
    std::atomic<HWND> hidden_{nullptr};
    HWND overlay_ = nullptr;
    HICON icon_ = nullptr;
    int iconMode_ = -1;
    bool iconLow_ = false;
    std::wstring lastTip_;
    bool overlayVisible_ = false;   // las estadísticas están activadas
    bool overlayShown_ = false;     // la ventana se está mostrando (estadísticas o menú)
    int placedRows_ = -1;
    MenuView menu_;
    UINT taskbarCreated_ = 0;
    int dpi_ = 96;
    HFONT fontTitle_ = nullptr, fontBold_ = nullptr, fontNormal_ = nullptr, fontSmall_ = nullptr, fontIcon_ = nullptr;
};

}  // namespace ds5ui
