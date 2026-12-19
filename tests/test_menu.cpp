// SPDX-License-Identifier: MPL-2.0
// Pruebas del menú de ajustes: escritura del .ini, estado del menú y gestos del mando.
#include "settings_menu.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static int failures = 0;
#define CHECK(c, ...) do { if (!(c)) { std::printf("FALLO: " __VA_ARGS__); std::printf("\n"); ++failures; } } while (0)

using ds5::MenuNav;

static const ds5::IniKeyNames kHap = ds5::menuKeyNames(ds5::kItemHaptics);
static const ds5::IniKeyNames kMode = ds5::menuKeyNames(ds5::kItemMode);
static const ds5::IniKeyNames kLight = ds5::menuKeyNames(ds5::kItemLight);

// Mando en reposo: palancas al centro, cruceta suelta
static void idle(uint8_t u[64]) {
    std::memset(u, 0, 64);
    u[0] = 0x01;
    u[1] = u[2] = u[3] = u[4] = 128;
    u[8] = 0x08;
}

int main() {
    ds5::setLanguage(ds5::kLangEs);   // estas pruebas miran los textos y el .ini en español
    // ---------------- iniSetValue: cambiar una clave que ya está ----------------
    {
        const std::string ini =
            "# comentario de arriba\r\n"
            "# haptica = intensidad\r\n"
            "\r\n"
            "[general]\r\n"
            "parlante = 1\r\n"
            "haptica = 1   # nota\r\n"
            "modo = ps5\r\n"
            "\r\n"
            "# Un perfil\r\n"
            "[juego]\r\n"
            "haptica = 2\r\n";
        std::string out = ds5::iniSetValue(ini, "general", kHap, "1.5", false);
        CHECK(out.find("haptica = 1.5  # nota\r\n") != std::string::npos, "cambia el valor y conserva el comentario de la línea");
        CHECK(out.find("# haptica = intensidad\r\n") != std::string::npos, "una línea comentada no se toca");
        CHECK(out.find("[juego]\r\nhaptica = 2\r\n") != std::string::npos, "la misma clave en otra sección no se toca");
        CHECK(out.size() == ini.size() + 1, "solo cambió esa línea (%zu -> %zu)", ini.size(), out.size());
        ds5::ProfileSet ps = ds5::ProfileSet::parse(out);
        CHECK(ps.general.hapticGain == 1.5f, "el parser lee el valor nuevo (%.2f)", ps.general.hapticGain);
        CHECK(ps.resolve("juego.exe").hapticGain == 2.0f, "el perfil del juego sigue igual");

        out = ds5::iniSetValue(ini, "JUEGO", kHap, "0.5", false);
        CHECK(out.find("[juego]\r\nhaptica = 0.5\r\n") != std::string::npos, "sección sin distinguir mayúsculas");
        CHECK(ds5::ProfileSet::parse(out).general.hapticGain == 1.0f, "[general] no cambia al tocar el perfil");
    }

    // ---------------- iniSetValue: clave que falta, sección que falta ----------------
    {
        const std::string ini =
            "[general]\r\n"
            "speaker = 1\r\n"
            "low_battery = 15\r\n"
            "\r\n"
            "# Added automatically: Game.exe did not use the DualSense\r\n"
            "[game]\r\n"
            "mode = xbox\r\n";
        CHECK(ds5::iniLooksEnglish(ini), ".ini en inglés detectado");
        std::string out = ds5::iniSetValue(ini, "game", kHap, "2", true);
        CHECK(out.find("[game]\r\nmode = xbox\r\nhaptics = 2\r\n") != std::string::npos, "la clave nueva va al final de su sección, en inglés");
        out = ds5::iniSetValue(ini, "general", kLight, "30", true);
        CHECK(out.find("low_battery = 15\r\nlight_brightness = 30\r\n\r\n# Added") != std::string::npos,
              "en [general] va después de la última clave, antes del comentario del perfil siguiente");
        out = ds5::iniSetValue(ini, "elden", kMode, "ps4", true);
        CHECK(out.find("mode = xbox\r\n\r\n# Set from the controller settings menu\r\n[elden]\r\nmode = ps4\r\n") != std::string::npos,
              "una sección nueva se crea al final");
        ds5::ProfileSet ps = ds5::ProfileSet::parse(out);
        CHECK(ps.explicitMode("EldenRing.exe") == ds5::kModePs4, "el perfil nuevo tiene el modo");
        CHECK(ps.explicitMode("game.exe") == ds5::kModeXbox, "el perfil anterior sigue igual");
    }

    // ---------------- iniSetValue: secciones repetidas (gana la última) ----------------
    {
        // Así queda el archivo después de una actualización y de agitar el mando dos veces
        const std::string ini =
            "[general]\nmodo = ps5\nbateria_baja = 15\n\n"
            "[juego]\nmodo = xbox\n\n"
            "[general]\nvoz = si\n\n"
            "# Elegido agitando el mando\n[juego]\nmodo = ps4\n";
        CHECK(!ds5::iniLooksEnglish(ini), ".ini en español detectado");
        std::string out = ds5::iniSetValue(ini, "juego", kMode, "ps5", false);
        CHECK(out.find("[juego]\nmodo = xbox\n") != std::string::npos, "la primera aparición queda");
        CHECK(out.rfind("[juego]\nmodo = ps5\n") != std::string::npos, "se cambia la última, que es la que vale");
        CHECK(out.find("\r") == std::string::npos, "un archivo con saltos \\n sigue con \\n");
        CHECK(ds5::ProfileSet::parse(out).explicitMode("juego.exe") == ds5::kModePs5, "el parser ve ps5");
        out = ds5::iniSetValue(ini, "general", kHap, "3", false);
        CHECK(out.find("[general]\nvoz = si\nhaptica = 3\n") != std::string::npos, "clave nueva: al final del último bloque [general]");
        CHECK(ds5::ProfileSet::parse(out).general.hapticGain == 3.0f, "y el parser la lee");
        // Clave escrita con acento: se reconoce y se conserva como estaba
        out = ds5::iniSetValue("[general]\nh\xc3\xa1ptica = 1\n", "general", kHap, "2", false);
        CHECK(out == "[general]\nh\xc3\xa1ptica = 2\n", "clave con acento: '%s'", out.c_str());
        // Archivo vacío
        out = ds5::iniSetValue("", "", kHap, "2", true);
        CHECK(ds5::ProfileSet::parse(out).general.hapticGain == 2.0f, "archivo vacío: se crea [general]");
    }

    // ---------------- el .ini por defecto, en los dos idiomas ----------------
    for (int en = 0; en < 2; ++en) {
        std::string ini = en ? ds5::kDefaultIniEn : ds5::kDefaultIniEs;
        std::vector<ds5::MenuChange> ch;
        ch.push_back({ds5::kItemHaptics, "", "1.5", false});
        ch.push_back({ds5::kItemLight, "", "30", false});
        ch.push_back({ds5::kItemScreenLight, "", "1", true});
        ch.push_back({ds5::kItemVoice, "", "0", true});
        ch.push_back({ds5::kItemMode, "elden", "ps4", false});
        ch.push_back({ds5::kItemSensitivity, "elden", "8", false});
        const std::string out = ds5::iniApplyMenuChanges(ini, ch);
        ds5::ProfileSet a = ds5::ProfileSet::parse(ini), b = ds5::ProfileSet::parse(out);
        CHECK(b.general.hapticGain == 1.5f && b.lightBrightness == 30 && b.screenLight && !b.voice, "valores de [general] (%d)", en);
        ds5::ProfileValues v = b.resolve("EldenRing.exe");
        CHECK(v.mode == ds5::kModePs4 && v.sensitivity == 8 && v.hapticGain == 1.5f, "perfil del juego (%d)", en);
        CHECK(b.general.mode == a.general.mode && b.general.sensitivity == a.general.sensitivity && b.lowBattery == a.lowBattery &&
              b.shake == a.shake && b.settingsMenu && b.autoWaitSec == a.autoWaitSec, "lo demás no cambia (%d)", en);
        CHECK(out.find(en ? "screen_light = yes" : "luz_pantalla = si") != std::string::npos, "sí/no en el idioma del archivo (%d)", en);
        CHECK(out.find(en ? "voice = no" : "voz = no") != std::string::npos, "no (%d)", en);
        // Los comentarios de arriba quedan idénticos
        const size_t gen = ini.find("[general]");
        CHECK(out.compare(0, gen, ini, 0, gen) == 0, "los comentarios no se tocan (%d)", en);
    }
    CHECK(!ds5::ProfileSet::parse("[general]\nsettings_menu = no\n").settingsMenu, "settings_menu = no");
    CHECK(!ds5::ProfileSet::parse("[general]\nmenu_ajustes = no\n").settingsMenu, "menu_ajustes = no");

    // ---------------- SettingsMenu ----------------
    {
        ds5::SettingsMenu m;
        ds5::MenuContext c;
        c.section = "juego";
        c.values.haptics = 1.3f;
        m.openWith(c, 1000);
        CHECK(m.open() && m.selectedItem() == ds5::kItemHaptics, "abre en la primera fila");
        CHECK(m.visibleItems().size() == 8, "en modo ps5 no se ofrece la sensibilidad (%zu filas)", m.visibleItems().size());
        CHECK(m.nav(MenuNav::Right, 1100) == ds5::kItemHaptics && m.values().haptics == 1.5f, "1.3 sube a 1.5 (%.2f)", m.values().haptics);
        m.nav(MenuNav::Left, 1200);
        m.nav(MenuNav::Left, 1300);
        CHECK(m.values().haptics == 0.5f, "baja de a 0.5 (%.2f)", m.values().haptics);
        m.nav(MenuNav::Left, 1400);
        CHECK(m.nav(MenuNav::Left, 1500) == -1 && m.values().haptics == 0.0f, "tope en 0: no informa cambio");
        for (int i = 0; i < 20; ++i) m.nav(MenuNav::Right, 1600);
        CHECK(m.values().haptics == 5.0f, "tope en 5 (%.2f)", m.values().haptics);
        CHECK(m.fraction(ds5::kItemHaptics) == 1.0f && m.fraction(ds5::kItemMode) < 0, "barras");

        CHECK(m.nav(MenuNav::Up, 1700) == -1 && m.selectedItem() == ds5::kItemLanguage, "arriba desde la primera: va a la última");
        m.nav(MenuNav::Up, 1705);      // al volumen de los avisos
        // Volumen de los avisos: de 1 a 10, de a 1; desaparece si se apagan los avisos
        CHECK(m.values().voiceVolume == 2 && m.nav(MenuNav::Right, 1710) == ds5::kItemVoiceVolume && m.values().voiceVolume == 3, "volumen de avisos 2 -> 3");
        CHECK(m.valueText(ds5::kItemVoiceVolume) == "3" && m.fraction(ds5::kItemVoiceVolume) > 0.2f, "volumen de avisos: texto y barra");
        for (int i = 0; i < 5; ++i) m.nav(MenuNav::Left, 1720);
        CHECK(m.values().voiceVolume == 1, "volumen de avisos: tope en 1 (%d)", m.values().voiceVolume);
        m.nav(MenuNav::Right, 1730);   // queda en 2, como al abrir: no hay nada que guardar
        m.nav(MenuNav::Up, 1740);
        CHECK(m.selectedItem() == ds5::kItemVoice && m.nav(MenuNav::Right, 1750) == ds5::kItemVoice && !m.values().voice, "apaga los avisos");
        CHECK(m.visibleItems().size() == 7 && m.selectedItem() == ds5::kItemVoice, "sin avisos no se ofrece su volumen");
        m.nav(MenuNav::Left, 1760);
        CHECK(m.values().voice && m.visibleItems().size() == 8, "vuelve con los avisos");
        m.nav(MenuNav::Down, 1770);    // al volumen
        m.nav(MenuNav::Down, 1780);    // al idioma (la última)
        m.nav(MenuNav::Down, 1800);
        m.nav(MenuNav::Down, 1900);
        m.nav(MenuNav::Down, 2000);
        CHECK(m.selectedItem() == ds5::kItemMode, "tercera fila: modo");
        CHECK(m.nav(MenuNav::Right, 2100) == ds5::kItemMode && m.values().mode == ds5::kModePs4, "ps5 -> ps4");
        CHECK(m.visibleItems().size() == 9, "en ps4 aparece la sensibilidad");
        CHECK(m.valueText(ds5::kItemMode).find("PS4") == 0 && m.valueText(ds5::kItemMode).size() > 3, "el modo avisa que se aplica al cerrar");
        m.nav(MenuNav::Right, 2200);
        CHECK(m.values().mode == ds5::kModeXbox, "ps4 -> xbox");
        m.nav(MenuNav::Left, 2300);
        m.nav(MenuNav::Left, 2400);
        m.nav(MenuNav::Left, 2500);
        CHECK(m.values().mode == ds5::kModeXbox, "da la vuelta hacia atrás");
        CHECK(m.label(ds5::kItemLight).back() == '*' && m.label(ds5::kItemHaptics).back() != '*', "asterisco en lo que vale para todos los juegos");

        CHECK(!m.timedOut(2500 + 9999) && m.timedOut(2500 + 10000), "se cierra solo a los 10 s sin tocar nada");
        std::vector<ds5::MenuChange> ch = m.close(true);
        CHECK(!m.open() && ch.size() == 2, "dos cambios (%zu)", ch.size());
        CHECK(ch[0].item == ds5::kItemHaptics && ch[0].section == "juego" && ch[0].value == "5", "háptica al perfil del juego ('%s')", ch[0].value.c_str());
        CHECK(ch[1].item == ds5::kItemMode && ch[1].value == "xbox", "modo");
        CHECK(m.close(true).empty(), "cerrar dos veces no guarda dos veces");
    }
    {
        // Cierre por tiempo: el modo no se guarda, lo demás sí. Lo general va a [general].
        ds5::SettingsMenu m;
        ds5::MenuContext c;
        c.section = "juego";
        m.openWith(c, 0);
        m.nav(MenuNav::Down, 1); m.nav(MenuNav::Down, 2);
        m.nav(MenuNav::Right, 3);                     // modo
        m.nav(MenuNav::Down, 4);
        m.nav(MenuNav::Left, 5); m.nav(MenuNav::Left, 6);   // brillo 100 -> 80
        std::vector<ds5::MenuChange> ch = m.close(false);
        CHECK(ch.size() == 1 && ch[0].item == ds5::kItemLight && ch[0].section.empty() && ch[0].value == "80",
              "por tiempo: solo el brillo, en [general] (%zu)", ch.size());
    }
    {
        // Sin juego abierto todo va a [general]; con el modo fijado por línea de comandos no se ofrece
        ds5::SettingsMenu m;
        ds5::MenuContext c;
        c.modeLocked = true;
        c.values.mode = ds5::kModeXbox;
        c.values.speaker = 1.0f;
        m.openWith(c, 0);
        std::vector<int> v = m.visibleItems();
        CHECK(std::find(v.begin(), v.end(), int(ds5::kItemMode)) == v.end(), "modo fijado: no aparece");
        CHECK(std::find(v.begin(), v.end(), int(ds5::kItemSensitivity)) != v.end(), "en xbox aparece la sensibilidad");
        CHECK(m.label(ds5::kItemLight).back() != '*', "sin juego no hay asteriscos");
        m.nav(MenuNav::Down, 1);
        m.nav(MenuNav::Right, 2); m.nav(MenuNav::Right, 3);
        std::vector<ds5::MenuChange> ch = m.close(true);
        CHECK(ch.size() == 1 && ch[0].item == ds5::kItemSpeaker && ch[0].section.empty() && ch[0].value == "3", "parlante x3 en [general]");
        // Por debajo de x1 el parlante baja en escalones finitos, hasta 0
        {
            ds5::SettingsMenu s;
            ds5::MenuContext sc;
            s.openWith(sc, 0);
            s.nav(MenuNav::Down, 1);
            CHECK(s.nav(MenuNav::Left, 2) == ds5::kItemSpeaker && std::fabs(s.values().speaker - 0.75f) < 1e-4f, "parlante: de x1 baja a x0.75 (%.2f)", s.values().speaker);
            const float fr = s.fraction(ds5::kItemSpeaker);
            s.nav(MenuNav::Left, 3); s.nav(MenuNav::Left, 4); s.nav(MenuNav::Left, 5);
            CHECK(std::fabs(s.values().speaker - 0.25f) < 1e-4f && s.valueText(ds5::kItemSpeaker) == "x0.25", "parlante: x0.25 (%s)", s.valueText(ds5::kItemSpeaker).c_str());
            CHECK(s.fraction(ds5::kItemSpeaker) < fr && s.fraction(ds5::kItemSpeaker) > 0.0f, "parlante: la barra acompaña");
            float prev = s.values().speaker;
            for (int i = 0; i < 5; ++i) { s.nav(MenuNav::Left, 6); CHECK(s.values().speaker < prev, "parlante: sigue bajando (%.2f)", s.values().speaker); prev = s.values().speaker; }
            CHECK(std::fabs(s.values().speaker - 0.03f) < 1e-4f, "parlante: el escalón más bajo es x0.03 (%.3f)", s.values().speaker);
            s.nav(MenuNav::Left, 7);
            CHECK(s.values().speaker == 0.0f && s.nav(MenuNav::Left, 8) == -1 && s.fraction(ds5::kItemSpeaker) == 0.0f, "parlante: después, apagado");
            s.nav(MenuNav::Right, 9);
            std::vector<ds5::MenuChange> sch = s.close(true);
            CHECK(sch.size() == 1 && sch[0].value == "0.03", "parlante: se guarda 0.03 (%s)", sch.empty() ? "" : sch[0].value.c_str());
            CHECK(ds5::ProfileSet::parse("[general]\nspeaker = 0.03\n").general.speakerGain == 0.03f, "el .ini acepta 0.03");
            ds5::MenuContext mid;
            mid.values.speaker = 0.4f;
            s.openWith(mid, 0);
            s.nav(MenuNav::Down, 1);
            s.nav(MenuNav::Right, 2);
            CHECK(std::fabs(s.values().speaker - 0.5f) < 1e-4f, "parlante: un valor intermedio cae en la escalera (%.2f)", s.values().speaker);
            for (int i = 0; i < 20; ++i) s.nav(MenuNav::Right, 3);
            CHECK(s.values().speaker == 10.0f && s.fraction(ds5::kItemSpeaker) == 1.0f, "parlante: tope en x10");
        }
        CHECK(ds5::SettingsMenu::gainText(1.5f) == "1.5" && ds5::SettingsMenu::gainText(2.0f) == "2" && ds5::SettingsMenu::gainText(0.0f) == "0", "texto de las ganancias");
    }

    // ---------------- MenuInput: toque corto y pulsación larga ----------------
    {
        ds5::MenuInput in;
        uint8_t u[64];
        in.reset(0);
        idle(u);
        u[10] = 0x04;   // apretado al conectar
        CHECK(!in.feed(u, 10, true, true, false).toggleStats, "botón al conectar ignorado");
        idle(u);
        in.feed(u, 100, true, true, false);
        u[10] = 0x04;
        in.feed(u, 900, true, true, false);
        idle(u);
        ds5::MenuInput::Out o = in.feed(u, 1000, true, true, false);
        CHECK(!o.toggleStats && !o.openMenu, "durante los primeros 1,5 s ignorado");

        // Toque corto: estadísticas al soltar; el juego recibe un toque breve después
        idle(u); u[10] = 0x04;
        o = in.feed(u, 2000, true, true, false);
        CHECK(!o.toggleStats && !o.openMenu && !(u[10] & 0x04), "al apretar todavía no pasa nada y el juego no lo ve");
        idle(u); u[10] = 0x04;
        o = in.feed(u, 2200, true, true, false);
        CHECK(!o.toggleStats && !o.openMenu, "200 ms: todavía nada");
        idle(u);
        o = in.feed(u, 2300, true, true, false);
        CHECK(o.toggleStats && !o.openMenu, "se soltó a los 300 ms: estadísticas");
        CHECK(u[10] & 0x04, "el juego recibe el toque al soltar");
        idle(u);
        in.feed(u, 2350, true, true, false);
        CHECK(u[10] & 0x04, "el toque dura unos 80 ms");
        idle(u);
        in.feed(u, 2400, true, true, false);
        CHECK(!(u[10] & 0x04), "y después se suelta");

        // Pulsación larga: abre el menú una sola vez, y el juego no ve nada
        bool sawMic = false;
        int opens = 0, stats = 0;
        for (uint32_t t = 3000; t <= 4500; t += 10) {
            idle(u); u[10] = 0x04;
            o = in.feed(u, t, true, true, opens > 0);
            if (o.openMenu) { ++opens; CHECK(t >= 3700 && t <= 3710, "abre a los 700 ms (t=%u)", t); }
            if (o.toggleStats) ++stats;
            if (o.nav != MenuNav::None) ++stats;
            if (u[10] & 0x04) sawMic = true;
        }
        idle(u);
        o = in.feed(u, 4510, true, true, true);
        CHECK(opens == 1 && stats == 0 && !sawMic, "una apertura, sin estadísticas y sin botón para el juego (%d, %d)", opens, stats);
        CHECK(!o.toggleStats && o.nav == MenuNav::None, "soltar después de la pulsación larga no hace nada");
        for (uint32_t t = 4520; t < 4700; t += 10) { idle(u); in.feed(u, t, true, true, true); CHECK(!(u[10] & 0x04), "sin toque fantasma"); }

        // Con el menú abierto: el toque corto lo cierra y el juego no lo recibe
        idle(u); u[10] = 0x04;
        in.feed(u, 5000, true, true, true);
        idle(u);
        o = in.feed(u, 5100, true, true, true);
        CHECK(o.nav == MenuNav::Close && !o.toggleStats, "toque con el menú abierto: cerrar");
        idle(u);
        in.feed(u, 5110, true, true, false);
        CHECK(!(u[10] & 0x04), "el juego no recibe el toque que cerró el menú");
    }

    // ---------------- MenuInput: sin menú, todo como antes ----------------
    {
        ds5::MenuInput in;
        uint8_t u[64];
        in.reset(0);
        idle(u);
        in.feed(u, 2000, true, false, false);
        u[10] = 0x04;
        ds5::MenuInput::Out o = in.feed(u, 2100, true, false, false);
        CHECK(o.toggleStats && (u[10] & 0x04), "menu_ajustes = no: estadísticas al apretar y el juego ve el botón");
        bool any = false;
        for (uint32_t t = 2110; t < 4000; t += 10) { idle(u); u[10] = 0x04; o = in.feed(u, t, true, false, false); any |= o.openMenu || o.toggleStats; }
        CHECK(!any, "mantenerlo no abre nada");
        idle(u);
        in.feed(u, 4010, false, false, false);
        u[10] = 0x04;
        o = in.feed(u, 4100, false, false, false);
        CHECK(!o.toggleStats && (u[10] & 0x04), "todo apagado: el botón pasa de largo");
    }

    // ---------------- MenuInput: cruceta, repetición y lo que ve el juego ----------------
    {
        ds5::MenuInput in;
        uint8_t u[64];
        in.reset(0);
        idle(u);
        in.feed(u, 2000, true, true, true);

        idle(u); u[8] = 0x04; u[1] = 250; u[6] = 200; u[9] = 0x02; u[10] = 0x01;   // abajo + palanca + R2 + R1 + PS
        ds5::MenuInput::Out o = in.feed(u, 2100, true, true, true);
        CHECK(o.nav == MenuNav::Down, "cruceta abajo");
        CHECK(u[1] == 128 && u[6] == 0 && u[8] == 0x08 && u[9] == 0 && u[10] == 0, "con el menú abierto el juego ve el mando en reposo");
        int n = 0;
        for (uint32_t t = 2110; t < 2500; t += 10) { idle(u); u[8] = 0x04; if (in.feed(u, t, true, true, true).nav != MenuNav::None) ++n; }
        CHECK(n == 0, "mantener menos de 400 ms no repite (%d)", n);
        for (uint32_t t = 2500; t < 3000; t += 10) { idle(u); u[8] = 0x04; if (in.feed(u, t, true, true, true).nav == MenuNav::Down) ++n; }
        CHECK(n >= 4 && n <= 6, "después repite cada ~110 ms (%d)", n);

        idle(u);
        in.feed(u, 3000, true, true, true);
        idle(u); u[8] = 0x06;
        CHECK(in.feed(u, 3010, true, true, true).nav == MenuNav::Left, "izquierda");
        idle(u); u[8] = 0x02;
        CHECK(in.feed(u, 3020, true, true, true).nav == MenuNav::Right, "derecha (cambio directo de dirección)");
        idle(u); u[8] = 0x00;
        CHECK(in.feed(u, 3030, true, true, true).nav == MenuNav::Up, "arriba");
        idle(u); u[8] = 0x01;
        CHECK(in.feed(u, 3040, true, true, true).nav == MenuNav::None, "una diagonal no cuenta");
        idle(u); u[8] = 0x28;
        CHECK(in.feed(u, 3050, true, true, true).nav == MenuNav::None, "cruz no hace nada");

        // Círculo cierra; mientras siga apretado, el juego no lo ve
        idle(u); u[8] = 0x48;
        o = in.feed(u, 3100, true, true, true);
        CHECK(o.nav == MenuNav::Close && u[8] == 0x08, "círculo: cerrar");
        idle(u); u[8] = 0x48; u[1] = 200;
        in.feed(u, 3110, true, true, false);
        CHECK(u[8] == 0x08 && u[1] == 200, "menú cerrado, círculo todavía apretado: el botón no pasa, la palanca sí");
        idle(u);
        in.feed(u, 3120, true, true, false);
        idle(u); u[8] = 0x48;
        in.feed(u, 3130, true, true, false);
        CHECK(u[8] == 0x48, "después de soltar, el círculo vuelve a ser del juego");

        // Con el menú cerrado la cruceta no genera nada y pasa tal cual
        idle(u); u[8] = 0x04;
        o = in.feed(u, 3200, true, true, false);
        CHECK(o.nav == MenuNav::None && u[8] == 0x04, "menú cerrado: la cruceta es del juego");
        // Una dirección que ya venía apretada al abrir no cuenta como nueva
        idle(u); u[8] = 0x04;
        o = in.feed(u, 3210, true, true, true);
        CHECK(o.nav == MenuNav::None, "dirección apretada desde antes de abrir: no se mueve sola");
    }

    // ---------------- todo junto: abrir, cambiar, cerrar, guardar ----------------
    {
        ds5::MenuInput in;
        ds5::SettingsMenu m;
        ds5::MenuContext c;
        c.section = "juego";
        uint8_t u[64];
        in.reset(0);
        uint32_t t = 2000;
        std::vector<ds5::MenuChange> saved;
        auto frame = [&](uint8_t dpadButtons, uint8_t b10) {
            idle(u); u[8] = dpadButtons; u[10] = b10;
            ds5::MenuInput::Out o = in.feed(u, t, true, true, m.open());
            if (o.openMenu) m.openWith(c, t);
            else if (m.open()) {
                if (o.nav == MenuNav::Close) saved = m.close(true);
                else m.nav(o.nav, t);
            }
            t += 10;
        };
        frame(0x08, 0);
        for (int i = 0; i < 80; ++i) frame(0x08, 0x04);   // mantener el micrófono 800 ms
        CHECK(m.open(), "el menú se abrió");
        frame(0x08, 0);
        frame(0x02, 0); frame(0x08, 0);                    // derecha: háptica 1 -> 1.5
        frame(0x04, 0); frame(0x08, 0);                    // abajo: parlante
        frame(0x02, 0); frame(0x08, 0);                    // derecha: 1 -> 2
        frame(0x48, 0); frame(0x08, 0);                    // círculo
        CHECK(!m.open() && saved.size() == 2, "cerrado con dos cambios (%zu)", saved.size());
        const std::string out = ds5::iniApplyMenuChanges(ds5::kDefaultIniEn, saved);
        ds5::ProfileValues v = ds5::ProfileSet::parse(out).resolve("Juego.exe");
        CHECK(v.hapticGain == 1.5f && v.speakerGain == 2.0f, "el perfil del juego quedó con háptica 1.5 y parlante 2 (%.1f, %.1f)", v.hapticGain, v.speakerGain);
        CHECK(ds5::ProfileSet::parse(out).general.hapticGain == 1.0f, "[general] no cambió");
    }

    // ---------------- idioma ----------------
    {
        ds5::SettingsMenu m;
        ds5::MenuContext c;
        c.autoLang = ds5::kLangKo;
        m.openWith(c, 0);
        while (m.selectedItem() != ds5::kItemLanguage) m.nav(MenuNav::Down, 10);
        CHECK(m.valueText(ds5::kItemLanguage) == "auto (\xed\x95\x9c\xea\xb5\xad\xec\x96\xb4)" && m.effectiveLanguage() == ds5::kLangKo,
              "auto muestra el idioma de Windows (%s)", m.valueText(ds5::kItemLanguage).c_str());
        CHECK(m.nav(MenuNav::Right, 20) == ds5::kItemLanguage && m.values().language == ds5::kLangEn && m.valueText(ds5::kItemLanguage) == "English",
              "auto -> English");
        m.nav(MenuNav::Left, 30);
        CHECK(m.nav(MenuNav::Left, 40) == ds5::kItemLanguage && m.values().language == ds5::kLangCount - 1, "auto <- el ultimo");
        CHECK(m.nav(MenuNav::Right, 50) == ds5::kItemLanguage && m.values().language == -1, "y da la vuelta");
        for (int i = 0; i <= ds5::kLangJa; ++i) m.nav(MenuNav::Right, 60);
        auto ch = m.close(false);
        CHECK(ch.size() == 1 && ch[0].item == ds5::kItemLanguage && ch[0].section.empty() && ch[0].value == "ja", "se guarda el codigo, en [general]");
        const std::string out = ds5::iniApplyMenuChanges("[general]\nidioma = auto\n", ch);
        CHECK(out == "[general]\nidioma = ja\n" && ds5::ProfileSet::parse(out).language == ds5::kLangJa, "idioma = ja en el .ini (%s)", out.c_str());
        for (int l = 0; l < ds5::kLangCount; ++l)
            CHECK(ds5::langFromName(ds5::langInfo(l).code) == l, "el codigo de %s se vuelve a leer", ds5::langInfo(l).code);

        c.langLocked = true;   // --lang: no se ofrece
        m.openWith(c, 0);
        bool offered = false;
        for (int it : m.visibleItems()) offered = offered || it == ds5::kItemLanguage;
        CHECK(!offered, "con --lang no se ofrece el idioma");
        m.close(true);
    }

    if (failures) { std::printf("%d prueba(s) fallaron\n", failures); return 1; }
    std::printf("test_menu: OK\n");
    return 0;
}
