// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
//
// settings_menu.h — Menú de ajustes dentro del cuadro de estadísticas, manejado con el mando.
// Portable (sin Windows), para poder probarlo en tests/test_menu.cpp.
//
//   - Botón de micrófono: toque corto = estadísticas; mantenerlo ~0,7 s = menú de ajustes.
//   - Con el menú abierto: cruceta arriba/abajo elige, izquierda/derecha cambia, círculo o el
//     botón de micrófono guarda y cierra. Mientras tanto el juego no recibe nada del mando.
//   - Los cambios se guardan en ds5haptics.ini: en el perfil del juego abierto (háptica,
//     parlante, modo, sensibilidad) o en [general] (lo demás, o todo si no hay juego).
//
// Tres piezas:
//   iniSetValue()   cambia una clave de ds5haptics.ini sin tocar comentarios ni otras secciones
//   SettingsMenu    el estado del menú (qué fila, qué valores, qué hay que guardar)
//   MenuInput       gestos del mando: micrófono corto/largo, cruceta, y qué ve el juego
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "i18n.h"
#include "profiles.h"

namespace ds5 {

// ------------------------------------------------------------ escribir el .ini ----

// Nombres de una clave: en español, en inglés y una variante con acento (o nullptr).
struct IniKeyNames { const char* es; const char* en; const char* alt; };

// El .ini puede estar en español o en inglés: las claves nuevas se escriben en el mismo idioma.
inline bool iniLooksEnglish(const std::string& text) {
    const std::string low = ProfileSet::lower(text);
    if (low.find("low_battery") != std::string::npos) return true;
    if (low.find("bateria_baja") != std::string::npos) return false;
    return !isSpanish();
}

// Devuelve el texto del .ini con 'clave = valor' en la sección pedida ("general" o el nombre
// de un perfil). ProfileSet::parse une las secciones repetidas y el último valor gana: por eso
// se cambia la ÚLTIMA aparición de la clave; si no está, se agrega al final del último bloque
// de esa sección; si la sección no existe, se crea al final del archivo.
// Los comentarios, las líneas en blanco y las demás secciones quedan como estaban.
inline std::string iniSetValue(const std::string& text, const std::string& sectionIn, const IniKeyNames& key,
                               const std::string& value, bool english) {
    std::string section = ProfileSet::lower(ProfileSet::trim(sectionIn));
    if (section.empty()) section = "general";
    const std::string eol = text.find("\r\n") != std::string::npos || text.empty() ? "\r\n" : "\n";

    std::vector<std::string> lines;
    for (size_t pos = 0; pos <= text.size();) {
        size_t nl = text.find('\n', pos);
        size_t end = nl == std::string::npos ? text.size() : nl;
        std::string line = text.substr(pos, end - pos);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
        pos = nl == std::string::npos ? text.size() + 1 : nl + 1;
    }

    auto isKey = [&](const std::string& k) {
        return k == key.es || k == key.en || (key.alt && k == key.alt);
    };
    int lastKey = -1, lastContent = -1;   // índices de línea dentro de la sección pedida
    bool inTarget = section == "general";  // antes de la primera sección, todo es [general]
    for (size_t i = 0; i < lines.size(); ++i) {
        std::string s = lines[i];
        if (i == 0 && s.size() >= 3 && (unsigned char)s[0] == 0xEF) s = s.substr(3);   // BOM
        size_t hash = s.find_first_of("#;");
        if (hash != std::string::npos) s = s.substr(0, hash);
        s = ProfileSet::trim(s);
        if (s.empty()) continue;
        if (s.front() == '[' && s.back() == ']') {
            inTarget = ProfileSet::lower(ProfileSet::trim(s.substr(1, s.size() - 2))) == section;
            if (inTarget) lastContent = int(i);
            continue;
        }
        if (!inTarget) continue;
        size_t eq = s.find('=');
        if (eq == std::string::npos) continue;
        lastContent = int(i);
        if (isKey(ProfileSet::lower(ProfileSet::trim(s.substr(0, eq))))) lastKey = int(i);
    }

    if (lastKey >= 0) {
        // Misma línea, mismo nombre de clave; se conserva el comentario que tuviera al final
        std::string& raw = lines[size_t(lastKey)];
        size_t eq = raw.find('=');
        size_t hash = raw.find_first_of("#;", eq);
        std::string comment = hash == std::string::npos ? "" : "  " + raw.substr(hash);
        raw = raw.substr(0, eq + 1) + " " + value + comment;
    } else {
        const std::string line = std::string(english ? key.en : key.es) + " = " + value;
        if (lastContent >= 0) {
            lines.insert(lines.begin() + lastContent + 1, line);
        } else {
            while (!lines.empty() && ProfileSet::trim(lines.back()).empty()) lines.pop_back();
            if (!lines.empty()) lines.push_back("");
            lines.push_back(english ? "# Set from the controller settings menu" : "# Elegido en el menu de ajustes del mando");
            lines.push_back("[" + section + "]");
            lines.push_back(line);
            lines.push_back("");
        }
    }

    std::string out;
    for (size_t i = 0; i < lines.size(); ++i) {
        out += lines[i];
        if (i + 1 < lines.size()) out += eol;
    }
    return out;
}

// ------------------------------------------------------------------ el menú ----

enum MenuItem {
    kItemHaptics = 0,    // por juego
    kItemSpeaker,        // por juego
    kItemMode,           // por juego; se aplica al cerrar el menú
    kItemLight,          // solo [general]
    kItemScreenLight,    // solo [general]
    kItemSensitivity,    // por juego; solo en modo ps4/xbox
    kItemVoice,          // solo [general]
    kItemVoiceVolume,    // solo [general]; solo con los sonidos de aviso encendidos
    kItemLanguage,       // solo [general]; no se ofrece si el idioma se fijó con --lang
    kItemCount
};

inline const IniKeyNames& menuKeyNames(int item) {
    static const IniKeyNames names[kItemCount] = {
        {"haptica", "haptics", "h\xc3\xa1ptica"},
        {"parlante", "speaker", nullptr},
        {"modo", "mode", nullptr},
        {"brillo_luz", "light_brightness", nullptr},
        {"luz_pantalla", "screen_light", nullptr},
        {"sensibilidad", "sensitivity", nullptr},
        {"voz", "voice", nullptr},
        {"volumen_voz", "voice_volume", nullptr},
        {"idioma", "language", nullptr},
    };
    return names[std::clamp(item, 0, int(kItemCount) - 1)];
}

inline bool menuItemPerGame(int item) {
    return item == kItemHaptics || item == kItemSpeaker || item == kItemMode || item == kItemSensitivity;
}

struct MenuValues {
    float haptics = 1.0f;
    float speaker = 1.0f;
    int mode = kModePs5;
    int light = 100;
    bool screenLight = false;
    int sensitivity = 5;
    bool voice = true;
    int voiceVolume = 2;
    int language = -1;        // -1 = auto (el de Windows); si no, un ds5::Lang
};

// Lo que el menú necesita saber al abrirse (lo arma el bucle principal).
struct MenuContext {
    std::string section;      // perfil del juego abierto; vacío = no hay juego ([general])
    MenuValues values;
    bool modeLocked = false;  // el modo se fijó por línea de comandos: no se ofrece
    bool langLocked = false;  // lo mismo con el idioma (--lang)
    int autoLang = kLangEn;   // el idioma de Windows: lo que significa "auto"
};

enum class MenuNav { None, Up, Down, Left, Right, Close };

// Un cambio para guardar en el .ini ('section' vacío = [general]; 'value' sin idioma: los
// sí/no van como "1"/"0" y el que escribe elige si/no o yes/no).
struct MenuChange {
    int item = 0;
    std::string section;
    std::string value;
    bool isBool = false;
};

class SettingsMenu {
public:
    static constexpr uint32_t kTimeoutMs = 10000;   // sin tocar nada: se cierra solo

    bool open() const { return open_; }
    const MenuValues& values() const { return cur_; }
    const MenuContext& context() const { return ctx_; }

    void openWith(const MenuContext& c, uint32_t nowMs) {
        ctx_ = c;
        orig_ = cur_ = c.values;
        sel_ = 0;
        open_ = true;
        lastMs_ = nowMs;
    }

    std::vector<int> visibleItems() const {
        std::vector<int> v{kItemHaptics, kItemSpeaker};
        if (!ctx_.modeLocked) v.push_back(kItemMode);
        v.push_back(kItemLight);
        v.push_back(kItemScreenLight);
        if (cur_.mode != kModePs5) v.push_back(kItemSensitivity);   // solo afecta a la háptica simulada
        v.push_back(kItemVoice);
        if (cur_.voice) v.push_back(kItemVoiceVolume);
        if (!ctx_.langLocked) v.push_back(kItemLanguage);
        return v;
    }

    int selectedItem() const {
        const std::vector<int> v = visibleItems();
        return v[std::min(size_t(sel_), v.size() - 1)];
    }

    bool timedOut(uint32_t nowMs) const { return open_ && nowMs - lastMs_ >= kTimeoutMs; }

    // Devuelve el ítem cuyo valor cambió (para aplicarlo en vivo), o -1.
    int nav(MenuNav n, uint32_t nowMs) {
        if (!open_ || n == MenuNav::None || n == MenuNav::Close) return -1;
        lastMs_ = nowMs;
        const std::vector<int> v = visibleItems();
        const int count = int(v.size());
        sel_ = std::min(sel_, count - 1);
        if (n == MenuNav::Up) { sel_ = (sel_ + count - 1) % count; return -1; }
        if (n == MenuNav::Down) { sel_ = (sel_ + 1) % count; return -1; }
        const bool up = n == MenuNav::Right;
        const int item = v[size_t(sel_)];
        const MenuValues before = cur_;
        switch (item) {
        case kItemHaptics: cur_.haptics = step(cur_.haptics, 0.5f, 0.0f, 5.0f, up); break;
        case kItemSpeaker: cur_.speaker = ladderStep(cur_.speaker, up); break;
        case kItemMode: {
            // ps5 -> ps4 -> xbox -> ps5 (y al revés)
            static const int order[3] = {kModePs5, kModePs4, kModeXbox};
            int at = cur_.mode == kModePs4 ? 1 : cur_.mode == kModeXbox ? 2 : 0;
            cur_.mode = order[(at + (up ? 1 : 2)) % 3];
            break;
        }
        case kItemLight: cur_.light = int(std::lround(step(float(cur_.light), 10.0f, 0.0f, 100.0f, up))); break;
        case kItemScreenLight: cur_.screenLight = !cur_.screenLight; break;
        case kItemSensitivity: cur_.sensitivity = int(std::lround(step(float(cur_.sensitivity), 1.0f, 1.0f, 10.0f, up))); break;
        case kItemVoice: cur_.voice = !cur_.voice; break;
        case kItemVoiceVolume: cur_.voiceVolume = int(std::lround(step(float(cur_.voiceVolume), 1.0f, 1.0f, 10.0f, up))); break;
        case kItemLanguage: {
            // auto -> inglés -> ... -> el último -> auto (y al revés)
            const int n = int(kLangCount) + 1;
            const int at = std::clamp(cur_.language, -1, int(kLangCount) - 1) + 1;
            cur_.language = (at + (up ? 1 : n - 1)) % n - 1;
            break;
        }
        }
        return changed(item, before, cur_) ? item : -1;
    }

    // Cierra el menú y devuelve lo que hay que guardar. El modo "desenchufa" el mando virtual:
    // solo se guarda si lo cerró el jugador (byUser), no si se cerró solo por tiempo.
    std::vector<MenuChange> close(bool byUser) {
        std::vector<MenuChange> out;
        if (!open_) return out;
        open_ = false;
        for (int item = 0; item < kItemCount; ++item) {
            if (!changed(item, orig_, cur_)) continue;
            if (item == kItemMode && (!byUser || ctx_.modeLocked)) continue;
            if (item == kItemLanguage && ctx_.langLocked) continue;
            MenuChange c;
            c.item = item;
            c.section = menuItemPerGame(item) ? ctx_.section : std::string();
            switch (item) {
            case kItemHaptics: c.value = gainText(cur_.haptics); break;
            case kItemSpeaker: c.value = gainText(cur_.speaker); break;
            case kItemMode: c.value = padModeName(cur_.mode); break;
            case kItemLight: c.value = std::to_string(cur_.light); break;
            case kItemScreenLight: c.value = cur_.screenLight ? "1" : "0"; c.isBool = true; break;
            case kItemSensitivity: c.value = std::to_string(cur_.sensitivity); break;
            case kItemVoice: c.value = cur_.voice ? "1" : "0"; c.isBool = true; break;
            case kItemVoiceVolume: c.value = std::to_string(cur_.voiceVolume); break;
            case kItemLanguage: c.value = cur_.language < 0 ? "auto" : langInfo(cur_.language).code; break;
            }
            out.push_back(c);
        }
        return out;
    }

    // ---- textos para dibujar (UTF-8) ----
    std::string label(int item) const {
        const char* t = "";
        switch (item) {
        case kItemHaptics: t = tr("Haptics"); break;
        case kItemSpeaker: t = tr("Speaker"); break;
        case kItemMode: t = tr("Mode"); break;
        case kItemLight: t = tr("Light bar"); break;
        case kItemScreenLight: t = tr("Screen light"); break;
        case kItemSensitivity: t = tr("Sensitivity"); break;
        case kItemVoice: t = tr("Notice sounds"); break;
        case kItemVoiceVolume: t = tr("Notice volume"); break;
        case kItemLanguage: t = tr("Language"); break;
        }
        std::string s = t;
        // Con un juego abierto, lo que vale para todos los juegos se marca con un asterisco
        if (!ctx_.section.empty() && !menuItemPerGame(item)) s += " *";
        return s;
    }

    std::string valueText(int item) const {
        switch (item) {
        case kItemHaptics: return "x" + gainText(cur_.haptics);
        case kItemSpeaker: return "x" + gainText(cur_.speaker);
        case kItemMode: {
            std::string m = cur_.mode == kModePs4 ? "PS4" : cur_.mode == kModeXbox ? "Xbox" : "PS5";
            if (cur_.mode != orig_.mode) m += tr(" (on close)");
            return m;
        }
        case kItemLight: return cur_.light <= 0 ? std::string(trc("light", "off")) : std::to_string(cur_.light) + "%";
        case kItemScreenLight: return cur_.screenLight ? tr("yes") : tr("no");
        case kItemSensitivity: return std::to_string(cur_.sensitivity);
        case kItemVoice: return cur_.voice ? tr("yes") : tr("no");
        case kItemVoiceVolume: return std::to_string(cur_.voiceVolume);
        case kItemLanguage:   // cada idioma con su propio nombre; "auto" dice cuál es
            if (cur_.language >= 0) return langInfo(cur_.language).name;
            return std::string(tr("auto")) + " (" + langInfo(ctx_.autoLang).name + ")";
        }
        return {};
    }

    // 0..1 para dibujar una barra; -1 si el ítem no es una cantidad
    float fraction(int item) const {
        switch (item) {
        case kItemHaptics: return std::clamp(cur_.haptics / 5.0f, 0.0f, 1.0f);
        case kItemSpeaker: return ladderFraction(cur_.speaker);
        case kItemLight: return std::clamp(cur_.light / 100.0f, 0.0f, 1.0f);
        case kItemSensitivity: return std::clamp((cur_.sensitivity - 1) / 9.0f, 0.0f, 1.0f);
        case kItemVoiceVolume: return std::clamp((cur_.voiceVolume - 1) / 9.0f, 0.0f, 1.0f);
        }
        return -1.0f;
    }

    // El idioma en que quedan los mensajes con lo elegido ahora
    int effectiveLanguage() const { return cur_.language >= 0 ? cur_.language : ctx_.autoLang; }

    std::string scopeText() const {
        if (ctx_.section.empty()) return tr("Saves to [general] (all games)");
        return std::string(tr("Saves to [")) + ctx_.section + tr("]   * = all games");
    }

    // "1.5", "2" (sin ceros de más, con punto)
    static std::string gainText(float g) {
        char b[24];
        std::snprintf(b, sizeof(b), "%.2f", double(g));
        std::string s = b;
        while (!s.empty() && s.back() == '0') s.pop_back();
        if (!s.empty() && s.back() == '.') s.pop_back();
        return s;
    }

    // Escalones del parlante: por debajo de x1 van finitos (cada uno ~3 a 4 dB), para poder
    // dejarlo bien bajito; de x1 para arriba, de a 1 como siempre.
    static const std::vector<float>& speakerLadder() {
        static const std::vector<float> l{0.0f, 0.03f, 0.05f, 0.07f, 0.1f, 0.15f, 0.25f, 0.35f, 0.5f, 0.75f,
                                          1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f};
        return l;
    }

private:
    // Siguiente escalón hacia arriba o abajo (un valor intermedio, como 0.4, cae en la escalera)
    static float ladderStep(float v, bool up) {
        const std::vector<float>& l = speakerLadder();
        if (up) {
            for (float x : l) if (x > v + 1e-4f) return x;
            return l.back();
        }
        for (size_t i = l.size(); i-- > 0;) if (l[i] < v - 1e-4f) return l[i];
        return l.front();
    }

    // Posición en la escalera, de 0 a 1 (para la barra)
    static float ladderFraction(float v) {
        const std::vector<float>& l = speakerLadder();
        size_t at = 0;
        for (size_t i = 0; i < l.size(); ++i) if (l[i] <= v + 1e-4f) at = i;
        return float(at) / float(l.size() - 1);
    }

    // Sube o baja al siguiente múltiplo de 'st' (un valor fuera de la grilla, como 1.3, cae en ella)
    static float step(float v, float st, float lo, float hi, bool up) {
        const float k = v / st;
        const float n = up ? std::floor(k + 1e-4f) + 1.0f : std::ceil(k - 1e-4f) - 1.0f;
        return std::clamp(n * st, lo, hi);
    }

    static bool changed(int item, const MenuValues& a, const MenuValues& b) {
        switch (item) {
        case kItemHaptics: return std::fabs(a.haptics - b.haptics) > 1e-3f;
        case kItemSpeaker: return std::fabs(a.speaker - b.speaker) > 1e-3f;
        case kItemMode: return a.mode != b.mode;
        case kItemLight: return a.light != b.light;
        case kItemScreenLight: return a.screenLight != b.screenLight;
        case kItemSensitivity: return a.sensitivity != b.sensitivity;
        case kItemVoice: return a.voice != b.voice;
        case kItemVoiceVolume: return a.voiceVolume != b.voiceVolume;
        case kItemLanguage: return a.language != b.language;
        }
        return false;
    }

    MenuContext ctx_;
    MenuValues orig_, cur_;
    int sel_ = 0;
    bool open_ = false;
    uint32_t lastMs_ = 0;
};

// Aplica al texto del .ini los cambios que devolvió SettingsMenu::close().
inline std::string iniApplyMenuChanges(std::string text, const std::vector<MenuChange>& changes) {
    const bool english = iniLooksEnglish(text);
    for (const auto& c : changes) {
        std::string v = c.value;
        if (c.isBool) v = c.value == "1" ? (english ? "yes" : "si") : "no";
        text = iniSetValue(text, c.section, menuKeyNames(c.item), v, english);
    }
    return text;
}

// ------------------------------------------------------- gestos del mando ----
// Trabaja sobre el reporte de entrada en formato USB (0x01, 64 bytes) y lo MODIFICA: es lo que
// va a ver el juego.
//   byte 8: cruceta (4 bits bajos: 0 arriba, 2 derecha, 4 abajo, 6 izquierda, 8 suelta) y
//           cuadrado/cruz/círculo/triángulo (bits 4..7);  byte 9: L1 R1 L2 R2 Create Options L3 R3;
//   byte 10: PS (bit 0), panel táctil (bit 1), micrófono (bit 2).
class MenuInput {
public:
    struct Out {
        bool toggleStats = false;   // toque corto del micrófono (con el menú cerrado)
        bool openMenu = false;      // el micrófono lleva kLongPressMs apretado
        MenuNav nav = MenuNav::None;
    };

    static constexpr uint32_t kLongPressMs = 700;
    static constexpr uint32_t kSynthPressMs = 80;    // toque corto que se le pasa al juego después
    static constexpr uint32_t kRepeatFirstMs = 400;  // cruceta mantenida: primera repetición
    static constexpr uint32_t kRepeatNextMs = 110;

    // Llamar al (re)conectar: el botón con que se prendió el mando no cuenta
    void reset(uint32_t nowMs) {
        micDown_ = true;
        micIgnored_ = true;
        longFired_ = false;
        ignoreUntil_ = nowMs + 1500;
        synthUntil_ = nowMs;
        dir_ = MenuNav::None;
        circle_ = true;
        wasOpen_ = false;
        blockUntilRelease_ = false;
    }

    // statsOn: el botón de micrófono muestra las estadísticas. menuOn: mantenerlo abre el menú.
    // menuOpen: si el menú está abierto ahora (lo abre y lo cierra el que llama, según Out).
    Out feed(uint8_t usb[64], uint32_t nowMs, bool statsOn, bool menuOn, bool menuOpen) {
        Out out;
        const bool mic = (usb[10] & 0x04) != 0;
        const uint8_t dpad = usb[8] & 0x0F;
        const bool circle = (usb[8] & 0x40) != 0;
        const bool anyButton = dpad != 8 || (usb[8] & 0xF0) || usb[9] || (usb[10] & 0x07);

        // ---- botón de micrófono ----
        if (mic && !micDown_) {
            micDownAt_ = nowMs;
            micIgnored_ = int32_t(nowMs - ignoreUntil_) < 0;
            longFired_ = false;
            if (!menuOn && !micIgnored_ && statsOn) out.toggleStats = true;   // sin menú: como siempre, al apretar
        }
        if (menuOn && !micIgnored_) {
            if (mic && micDown_ && !longFired_ && nowMs - micDownAt_ >= kLongPressMs) {
                longFired_ = true;
                if (menuOpen) out.nav = MenuNav::Close; else out.openMenu = true;
            }
            if (!mic && micDown_ && !longFired_) {   // se soltó antes: toque corto
                if (menuOpen) out.nav = MenuNav::Close;
                else {
                    if (statsOn) out.toggleStats = true;
                    synthUntil_ = nowMs + kSynthPressMs;   // el juego recibe el toque, apenas después
                }
            }
        }
        micDown_ = mic;
        if (menuOn) {
            // El juego no ve el botón mientras no se sabe si es un toque o una pulsación larga
            usb[10] &= uint8_t(~0x04);
            if (int32_t(synthUntil_ - nowMs) > 0) usb[10] |= 0x04;
        }

        // ---- cruceta y círculo (flancos, con repetición al mantener) ----
        MenuNav dir = dpad == 0 ? MenuNav::Up : dpad == 2 ? MenuNav::Right : dpad == 4 ? MenuNav::Down
                    : dpad == 6 ? MenuNav::Left : MenuNav::None;
        MenuNav fire = MenuNav::None;
        if (dir != dir_) {
            dir_ = dir;
            fire = dir;
            repeatAt_ = nowMs + kRepeatFirstMs;
        } else if (dir != MenuNav::None && int32_t(nowMs - repeatAt_) >= 0) {
            fire = dir;
            repeatAt_ = nowMs + kRepeatNextMs;
        }
        const bool circleEdge = circle && !circle_;
        circle_ = circle;
        if (menuOpen && out.nav == MenuNav::None) {
            if (circleEdge) out.nav = MenuNav::Close;
            else out.nav = fire;
        }

        // ---- qué ve el juego ----
        if (wasOpen_ && !menuOpen) blockUntilRelease_ = true;   // el círculo que cerró el menú no es del juego
        wasOpen_ = menuOpen;
        if (menuOpen) {
            usb[1] = usb[2] = usb[3] = usb[4] = 128;   // palancas al centro
            usb[5] = usb[6] = 0;                       // gatillos sueltos
            usb[8] = 0x08;
            usb[9] = 0;
            usb[10] = 0;
        } else if (blockUntilRelease_) {
            if (!anyButton) blockUntilRelease_ = false;
            else {
                usb[5] = usb[6] = 0;
                usb[8] = 0x08;
                usb[9] = 0;
                usb[10] = 0;
            }
        }
        return out;
    }

private:
    bool micDown_ = true, micIgnored_ = true, longFired_ = false;
    uint32_t micDownAt_ = 0, ignoreUntil_ = 0, synthUntil_ = 0;
    MenuNav dir_ = MenuNav::None;
    uint32_t repeatAt_ = 0;
    bool circle_ = true;
    bool wasOpen_ = false, blockUntilRelease_ = false;
};

}  // namespace ds5
