// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
//
// voice_queue.h — Cola de sonidos de aviso (audio mono de 48 kHz) que se mezclan con el
// sonido del juego antes de comprimirlo para el parlante del mando. Portable.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <deque>
#include <mutex>
#include <vector>

namespace ds5 {

class VoiceQueue {
public:
    // Agrega un sonido ya preparado (los avisos de voice_chime.h) con su volumen, después de 60 ms
    // de silencio (para que el mando "despierte" el parlante).
    void pushRaw(const std::vector<float>& mono, float gain = 1.0f) {
        std::lock_guard<std::mutex> lk(mu_);
        buf_.insert(buf_.end(), 48000 * 60 / 1000, 0.0f);
        for (float s : mono) buf_.push_back(std::clamp(s * gain, -1.0f, 1.0f));
        pending_ = buf_.size();
    }

    // Suma un sonido cortito (el "toc" del menú) a lo que esté sonando, desde ya mismo, sin
    // esperar turno: varios toques seguidos se escuchan todos, superpuestos si hace falta.
    // Con la cola vacía lleva los 60 ms de silencio antes.
    void overlay(const std::vector<float>& mono, float gain = 1.0f) {
        std::lock_guard<std::mutex> lk(mu_);
        size_t at = 0;
        if (buf_.empty()) {
            at = 48000 * 60 / 1000;
            buf_.insert(buf_.end(), at, 0.0f);
        }
        if (at + mono.size() > buf_.size()) buf_.resize(at + mono.size(), 0.0f);
        for (size_t i = 0; i < mono.size(); ++i) buf_[at + i] = std::clamp(buf_[at + i] + mono[i] * gain, -1.0f, 1.0f);
        pending_ = buf_.size();
    }

    // ¿Queda voz por reproducir?
    bool active() const { return pending_.load(std::memory_order_relaxed) > 0; }

    // Suma 'frames' muestras del aviso (en los dos canales) al audio estéreo intercalado.
    // Mientras suena, el sonido del juego baja a la mitad para que se distinga; baja y vuelve
    // a subir de a poco (~8 ms), no de golpe, para que el cambio no haga "clic".
    void mixInto(float* stereo, size_t frames) {
        std::lock_guard<std::mutex> lk(mu_);
        if (buf_.empty() && duck_ >= 1.0f) return;
        const float step = 0.5f / (48000.0f * 0.008f);
        size_t n = std::min(frames, buf_.size());
        for (size_t i = 0; i < frames; ++i) {
            float v = i < n ? buf_[i] : 0.0f;
            duck_ = i < n ? std::max(0.5f, duck_ - step) : std::min(1.0f, duck_ + step);
            for (int c = 0; c < 2; ++c) {
                float& s = stereo[i * 2 + c];
                s = std::clamp(s * duck_ + v, -1.0f, 1.0f);
            }
        }
        buf_.erase(buf_.begin(), buf_.begin() + long(n));
        pending_ = buf_.size();
    }

    void clear() {
        std::lock_guard<std::mutex> lk(mu_);
        buf_.clear();
        pending_ = 0;
        duck_ = 1.0f;
    }

private:
    std::mutex mu_;
    std::deque<float> buf_;
    std::atomic<size_t> pending_{0};
    float duck_ = 1.0f;   // cuánto se deja pasar del sonido del juego (1 = todo, 0.5 mientras suena un aviso)
};

}  // namespace ds5
