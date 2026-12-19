// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
//
// voice_chime.h — Sonidos de aviso por el parlante del mando (portable).
//
// En vez de una frase hablada, cada aviso es un motivo corto de dos o tres notas suaves, del
// estilo de los auriculares inalámbricos: sube al conectar, baja al desconectar. Se generan
// acá, sin archivos de sonido: cada nota es un seno con dos armónicos que se apagan antes
// (un timbre tipo campanita), con ataque rápido y caída exponencial.
//
//   Activado / mando conectado   dos notas que suben, largas
//   Juego cerrado (escritorio)   las mismas dos, bajando
//   Modo PS5 / PS4 / Xbox        tres notas que suben / dos que suben / la misma nota dos veces
//   Batería baja                 tres notas que bajan, más graves y lentas
//   Menú de ajustes              abrir: dos toques cortos que suben; cerrar: que bajan
//   Cambio de volumen            un "toc" con el volumen recién elegido
//
// Las notas están entre ~500 y ~1800 Hz: es donde mejor suena el parlante chiquito del mando.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace ds5 {

enum ChimeKind {
    kChimeOn = 0,
    kChimeDesktop,
    kChimeModePs5,
    kChimeModePs4,
    kChimeModeXbox,
    kChimeBattery,
    kChimeMenuOpen,
    kChimeMenuClose,
    kChimeTick,        // un "toc" al cambiar un volumen en el menú; suena con el volumen nuevo
    kChimeCount
};

struct ChimeNote {
    float hz;        // frecuencia
    float startMs;   // cuándo empieza
    float decayMs;   // constante de caída (suena unas 4 veces esto)
    float level;     // 0..1
};

inline std::vector<ChimeNote> chimeNotes(int kind) {
    switch (kind) {
    case kChimeOn:        return {{659.3f, 0, 230, 0.85f}, {987.8f, 130, 300, 1.0f}};                       // Mi5 -> Si5
    case kChimeDesktop:   return {{987.8f, 0, 230, 0.85f}, {659.3f, 130, 300, 1.0f}};                       // Si5 -> Mi5
    case kChimeModePs5:   return {{1046.5f, 0, 110, 0.8f}, {1318.5f, 85, 110, 0.9f}, {1568.0f, 170, 190, 1.0f}};   // Do6 Mi6 Sol6
    case kChimeModePs4:   return {{1046.5f, 0, 110, 0.85f}, {1568.0f, 95, 190, 1.0f}};                      // Do6 Sol6
    case kChimeModeXbox:  return {{784.0f, 0, 90, 1.0f}, {784.0f, 120, 170, 1.0f}};                         // Sol5 Sol5
    case kChimeBattery:   return {{880.0f, 0, 170, 1.0f}, {698.5f, 170, 170, 1.0f}, {523.3f, 340, 260, 1.0f}};     // La5 Fa5 Do5
    case kChimeMenuOpen:  return {{1318.5f, 0, 40, 0.8f}, {1760.0f, 55, 60, 1.0f}};                         // Mi6 La6
    case kChimeMenuClose: return {{1760.0f, 0, 40, 0.8f}, {1318.5f, 55, 70, 1.0f}};                         // La6 Mi6
    case kChimeTick:      return {{1174.7f, 0, 24, 1.0f}};                                                  // Re6, cortito
    }
    return {};
}

// Audio mono de 'rate' Hz, normalizado a un pico de 1. Empieza y termina en cero (sin "clics").
inline std::vector<float> chime(int kind, unsigned rate = 48000) {
    const std::vector<ChimeNote> notes = chimeNotes(kind);
    if (notes.empty() || !rate) return {};
    float endMs = 0;
    for (const auto& n : notes) endMs = std::max(endMs, n.startMs + n.decayMs * 4.5f);
    std::vector<float> out(size_t(endMs * rate / 1000.0f) + 1, 0.0f);
    const double twoPi = 6.283185307179586;
    for (const auto& n : notes) {
        const size_t start = size_t(n.startMs * rate / 1000.0f);
        const double attack = 0.004, decay = n.decayMs / 1000.0;
        for (size_t i = start; i < out.size(); ++i) {
            const double t = double(i - start) / rate;
            const double env = (1.0 - std::exp(-t / attack)) * std::exp(-t / decay);
            // Los armónicos se apagan antes que la fundamental: brillo al principio, cola limpia
            const double s = std::sin(twoPi * n.hz * t) +
                             0.28 * std::exp(-t / (decay * 0.5)) * std::sin(twoPi * 2.0 * n.hz * t) +
                             0.10 * std::exp(-t / (decay * 0.3)) * std::sin(twoPi * 3.0 * n.hz * t);
            out[i] += float(n.level * env * s);
        }
    }
    // Fundido final de 8 ms y normalización
    const size_t fade = std::min(out.size(), size_t(rate * 8 / 1000));
    for (size_t i = 0; i < fade; ++i) out[out.size() - 1 - i] *= float(i) / float(fade);
    float peak = 0.0f;
    for (float s : out) peak = std::max(peak, std::fabs(s));
    if (peak > 1e-6f)
        for (float& s : out) s /= peak;
    return out;
}

// Volumen de los sonidos según volumen_voz (1 a 10). Cada paso son 3,5 dB (el oído lo siente
// parejo): 10 es el máximo, 1 es muy bajito (~3%), 5 es ~13%.
inline float chimeGain(float voiceVolume) {
    const float v = std::clamp(voiceVolume, 1.0f, 10.0f);
    return std::pow(10.0f, -3.5f * (10.0f - v) / 20.0f);
}

// Volumen del "toc" al cambiar el parlante: como sonaría un sonido del juego de nivel medio
// con ese multiplicador (por encima de x1 se comprime, igual que el audio del juego).
inline float tickGainForSpeaker(float speakerGain) {
    const float x = 0.5f * std::max(0.0f, speakerGain);
    return speakerGain <= 1.0f ? x : std::tanh(x);
}

}  // namespace ds5
