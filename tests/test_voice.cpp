// SPDX-License-Identifier: MPL-2.0
// Prueba de los sonidos de aviso: la cola (mezcla, silencio inicial, que no sature) y los sonidos.
#include "voice_queue.h"
#include "voice_chime.h"
#include "profiles.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

static int failures = 0;
#define CHECK(c, ...) do { if (!(c)) { std::printf("FALLO: " __VA_ARGS__); std::printf("\n"); ++failures; } } while (0)

int main() {
    ds5::VoiceQueue q;
    CHECK(!q.active(), "vacía al empezar");
    q.pushRaw(std::vector<float>(4800, 0.5f), 1.0f);   // 100 ms
    CHECK(q.active(), "activa con un sonido");
    // 60 ms de silencio antes del sonido: el primer bloque deja el audio del juego a la mitad
    std::vector<float> st(512 * 2, 0.4f);
    q.mixInto(st.data(), 512);
    CHECK(st[0] > 0.39f && st[0] < 0.4f && st[2 * 100] < st[0] && st[2 * 100] > 0.2f, "el juego baja de a poco, sin escalón (%.3f, %.3f)", st[0], st[200]);
    CHECK(std::fabs(st[2 * 511] - 0.2f) < 1e-5f, "a los ~8 ms el juego ya está a la mitad (%.3f)", st[1022]);
    // Avanzar hasta pasar el silencio (2880 frames)
    for (int i = 0; i < 5; ++i) { std::vector<float> z(512 * 2, 0.0f); q.mixInto(z.data(), 512); }
    std::vector<float> v(512 * 2, 0.8f);
    q.mixInto(v.data(), 512);
    CHECK(std::fabs(v[2 * 300] - 0.9f) < 1e-6f && std::fabs(v[2 * 300 + 1] - 0.9f) < 1e-6f, "sonido mezclado en los dos canales (%.3f)", v[600]);
    std::vector<float> loud(512 * 2, 1.0f);
    q.mixInto(loud.data(), 512);
    CHECK(loud[0] <= 1.0f, "no satura");
    // Consumir todo: 2880 + 4800 = 7680 frames = 15 bloques
    for (int i = 0; i < 20; ++i) { std::vector<float> z(512 * 2, 0.0f); q.mixInto(z.data(), 512); }
    CHECK(!q.active(), "termina");
    {
        // Al terminar, el juego vuelve a subir de a poco
        ds5::VoiceQueue qd;
        qd.pushRaw(std::vector<float>(16, 0.0f));
        std::vector<float> g1(2896 * 2, 0.4f), g2(512 * 2, 0.4f);
        qd.mixInto(g1.data(), 2896);
        CHECK(!qd.active() && std::fabs(g1[2 * 2895] - 0.2f) < 1e-5f, "al final del aviso el juego está a la mitad");
        qd.mixInto(g2.data(), 512);
        CHECK(g2[0] > 0.2f && g2[0] < 0.21f && g2[2 * 200] > g2[0] && g2[2 * 511] == 0.4f, "y vuelve de a poco (%.3f -> %.3f)", g2[0], g2[1022]);
    }
    std::vector<float> after(512 * 2, 0.3f);
    q.mixInto(after.data(), 512);
    CHECK(after[10] == 0.3f, "sin sonido no toca el audio del juego");
    q.pushRaw(std::vector<float>(4800, 0.5f));
    q.clear();
    CHECK(!q.active(), "clear");

    // ---------------- sonidos de aviso ----------------
    // pushRaw: sin normalizar, solo el volumen; con el mismo silencio de 60 ms antes
    {
        ds5::VoiceQueue q3;
        q3.pushRaw(std::vector<float>{0.5f, -0.5f, 2.0f}, 0.5f);
        std::vector<float> o(2883 * 2, 0.0f);
        q3.mixInto(o.data(), 2883);
        CHECK(o[2879 * 2] == 0.0f, "silencio antes del sonido");
        CHECK(std::fabs(o[2880 * 2] - 0.25f) < 1e-6f && std::fabs(o[2881 * 2] + 0.25f) < 1e-6f, "pushRaw aplica solo el volumen (%.3f)", o[2880 * 2]);
        CHECK(o[2882 * 2] == 1.0f, "pushRaw no deja pasar de 1");
        CHECK(!q3.active(), "pushRaw: termina");
    }
    // overlay: suena ya, encima de lo que haya; con la cola vacía, tras los 60 ms de silencio
    {
        ds5::VoiceQueue q4;
        q4.overlay(std::vector<float>{0.4f, 0.4f, 0.4f, 0.4f}, 0.5f);
        std::vector<float> o(2882 * 2, 0.0f);
        q4.mixInto(o.data(), 2882);
        CHECK(o[2879 * 2] == 0.0f && std::fabs(o[2880 * 2] - 0.2f) < 1e-6f, "overlay con la cola vacía: silencio y después el toc");
        CHECK(q4.active(), "overlay: quedan 2 muestras");
        q4.overlay(std::vector<float>{0.4f, 0.4f, 0.4f}, 1.0f);   // otro toque mientras suena el primero
        std::vector<float> p(4 * 2, 0.0f);
        q4.mixInto(p.data(), 4);
        CHECK(std::fabs(p[0] - 0.6f) < 1e-6f && std::fabs(p[2] - 0.6f) < 1e-6f, "overlay: se suma a lo que sonaba, sin esperar (%.2f)", p[0]);
        CHECK(std::fabs(p[4] - 0.4f) < 1e-6f && p[6] == 0.0f && !q4.active(), "overlay: alarga la cola lo justo");
        // Diez toques seguidos, cada 110 ms: se escuchan los diez y no se acumula atraso
        ds5::VoiceQueue q5;
        const std::vector<float> tick = ds5::chime(ds5::kChimeTick);
        int heard = 0;
        size_t total = 0;
        for (int t = 0; t < 10; ++t) {
            q5.overlay(tick, 0.5f);
            std::vector<float> blk(5280 * 2, 0.0f);   // 110 ms
            q5.mixInto(blk.data(), 5280);
            float pk = 0.0f;
            for (float s : blk) pk = std::max(pk, std::fabs(s));
            if (pk > 0.3f) ++heard;
        }
        while (q5.active() && total < 48000) { std::vector<float> blk(480 * 2, 0.0f); q5.mixInto(blk.data(), 480); total += 480; }
        CHECK(heard == 10, "diez toques seguidos: se escuchan los diez (%d)", heard);
        CHECK(total <= 48000 * 12 / 100, "diez toques seguidos: sin atraso acumulado (%zu muestras de cola)", total);
    }
    // Nota dominante en un tramo: la frecuencia (entre las candidatas) con más energía
    auto energyAt = [](const std::vector<float>& s, size_t from, size_t to, double hz) {
        double re = 0, im = 0;
        to = std::min(to, s.size());
        for (size_t i = from; i < to; ++i) {
            const double ph = 6.283185307179586 * hz * double(i) / 48000.0;
            re += s[i] * std::cos(ph);
            im += s[i] * std::sin(ph);
        }
        return std::sqrt(re * re + im * im);
    };
    std::vector<std::vector<float>> all;
    for (int k = 0; k < ds5::kChimeCount; ++k) {
        std::vector<float> c = ds5::chime(k);
        float peak = 0.0f;
        for (float s : c) peak = std::max(peak, std::fabs(s));
        CHECK(!c.empty() && std::fabs(peak - 1.0f) < 1e-4f, "sonido %d: normalizado a 1 (%.3f)", k, peak);
        CHECK(c.size() >= 48000 * (k == ds5::kChimeTick ? 60 : 150) / 1000 && c.size() <= 48000 * 16 / 10, "sonido %d: entre 0,15 y 1,6 s (%.2f s)", k, c.size() / 48000.0);
        if (k == ds5::kChimeTick) CHECK(c.size() < 48000 * 15 / 100, "el toc de volumen dura menos de 0,15 s");
        CHECK(std::fabs(c.front()) < 1e-3f && std::fabs(c.back()) < 1e-3f, "sonido %d: empieza y termina en cero (sin clic)", k);
        // La cola se apaga: el último 10% tiene muy poca energía
        float tail = 0.0f;
        for (size_t i = c.size() * 9 / 10; i < c.size(); ++i) tail = std::max(tail, std::fabs(c[i]));
        CHECK(tail < 0.05f, "sonido %d: la cola se apaga (%.3f)", k, tail);
        // Los toques del menú son mucho más cortos que los avisos
        if (k == ds5::kChimeMenuOpen || k == ds5::kChimeMenuClose) CHECK(c.size() < 48000 * 45 / 100, "sonido %d: toque corto", k);
        for (const auto& other : all) CHECK(other != c, "sonido %d: distinto de los anteriores", k);
        all.push_back(c);
    }
    CHECK(ds5::chime(99).empty(), "tipo desconocido: nada");
    {
        // "Activado" sube (Mi5 y después Si5) y "juego cerrado" baja (al revés)
        const std::vector<float> on = ds5::chime(ds5::kChimeOn), off = ds5::chime(ds5::kChimeDesktop);
        const size_t early = 48000 * 100 / 1000, late0 = 48000 * 400 / 1000, late1 = 48000 * 700 / 1000;
        CHECK(energyAt(on, 0, early, 659.3) > 3 * energyAt(on, 0, early, 987.8), "activado: empieza en la nota grave");
        CHECK(energyAt(on, late0, late1, 987.8) > 2 * energyAt(on, late0, late1, 659.3), "activado: termina en la aguda");
        CHECK(energyAt(off, 0, early, 987.8) > 3 * energyAt(off, 0, early, 659.3), "juego cerrado: empieza en la aguda");
        CHECK(energyAt(off, late0, late1, 659.3) > 2 * energyAt(off, late0, late1, 987.8), "juego cerrado: termina en la grave");
        // PS5 tiene tres notas, PS4 dos, Xbox una sola repetida
        CHECK(ds5::chimeNotes(ds5::kChimeModePs5).size() == 3 && ds5::chimeNotes(ds5::kChimeModePs4).size() == 2, "modos: 3 y 2 notas");
        const auto xb = ds5::chimeNotes(ds5::kChimeModeXbox);
        CHECK(xb.size() == 2 && xb[0].hz == xb[1].hz, "xbox: la misma nota dos veces");
        const auto bat = ds5::chimeNotes(ds5::kChimeBattery);
        CHECK(bat.size() == 3 && bat[0].hz > bat[1].hz && bat[1].hz > bat[2].hz, "batería baja: tres notas que bajan");
        for (int k = 0; k < ds5::kChimeCount; ++k)
            for (const auto& n : ds5::chimeNotes(k)) CHECK(n.hz >= 500.0f && n.hz <= 1800.0f, "sonido %d: nota de %.0f Hz fuera del rango del parlante", k, n.hz);
    }
    CHECK(std::fabs(ds5::chimeGain(10.0f) - 1.0f) < 1e-6f && ds5::chimeGain(1.0f) < 0.03f && ds5::chimeGain(1.0f) > 0.02f, "volumen de los sonidos: 10 es el máximo y 1 muy bajito (%.4f)", ds5::chimeGain(1.0f));
    CHECK(ds5::chimeGain(0.0f) == ds5::chimeGain(1.0f) && ds5::chimeGain(99.0f) == ds5::chimeGain(10.0f), "volumen de los sonidos: fuera de rango");
    for (int v = 1; v < 10; ++v) CHECK(std::fabs(ds5::chimeGain(float(v + 1)) / ds5::chimeGain(float(v)) - 1.4962f) < 1e-3f, "volumen de los sonidos: pasos parejos de 3,5 dB (%d)", v);
    // El "toc" del parlante acompaña al multiplicador: proporcional hasta x1, comprimido después
    CHECK(ds5::tickGainForSpeaker(0.0f) == 0.0f && std::fabs(ds5::tickGainForSpeaker(1.0f) - 0.5f) < 1e-6f, "toc del parlante en x0 y x1");
    CHECK(std::fabs(ds5::tickGainForSpeaker(0.03f) - 0.015f) < 1e-6f && std::fabs(ds5::tickGainForSpeaker(0.5f) - 0.25f) < 1e-6f, "toc del parlante: proporcional por debajo de x1");
    CHECK(ds5::tickGainForSpeaker(2.0f) > ds5::tickGainForSpeaker(1.0f) && ds5::tickGainForSpeaker(10.0f) > ds5::tickGainForSpeaker(2.0f) && ds5::tickGainForSpeaker(10.0f) <= 1.0f, "toc del parlante: sube sin pasar de 1");
    // voz = si / no; "hablada" / "speech" (la voz de Windows de versiones anteriores) vale como si
    {
        CHECK(ds5::ProfileSet::parse("[general]\nvoz = si\n").voice && !ds5::ProfileSet::parse("[general]\nvoice = no\n").voice, "voz = si / voice = no");
        CHECK(ds5::ProfileSet::parse("[general]\nvoice = speech\n").voice && ds5::ProfileSet::parse("[general]\nvoz = hablada\n").voice, "voice = speech de un .ini anterior: avisos encendidos");
        CHECK(ds5::ProfileSet().voice, "por defecto: encendidos");
    }
    if (!failures) std::printf("OK: sonidos de aviso correctos\n");
    return failures ? 1 : 0;
}
