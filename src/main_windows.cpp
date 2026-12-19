// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
//
// ds5haptics — el DualSense por Bluetooth en Windows como si estuviera por cable:
// háptica, gatillos adaptativos, parlante, modos PS4/Xbox, perfiles y bandeja del sistema.
//
// Envía audio de háptica (WAV, crudo s8 o señales de prueba) al mando como
// reportes HID 0x32 por el dongle Bluetooth común, sin cable USB.
//
// Basado en la investigación de SAxense — https://apps.sdore.me/SAxense
//
// Compilar (MSVC, "x64 Native Tools Command Prompt"):  build.bat
// Compilar (MinGW-w64):  g++ -std=c++17 -O2 -municode -Isrc src/main_windows.cpp -o ds5haptics.exe -lhid -lsetupapi -lwinmm -lole32 -lws2_32
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
// Winsock tiene que incluirse antes que <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#ifndef PSAPI_VERSION
#define PSAPI_VERSION 2   // K32EnumProcessModulesEx / K32GetModuleBaseNameW de kernel32
#endif
#include <psapi.h>
#include <setupapi.h>
extern "C" {
#include <hidsdi.h>
#include <hidpi.h>
}
#include <mmsystem.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <algorithm>
#include <cwctype>
#include <cctype>

#include <cstring>
#include <memory>

#include "ds5_bt_haptics.h"
#include "haptic_audio.h"
#include "haptic_live.h"
#include "wasapi_capture.h"
#include "usbip_server.h"
#include "virtual_dualsense.h"
#include "virtual_pads.h"
#include "profiles.h"
#include "tray_ui.h"
#include "i18n.h"
#include "audio_default.h"
#include "voice_queue.h"
#include "voice_chime.h"
#include "gestures.h"
#include "settings_menu.h"
#include "sim_fx.h"
#include "process_capture.h"
#include "dsx_protocol.h"
#include "dsx_udp.h"
#include "ambient_color.h"
#include "screen_capture.h"
#include "start_menu.h"

using ds5::tr;

#ifndef DS5_VERSION
#define DS5_VERSION "dev"   // GitHub Actions lo reemplaza por la versión publicada (ej. v1.0.0)
#endif
#ifdef DS5_WITH_OPUS
#include "speaker_bt.h"
#endif

#include <deque>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <thread>
#include <condition_variable>
#include <chrono>
#include <cwchar>

#ifdef _MSC_VER
#pragma comment(lib, "hid.lib")
#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "gdi32.lib")
#endif

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

static std::atomic<bool> g_stop{false};

static BOOL WINAPI onCtrl(DWORD) { g_stop = true; return TRUE; }

static std::string narrow(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string s(n > 0 ? n - 1 : 0, '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, &s[0], n, nullptr, nullptr);
    return s;
}

static std::string lastErr() {
    DWORD e = GetLastError();
    wchar_t* msg = nullptr;
    FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                   nullptr, e, 0, reinterpret_cast<LPWSTR>(&msg), 0, nullptr);
    std::string s = "error " + std::to_string(e);
    if (msg) { s += ": " + narrow(msg); LocalFree(msg); }
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
    return s;
}

// ------------------------------------------------------------------ HID ----

struct DeviceInfo {
    std::wstring path;
    USHORT vid = 0, pid = 0;
    std::wstring product;
    bool bluetooth = false;
    USHORT inLen = 0, outLen = 0, featLen = 0;
    std::wstring instanceId;   // ruta de instancia (la que usa HidHide)
};

static bool isDualSense(USHORT vid, USHORT pid) {
    return vid == 0x054C && (pid == 0x0CE6 || pid == 0x0DF2);  // DualSense / DualSense Edge
}

static std::vector<DeviceInfo> enumerateDualSense() {
    std::vector<DeviceInfo> found;
    GUID hidGuid;
    HidD_GetHidGuid(&hidGuid);
    HDEVINFO devs = SetupDiGetClassDevsW(&hidGuid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (devs == INVALID_HANDLE_VALUE) return found;

    SP_DEVICE_INTERFACE_DATA ifd{};
    ifd.cbSize = sizeof(ifd);
    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(devs, nullptr, &hidGuid, i, &ifd); ++i) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(devs, &ifd, nullptr, 0, &need, nullptr);
        if (!need) continue;
        std::vector<uint8_t> raw(need);
        auto* det = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(raw.data());
        det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        SP_DEVINFO_DATA devInfo{};
        devInfo.cbSize = sizeof(devInfo);
        if (!SetupDiGetDeviceInterfaceDetailW(devs, &ifd, det, need, nullptr, &devInfo)) continue;
        wchar_t instBuf[512] = {};
        std::wstring instanceId;
        if (SetupDiGetDeviceInstanceIdW(devs, &devInfo, instBuf, 512, nullptr)) instanceId = instBuf;

        HANDLE h = CreateFileW(det->DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;

        HIDD_ATTRIBUTES attr{};
        attr.Size = sizeof(attr);
        if (HidD_GetAttributes(h, &attr) && isDualSense(attr.VendorID, attr.ProductID)) {
            DeviceInfo di;
            di.path = det->DevicePath;
            di.instanceId = instanceId;
            di.vid = attr.VendorID;
            di.pid = attr.ProductID;
            wchar_t name[128] = {};
            if (HidD_GetProductString(h, name, sizeof(name))) di.product = name;
            PHIDP_PREPARSED_DATA pp = nullptr;
            if (HidD_GetPreparsedData(h, &pp)) {
                HIDP_CAPS caps{};
                if (HidP_GetCaps(pp, &caps) == HIDP_STATUS_SUCCESS) {
                    di.inLen = caps.InputReportByteLength;
                    di.outLen = caps.OutputReportByteLength;
                    di.featLen = caps.FeatureReportByteLength;
                }
                HidD_FreePreparsedData(pp);
            }
            std::wstring low = di.path;
            std::transform(low.begin(), low.end(), low.begin(), [](wchar_t c) { return wchar_t(std::towlower(c)); });
            // GUID del servicio HID de Bluetooth clásico, o reportes de entrada > 64 bytes
            di.bluetooth = low.find(L"00001124-0000-1000-8000-00805f9b34fb") != std::wstring::npos || di.inLen > 64;
            found.push_back(di);
        }
        CloseHandle(h);
    }
    SetupDiDestroyDeviceInfoList(devs);
    return found;
}

class HidDevice {
public:
    ~HidDevice() { close(); }

    bool open(const DeviceInfo& di) {
        info_ = di;
        h_ = CreateFileW(di.path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                         nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
        if (h_ == INVALID_HANDLE_VALUE) return false;
        wev_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        rev_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        return wev_ && rev_;
    }

    void close() {
        if (h_ != INVALID_HANDLE_VALUE) { CancelIo(h_); CloseHandle(h_); h_ = INVALID_HANDLE_VALUE; }
        if (wev_) { CloseHandle(wev_); wev_ = nullptr; }
        if (rev_) { CloseHandle(rev_); rev_ = nullptr; }
    }

    // Pedir el reporte de calibración (feature 0x05) pasa el mando del modo
    // Bluetooth "simple" (reporte 0x01) al modo completo (reporte 0x31).
    bool enableFullMode() {
        std::vector<uint8_t> buf(std::max<USHORT>(info_.featLen, 64), 0);
        buf[0] = 0x05;
        bool ok = HidD_GetFeature(h_, buf.data(), ULONG(buf.size())) != FALSE;
        // Windows guarda en cola reportes de entrada viejos (modo simple): descartarlos.
        HidD_FlushQueue(h_);
        return ok;
    }

    // Lee un reporte de entrada y devuelve su ID (0x01 = simple, 0x31 = completo), o -1.
    int readReportId(DWORD timeoutMs) {
        std::vector<uint8_t> buf(std::max<USHORT>(info_.inLen, 80), 0);
        OVERLAPPED ov{};
        ov.hEvent = rev_;
        ResetEvent(rev_);
        DWORD n = 0;
        if (!ReadFile(h_, buf.data(), DWORD(info_.inLen ? info_.inLen : buf.size()), nullptr, &ov) &&
            GetLastError() != ERROR_IO_PENDING) return -1;
        if (WaitForSingleObject(rev_, timeoutMs) != WAIT_OBJECT_0) {
            CancelIoEx(h_, &ov);
            GetOverlappedResult(h_, &ov, &n, TRUE);
            return -1;
        }
        if (!GetOverlappedResult(h_, &ov, &n, FALSE) || n == 0) return -1;
        return buf[0];
    }

    // Lee un reporte de entrada completo. Devuelve su largo, 0 si no llegó nada a tiempo, -1 si hubo error.
    int readReport(std::vector<uint8_t>& buf, DWORD timeoutMs) {
        size_t want = info_.inLen ? info_.inLen : 80;
        if (buf.size() < want) buf.resize(want);
        OVERLAPPED ov{};
        ov.hEvent = rev_;
        ResetEvent(rev_);
        DWORD n = 0;
        if (!ReadFile(h_, buf.data(), DWORD(want), nullptr, &ov) && GetLastError() != ERROR_IO_PENDING) return -1;
        if (WaitForSingleObject(rev_, timeoutMs) != WAIT_OBJECT_0) {
            CancelIoEx(h_, &ov);
            GetOverlappedResult(h_, &ov, &n, TRUE);
            return 0;
        }
        if (!GetOverlappedResult(h_, &ov, &n, FALSE)) return -1;
        return int(n);
    }

    // Pide un feature report al mando. 'out' incluye el Report ID.
    bool getFeature(uint8_t id, std::vector<uint8_t>& out) {
        out.assign(std::max<USHORT>(info_.featLen, 64), 0);
        out[0] = id;
        return HidD_GetFeature(h_, out.data(), ULONG(out.size())) != FALSE;
    }

    // Windows exige que el buffer mida OutputReportByteLength: se rellena con ceros
    // (el driver HID usa el tamaño real del Report ID según el descriptor).
    // Seguro para llamar desde varios hilos.
    bool write(const uint8_t* data, size_t len, bool useSetOutputReport, DWORD timeoutMs, DWORD* elapsedUs = nullptr) {
        std::lock_guard<std::mutex> lk(writeMu_);
        size_t total = std::max<size_t>(len, info_.outLen);
        if (scratch_.size() != total) scratch_.assign(total, 0);
        std::copy(data, data + len, scratch_.begin());
        std::fill(scratch_.begin() + len, scratch_.end(), 0);

        LARGE_INTEGER t0, t1, fq;
        QueryPerformanceCounter(&t0);
        bool ok;
        if (useSetOutputReport) {
            ok = HidD_SetOutputReport(h_, scratch_.data(), ULONG(total)) != FALSE;
        } else {
            OVERLAPPED ov{};
            ov.hEvent = wev_;
            ResetEvent(wev_);
            DWORD n = 0;
            ok = WriteFile(h_, scratch_.data(), DWORD(total), nullptr, &ov) != FALSE;
            if (!ok && GetLastError() == ERROR_IO_PENDING) {
                if (WaitForSingleObject(wev_, timeoutMs) == WAIT_OBJECT_0) {
                    ok = GetOverlappedResult(h_, &ov, &n, FALSE) != FALSE;
                } else {
                    CancelIoEx(h_, &ov);
                    GetOverlappedResult(h_, &ov, &n, TRUE);
                    SetLastError(WAIT_TIMEOUT);
                    ok = false;
                }
            }
        }
        DWORD err = ok ? 0 : GetLastError();
        QueryPerformanceCounter(&t1);
        QueryPerformanceFrequency(&fq);
        if (elapsedUs) *elapsedUs = DWORD((t1.QuadPart - t0.QuadPart) * 1000000 / fq.QuadPart);
        if (!ok) SetLastError(err);
        return ok;
    }

    const DeviceInfo& info() const { return info_; }

private:
    DeviceInfo info_;
    HANDLE h_ = INVALID_HANDLE_VALUE;
    HANDLE wev_ = nullptr, rev_ = nullptr;
    std::vector<uint8_t> scratch_;
    std::mutex writeMu_;
};

// --------------------------------------------------------- temporización ----

class PreciseClock {
public:
    PreciseClock() {
        QueryPerformanceFrequency(&freq_);
        timeBeginPeriod(1);
        timer_ = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
        hiRes_ = timer_ != nullptr;
        if (!timer_) timer_ = CreateWaitableTimerW(nullptr, TRUE, nullptr);
    }
    ~PreciseClock() { if (timer_) CloseHandle(timer_); timeEndPeriod(1); }

    long long now() const { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }
    long long ticks(double sec) const { return (long long)(sec * double(freq_.QuadPart)); }
    double toMs(long long t) const { return t * 1000.0 / double(freq_.QuadPart); }

    // Duerme con el temporizador hasta un poco antes y termina con espera activa (corta:
    // con el temporizador de alta resolución alcanzan 0,3 ms; sin él, 1,2 ms).
    void sleepUntil(long long deadline) {
        long long rem = deadline - now();
        long long margin = ticks(hiRes_ ? 0.0003 : 0.0012);
        if (rem > margin && timer_) {
            LARGE_INTEGER due;
            due.QuadPart = -(long long)((rem - margin) * 10000000LL / freq_.QuadPart);  // 100 ns relativos
            if (SetWaitableTimer(timer_, &due, 0, nullptr, nullptr, FALSE))
                WaitForSingleObject(timer_, INFINITE);
        }
        while (now() < deadline) YieldProcessor();
    }

    // Duerme 'sec' segundos SIN espera activa (para revisar algo cada tanto sin gastar CPU).
    // Con el temporizador de alta resolución se despierta con ~0,5 ms de error.
    void nap(double sec) {
        if (timer_) {
            LARGE_INTEGER due;
            due.QuadPart = -(long long)(sec * 1e7);   // 100 ns relativos
            if (SetWaitableTimer(timer_, &due, 0, nullptr, nullptr, FALSE)) { WaitForSingleObject(timer_, INFINITE); return; }
        }
        Sleep(DWORD(sec * 1000 + 0.5) ? DWORD(sec * 1000 + 0.5) : 1);
    }

private:
    LARGE_INTEGER freq_{};
    HANDLE timer_ = nullptr;
    bool hiRes_ = false;
};

// ------------------------------------------------------------- streaming ----

struct Options {
    int device = -1;
    float gain = 1.0f;
    bool setOutputReport = false;
    bool loop = false;
    bool seq = false;
    int chL = -1, chR = -1;   // -1 = automático
    bool noLightbar = false;
    bool gainSet = false;
    // Fase 2 (en vivo)
    int source = -1;          // -1 = salida predeterminada
    float lowpass = 300.0f;
    float gate = 0.01f;
    float latency = 25.0f;
    bool gateSet = false;
    bool agc = true;          // control automático de ganancia
    float level = 0.9f;       // nivel objetivo del AGC
    float agcRelease = 1000.0f;
    bool volComp = true;      // compensar el volumen de Windows
    bool noAttach = false;    // fase 3a: no ejecutar 'usbip attach' automáticamente
    bool noOutput = false;    // fase 3a: no reenviar al mando las salidas del juego (diagnóstico)
    bool lowpassSet = false;
    bool latencySet = false;
    bool stripAudioFlags = false;  // fase 3b: no reenviar los ajustes de audio del juego al mando
    bool noHaptics = false;        // fase 3b: no convertir el audio del juego en háptica
    bool fast = true;              // modo directo (predeterminado): cada reporte sale apenas hay audio
    bool speaker = false;          // mandar también el audio del parlante del mando (reporte 0x36 + Opus)
    int reportBytes = 64;          // experimental: bytes de muestras por reporte (16-64)
    int mode = -1;                 // --mode ps5|ps4|xbox: fuerza el modo (si no, lo deciden los perfiles)
    bool noTray = false;           // sin ícono en la bandeja ni estadísticas
    bool wait = false;             // esperar a que aparezca el mando en vez de salir
    bool quiet = false;            // sin línea de estado (modo en segundo plano)
    std::string logFile;           // escribir la salida en un archivo
};

static bool openDevice(const Options& opt, HidDevice& dev) {
    auto list = enumerateDualSense();
    if (list.empty()) {
        std::printf(tr("No DualSense found.\n - Is it on? Press the PS button.\n - Is it paired over Bluetooth in Windows Settings?\n - If you use HidHide: is THIS path of ds5haptics.exe allowed under 'Applications'?\n"));
        return false;
    }
    int idx = -1;
    if (opt.device >= 0) {
        if (opt.device >= int(list.size())) { std::printf(tr("--device %d does not exist (there are %zu).\n"), opt.device, list.size()); return false; }
        idx = opt.device;
    } else {
        for (size_t i = 0; i < list.size(); ++i) if (list[i].bluetooth) { idx = int(i); break; }
        if (idx < 0) {
            std::printf(tr("A DualSense is connected, but not over Bluetooth (is it on USB?). Unplug the cable.\n"));
            return false;
        }
    }
    {
        int bt = 0;
        for (const auto& d : list) bt += d.bluetooth ? 1 : 0;
        if (bt > 1)
            std::printf(tr("WARNING: %d DualSense controllers are connected over Bluetooth; ds5haptics currently uses only one.\n"), bt);
    }
    const auto& di = list[idx];
    std::printf(tr("Using [%d] %s  VID %04X PID %04X  %s  (in %u / out %u / feat %u bytes)\n"),
                idx, narrow(di.product).c_str(), di.vid, di.pid, di.bluetooth ? "Bluetooth" : "USB",
                di.inLen, di.outLen, di.featLen);
    if (!di.bluetooth) std::printf(tr("WARNING: this program is for Bluetooth; over USB, haptics go through audio.\n"));
    if (di.outLen && di.outLen < ds5::kHapticsReportSize)
        std::printf(tr("WARNING: the descriptor declares %u-byte output reports (< %zu). Report 0x32 may be rejected.\n"),
                    di.outLen, ds5::kHapticsReportSize);

    if (!dev.open(di)) {
        std::printf(tr("Could not open the controller (%s).\nClose DSX, DS4Windows or any other program that is using it.\n"), lastErr().c_str());
        return false;
    }
    if (!dev.enableFullMode()) std::printf(tr("WARNING: could not read feature report 0x05 (%s).\n"), lastErr().c_str());
    return true;
}

// Brillo de la barra de luz (brillo_luz, en %): se aplica a todos los colores que van al mando
static std::atomic<int> g_lightPct{100};
static bool g_langForced = false;   // el idioma se eligió con --lang: no se cambia desde el .ini ni el menú
static uint8_t dimLight(uint8_t v) { return uint8_t((unsigned(v) * unsigned(g_lightPct.load()) + 50) / 100); }

static void setLightbar(HidDevice& dev, const Options& opt, uint8_t r, uint8_t g, uint8_t b) {
    if (opt.noLightbar) return;
    r = dimLight(r); g = dimLight(g); b = dimLight(b);
    uint8_t rep[ds5::kMainReportSize];
    ds5::buildLightbarReport(rep, 0, r, g, b, 0x04 /* LED central */);
    if (!dev.write(rep, sizeof(rep), opt.setOutputReport, 100))
        std::printf(tr("WARNING: light bar report 0x31 failed (%s).\n"), lastErr().c_str());
}

// Fuente de muestras para el bucle de envío: entrega 64 bytes por reporte.
class HapticSource {
public:
    virtual ~HapticSource() = default;
    virtual bool next(int8_t* out64) = 0;      // false = terminó
    virtual std::string status() { return {}; }
};

class BufferSource : public HapticSource {
public:
    BufferSource(const std::vector<int8_t>& pcm, bool loop) : pcm_(pcm), loop_(loop) {}
    bool next(int8_t* out) override {
        if (pos_ >= pcm_.size()) {
            if (!loop_) return false;
            pos_ = 0;
        }
        size_t n = std::min(ds5::kSampleBytes, pcm_.size() - pos_);
        std::memset(out, 0, ds5::kSampleBytes);
        std::memcpy(out, pcm_.data() + pos_, n);
        pos_ += ds5::kSampleBytes;
        return true;
    }
private:
    const std::vector<int8_t>& pcm_;
    bool loop_;
    size_t pos_ = 0;
};

class LiveSource : public HapticSource {
public:
    LiveSource(ds5::LivePipeline& p, const ds5::LoopbackCapture& c, bool agc) : p_(p), c_(c), agc_(agc) {}
    bool next(int8_t* out) override { p_.pull(out); return true; }
    std::string status() override {
        float pk = std::min(1.0f, p_.takePeak());
        int bars = int(pk * 20 + 0.5f);
        std::string meter = std::string(size_t(bars), '#') + std::string(size_t(20 - bars), '.');
        char agc[32] = "";
        if (agc_) std::snprintf(agc, sizeof(agc), "  AGC x%-5.1f", p_.agcGain());
        char vol[40] = "";
        if (c_.muted()) std::snprintf(vol, sizeof(vol), tr("  Win MUTED"));
        else if (c_.volumeKnown()) std::snprintf(vol, sizeof(vol), "  Win %5.1f dB", c_.volumeDb());
        char b[220];
        std::snprintf(b, sizeof(b), tr(" level [%s]%s%s%s  buffer %4.1f ms  dropouts %u"),
                      meter.c_str(), pk >= 1.0f ? tr(" CLIPS") : "       ", agc, vol,
                      p_.bufferedMs(), p_.underruns());
        return b;
    }
private:
    ds5::LivePipeline& p_;
    const ds5::LoopbackCapture& c_;
    bool agc_;
};

static int stream(HidDevice& dev, HapticSource& src, const Options& opt) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    PreciseClock clk;
    ds5::HapticsReport rep;
    const long long period = clk.ticks(ds5::kReportPeriodSec);

    size_t sent = 0, failed = 0, late = 0;
    DWORD maxWriteUs = 0;
    unsigned long long sumWriteUs = 0;
    uint8_t seq = 0;
    long long next = clk.now();
    long long lastPrint = next;

    while (!g_stop) {
        int8_t chunk[ds5::kSampleBytes];
        if (!src.next(chunk)) break;
        rep.setSamples(chunk);
        if (opt.seq) rep.setSeq(seq++);

        clk.sleepUntil(next);
        DWORD us = 0;
        if (dev.write(rep.data(), rep.size(), opt.setOutputReport, 30, &us)) {
            ++sent;
            sumWriteUs += us;
            maxWriteUs = std::max(maxWriteUs, us);
        } else {
            if (failed++ == 0) std::printf(tr("\nError writing report 0x32: %s\n"), lastErr().c_str());
            if (failed > 50 && sent == 0) {
                std::printf(tr("No report could be sent. Try --setreport.\n"));
                break;
            }
        }
        next += period;
        long long now = clk.now();
        if (now - next > 3 * period) { next = now; ++late; }  // nos atrasamos: re-sincronizar
        if (now - lastPrint > clk.ticks(0.25)) {
            lastPrint = now;
            std::string st = src.status();
            if (!st.empty())
                std::printf("\r%s%s   ", st.c_str(), failed ? (tr("  failed ") + std::to_string(failed)).c_str() : "");
            else
                std::printf(tr("\r sent %zu  failed %zu  write %.2f/%.2f ms   "),
                            sent, failed, sent ? sumWriteUs / 1000.0 / sent : 0.0, maxWriteUs / 1000.0);
            std::fflush(stdout);
        }
    }

    // Silencio para que los actuadores se detengan
    int8_t zero[ds5::kSampleBytes] = {};
    for (int i = 0; i < 8; ++i) {
        rep.setSamples(zero);
        clk.sleepUntil(next);
        dev.write(rep.data(), rep.size(), opt.setOutputReport, 30);
        next += period;
    }
    std::printf(tr("\nDone: sent %zu, failed %zu, late %zu.\n"), sent, failed, late);
    return failed && !sent ? 1 : 0;
}

static int playBuffer(const std::vector<int8_t>& pcm, const Options& opt) {
    HidDevice dev;
    if (!openDevice(opt, dev)) return 1;
    setLightbar(dev, opt, 0x80, 0x00, 0xFF);  // violeta = reproduciendo archivo
    std::printf(tr("Playing %.2f s of haptics (a report every %.3f ms)%s. Ctrl+C to stop.\n"),
                pcm.size() / 2.0 / ds5::kSampleRate, ds5::kReportPeriodSec * 1000, opt.loop ? tr(" in a loop") : "");
    BufferSource src(pcm, opt.loop);
    return stream(dev, src, opt);
}

// --------------------------------------------------------------- comandos ----

static int cmdList() {
    auto list = enumerateDualSense();
    if (list.empty()) { std::printf(tr("No DualSense found.\n")); return 1; }
    for (size_t i = 0; i < list.size(); ++i) {
        const auto& d = list[i];
        std::printf("[%zu] %s  VID %04X PID %04X  %-9s  in %u  out %u  feat %u\n    %s\n", i,
                    narrow(d.product).c_str(), d.vid, d.pid, d.bluetooth ? "Bluetooth" : "USB",
                    d.inLen, d.outLen, d.featLen, narrow(d.path).c_str());
    }
    return 0;
}

static int cmdInfo(const Options& opt) {
    HidDevice dev;
    if (!openDevice(opt, dev)) return 1;
    int simple = 0, full = 0, other = 0, last = -1;
    for (int i = 0; i < 20; ++i) {
        int id = dev.readReportId(500);
        if (id < 0) break;
        last = id;
        if (id == 0x31) ++full; else if (id == 0x01) ++simple; else ++other;
    }
    if (last < 0) std::printf(tr("No input report arrived (%s). Move a stick and try again.\n"), lastErr().c_str());
    else std::printf(tr("Input reports: %d full (0x31), %d basic (0x01), %d other. Last: 0x%02X -> %s\n"),
                     full, simple, other, last,
                     last == 0x31 ? tr("full mode, OK") : last == 0x01 ? tr("still in basic mode") : "desconocido");
    setLightbar(dev, opt, 0x00, 0xFF, 0x40);
    std::printf(tr("If the light bar turned green, writing over Bluetooth works.\n"));
    return 0;
}

static int cmdSources() {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    auto outs = ds5::LoopbackCapture::listOutputs();
    if (outs.empty()) { std::printf(tr("No audio output devices found.\n")); return 1; }
    std::printf(tr("Output devices (whatever plays on them can be turned into haptics):\n"));
    for (size_t i = 0; i < outs.size(); ++i)
        std::printf("  [%zu] %s%s\n", i, narrow(outs[i].name).c_str(), outs[i].isDefault ? tr("   <- default") : "");
    return 0;
}

static int cmdLive(const Options& opt) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    std::wstring sourceId;  // vacío = seguir a la salida predeterminada
    if (opt.source >= 0) {
        auto outs = ds5::LoopbackCapture::listOutputs();
        if (opt.source >= int(outs.size())) {
            std::printf(tr("--source %d does not exist. Use 'ds5haptics sources' to see the list.\n"), opt.source);
            return 2;
        }
        sourceId = outs[size_t(opt.source)].id;
    }

    HidDevice dev;
    if (!openDevice(opt, dev)) return 1;
    setLightbar(dev, opt, 0xFF, 0x50, 0x00);  // naranja = modo en vivo

    ds5::LiveConfig cfg;
    cfg.agc = opt.agc;
    cfg.level = opt.level;
    cfg.agcReleaseMs = opt.agcRelease;
    // Con AGC el nivel ya queda fijo en --level; sin AGC se usa la ganancia clásica.
    cfg.gain = opt.gainSet ? opt.gain : (opt.agc ? 1.0f : 2.0f);
    // Con AGC la compuerta va más baja: el volumen de entrada puede ser mucho menor.
    cfg.gate = opt.gateSet ? opt.gate : (opt.agc ? 0.001f : 0.01f);
    cfg.lowpassHz = opt.lowpass;
    cfg.latencyMs = opt.latency;
    auto pipe = std::make_unique<ds5::LivePipeline>(cfg);

    ds5::LoopbackCapture capture;
    bool ok = capture.start(
        sourceId, opt.chL, opt.chR, opt.volComp,
        [&pipe](const float* f, size_t n, unsigned rate) { pipe->feed(f, n, rate); },
        [](const std::string& msg) { std::printf("\n%s\n", msg.c_str()); });
    if (!ok) {
        std::printf(tr("Could not capture audio from the selected output.\n"));
        return 1;
    }
    if (cfg.agc)
        std::printf(tr("Fixed intensity at %.0f%% (AGC) | Windows volume %s | extra gain %.2f\n"),
                    cfg.level * 100, opt.volComp ? "compensado" : tr("not compensated"), cfg.gain);
    else
        std::printf(tr("Gain %.2f (AGC off) | Windows volume %s\n"), cfg.gain,
                    opt.volComp ? "compensado" : tr("not compensated"));
    std::printf(tr("Low-pass %s | gate %.3f | pre-buffer %.0f ms\n"),
                cfg.lowpassHz > 0 ? (std::to_string(int(cfg.lowpassHz)) + " Hz").c_str() : tr("off"),
                cfg.gate, cfg.latencyMs);
    std::printf(tr("Play music, a video or a game. Ctrl+C to stop.\n"));

    LiveSource src(*pipe, capture, cfg.agc);
    int rc = stream(dev, src, opt);
    capture.stop();
    return rc;
}

// ------------------------------------------------------- fase 3a: virtual ----

static std::string hexBytes(const uint8_t* d, size_t n) {
    std::string r;
    char b[4];
    for (size_t i = 0; i < n; ++i) {
        std::snprintf(b, sizeof(b), "%02X", d[i]);
        if (i) r += (i % 16 == 0) ? "\n      " : " ";
        r += b;
    }
    return r;
}

// Busca usbip.exe (cliente de usbip-win2) en el PATH y en las carpetas habituales.
static std::wstring findUsbip() {
    wchar_t buf[MAX_PATH];
    if (SearchPathW(nullptr, L"usbip.exe", nullptr, MAX_PATH, buf, nullptr)) return buf;
    const wchar_t* vars[] = {L"ProgramFiles", L"ProgramW6432"};
    const wchar_t* dirs[] = {L"\\USBip\\usbip.exe", L"\\usbip-win2\\usbip.exe", L"\\usbip\\usbip.exe"};
    for (auto v : vars) {
        wchar_t base[MAX_PATH];
        DWORD n = GetEnvironmentVariableW(v, base, MAX_PATH);
        if (!n || n >= MAX_PATH) continue;
        for (auto d : dirs) {
            std::wstring p = std::wstring(base) + d;
            if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES) return p;
        }
    }
    return {};
}

// Ejecuta un programa, captura su salida y devuelve el código de salida (-1 si no arrancó).
static int runProgram(const std::wstring& exe, const std::wstring& args, std::string& output, DWORD timeoutMs) {
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return -1;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = wr;
    si.hStdError = wr;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    PROCESS_INFORMATION pi{};
    std::wstring cmd = L"\"" + exe + L"\" " + args;
    std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back(0);
    BOOL ok = CreateProcessW(nullptr, cmdBuf.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(wr);
    if (!ok) { CloseHandle(rd); return -1; }
    std::thread reader([&] {
        char b[512];
        DWORD n;
        while (ReadFile(rd, b, sizeof(b), &n, nullptr) && n) output.append(b, n);
    });
    if (WaitForSingleObject(pi.hProcess, timeoutMs) != WAIT_OBJECT_0) TerminateProcess(pi.hProcess, 1);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    reader.join();
    CloseHandle(rd);
    return int(code);
}

// ------------------------------------------------- segundo plano / inicio ----

static const wchar_t* kStopEventName = L"Local\\ds5haptics-stop";
static const wchar_t* kInstanceMutexName = L"Local\\ds5haptics-virtual";
static const wchar_t* kRunKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static const wchar_t* kRunValue = L"ds5haptics";

static std::wstring selfPath() {
    wchar_t buf[MAX_PATH * 2];
    DWORD n = GetModuleFileNameW(nullptr, buf, DWORD(sizeof(buf) / sizeof(buf[0])));
    return std::wstring(buf, n);
}
static std::wstring selfDir() {
    std::wstring p = selfPath();
    size_t k = p.find_last_of(L"\\/");
    return k == std::wstring::npos ? L"." : p.substr(0, k);
}
static std::wstring widen(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring w(n > 0 ? n - 1 : 0, L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], n);
    return w;
}

// Lanza 'ds5haptics virtual --speaker --wait' sin ninguna ventana y con registro en archivo.
static int cmdBackground(const std::vector<std::string>& extra) {
    std::wstring log = selfDir() + L"\\ds5haptics.log";
    std::wstring args = L"virtual --speaker --wait --log \"" + log + L"\"";
    for (auto& e : extra) args += L" \"" + widen(e) + L"\"";
    std::wstring cmd = L"\"" + selfPath() + L"\" " + args;
    std::vector<wchar_t> buf(cmd.begin(), cmd.end());
    buf.push_back(0);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(nullptr, buf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
                        nullptr, selfDir().c_str(), &si, &pi)) {
        std::printf(tr("Could not start in the background (%s).\n"), lastErr().c_str());
        return 1;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    std::printf(tr("ds5haptics is running in the background (no window).\nLog: %s\nTo stop it: ds5haptics stop\n"), narrow(log).c_str());
    return 0;
}

// Sin argumentos y con doble clic (o desde el acceso directo del menú Inicio): si no está
// corriendo, arranca en segundo plano; si ya corre, lo avisa. La ventana de consola se oculta.
static int cmdOpen() {
    HWND con = GetConsoleWindow();
    if (con) ShowWindow(con, SW_HIDE);
    HANDLE m = OpenMutexW(SYNCHRONIZE, FALSE, kInstanceMutexName);
    if (m) {
        CloseHandle(m);
        MessageBoxW(nullptr,
                    ds5::trw(L"ds5haptics is already running.\nLook for the controller icon next to the clock."),
                    L"ds5haptics", MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
        return 0;
    }
    return cmdBackground({});
}

static int cmdStop() {
    HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, kStopEventName);
    if (!ev) { std::printf(tr("ds5haptics is not running.\n")); return 1; }
    SetEvent(ev);
    CloseHandle(ev);
    std::printf(tr("ds5haptics was asked to stop.\n"));
    return 0;
}

static bool autostartIsOn() {
    HKEY key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRunKey, 0, KEY_READ, &key) != ERROR_SUCCESS) return false;
    bool on = RegQueryValueExW(key, kRunValue, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS;
    RegCloseKey(key);
    return on;
}

static bool autostartSet(bool on) {
    HKEY key;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kRunKey, 0, nullptr, 0, KEY_WRITE, nullptr, &key, nullptr) != ERROR_SUCCESS)
        return false;
    bool ok;
    if (on) {
        std::wstring v = L"\"" + selfPath() + L"\" background";
        ok = RegSetValueExW(key, kRunValue, 0, REG_SZ, reinterpret_cast<const BYTE*>(v.c_str()),
                            DWORD((v.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
    } else {
        LONG r = RegDeleteValueW(key, kRunValue);
        ok = r == ERROR_SUCCESS || r == ERROR_FILE_NOT_FOUND;
    }
    RegCloseKey(key);
    return ok;
}

static int cmdAutostart(const std::string& what) {
    HKEY key;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kRunKey, 0, nullptr, 0, KEY_READ | KEY_WRITE, nullptr, &key, nullptr) != ERROR_SUCCESS) {
        std::printf(tr("Could not open the registry.\n"));
        return 1;
    }
    int rc = 0;
    if (what == "on") {
        std::wstring v = L"\"" + selfPath() + L"\" background";
        rc = RegSetValueExW(key, kRunValue, 0, REG_SZ, reinterpret_cast<const BYTE*>(v.c_str()),
                            DWORD((v.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS ? 0 : 1;
        std::printf(rc ? tr("Could not enable start with Windows.\n")
                       : tr("Done: ds5haptics now starts by itself when you sign in to Windows (no window).\nIf you move the program to another folder, run this again.\n"));
    } else if (what == "off") {
        LONG r = RegDeleteValueW(key, kRunValue);
        rc = (r == ERROR_SUCCESS || r == ERROR_FILE_NOT_FOUND) ? 0 : 1;
        std::printf(rc ? tr("Could not disable start with Windows.\n") : tr("Start with Windows disabled.\n"));
    } else {
        wchar_t buf[1024];
        DWORD size = sizeof(buf), type = 0;
        if (RegQueryValueExW(key, kRunValue, nullptr, &type, reinterpret_cast<BYTE*>(buf), &size) == ERROR_SUCCESS)
            std::printf(tr("Start with Windows: ON\n  %s\n"), narrow(buf).c_str());
        else
            std::printf(tr("Start with Windows: off\n"));
    }
    RegCloseKey(key);
    return rc;
}

static std::wstring findHidHideCli() {
    const wchar_t* vars[] = {L"ProgramFiles", L"ProgramW6432"};
    const wchar_t* rel[] = {L"\\Nefarius Software Solutions\\HidHide\\HidHideCLI.exe",
                            L"\\Nefarius Software Solutions\\HidHide\\x64\\HidHideCLI.exe"};
    for (auto v : vars) {
        wchar_t base[MAX_PATH];
        DWORD n = GetEnvironmentVariableW(v, base, MAX_PATH);
        if (!n || n >= MAX_PATH) continue;
        for (auto r : rel) {
            std::wstring p = std::wstring(base) + r;
            if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES) return p;
        }
    }
    return {};
}

// Autoriza este programa en HidHide, oculta el DualSense Bluetooth y activa el ocultamiento.
static int cmdHidHideSetup() {
    std::wstring cli = findHidHideCli();
    if (cli.empty()) { std::printf(tr("HidHide is not installed (HidHideCLI.exe not found).\n")); return 1; }
    std::wstring args = L"--app-reg \"" + selfPath() + L"\"";
    int hidden = 0;
    for (const auto& d : enumerateDualSense()) {
        if (!d.bluetooth || d.instanceId.empty()) continue;
        args += L" --dev-hide \"" + d.instanceId + L"\"";
        std::printf(tr("Hiding from games: %s\n"), narrow(d.instanceId).c_str());
        ++hidden;
    }
    if (!hidden) {
        std::printf(tr("The DualSense was not found over Bluetooth: turn it on (PS button) and run 'ds5haptics hidhide-setup' again.\nThe program is allowed in HidHide anyway.\n"));
    }
    args += L" --cloak-on";
    std::string out;
    int rc = runProgram(cli, args, out, 20000);
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
    if (!out.empty()) std::printf("HidHide: %s\n", out.c_str());
    if (rc != 0) {
        std::printf(tr("HidHideCLI exited with code %d. Close the HidHide configuration window if it is open\nand try again, or set it up by hand (README).\n"), rc);
        return 1;
    }
    std::printf(tr("Done: program allowed in HidHide (%s)%s.\n"), narrow(selfPath()).c_str(),
                hidden ? tr(", Bluetooth controller hidden and hiding enabled") : "");
    std::printf(tr("Turn the controller off and on once for the change to take effect.\n"));
    return hidden ? 0 : 2;
}

// ------------------------------------------------------- perfiles por juego ----

static std::wstring iniPath() { return selfDir() + L"\\ds5haptics.ini"; }

// Crea ds5haptics.ini con valores por defecto si no existe.
// Si es de una versión anterior, le agrega al final las opciones nuevas (modo, bateria_baja).
static void ensureIni() {
    std::wstring p = iniPath();
    if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES) {
        std::string text;
        if (FILE* r = _wfopen(p.c_str(), L"rb")) {
            char buf[4096];
            size_t n;
            while ((n = std::fread(buf, 1, sizeof(buf), r)) > 0) text.append(buf, n);
            std::fclose(r);
        }
        if (text.empty()) return;
        const std::string low = ds5::ProfileSet::lower(text);
        // Un .ini en inglés (creado por esta versión) ya trae todo
        const bool englishIni = low.find("low_battery") != std::string::npos;
        const bool need1 = !englishIni && low.find("bateria_baja") == std::string::npos;
        const bool need2 = !englishIni && low.find("xbox_automatico") == std::string::npos;
        const bool need3 = low.find("idioma") == std::string::npos && low.find("language") == std::string::npos;
        const bool need4 = low.find("restaurar_audio") == std::string::npos && low.find("restore_audio") == std::string::npos;
        const bool need5 = low.find("espera_automatico") == std::string::npos && low.find("auto_wait") == std::string::npos;
        const bool need6 = low.find("ahorro_bateria") == std::string::npos && low.find("battery_saver") == std::string::npos;
        if (!need1 && !need2 && !need3 && !need4 && !need5 && !need6) return;
        if (FILE* a = _wfopen(p.c_str(), L"ab")) {
            if (need1) std::fputs(ds5::kIniUpgradeBlock, a);
            if (need2) std::fputs(ds5::kIniUpgradeBlock2, a);
            if (need3) std::fputs(ds5::kIniUpgradeBlock3, a);
            if (need4) std::fputs(ds5::kIniUpgradeBlock4, a);
            if (need5) std::fputs(ds5::kIniUpgradeBlock5, a);
            if (need6) std::fputs(ds5::kIniUpgradeBlock6, a);
            std::fclose(a);
        }
        return;
    }
    FILE* f = _wfopen(p.c_str(), L"wb");
    if (!f) return;
    std::fputs(ds5::defaultIni(), f);
    std::fclose(f);
}

static bool appendIni(const std::string& block) {
    FILE* a = _wfopen(iniPath().c_str(), L"ab");
    if (!a) return false;
    std::fputs(block.c_str(), a);
    std::fclose(a);
    return true;
}

// Reemplaza ds5haptics.ini entero (menú de ajustes). Se escribe en un archivo aparte y se
// renombra, para que nunca quede a medio escribir.
static bool writeIni(const std::string& text) {
    const std::wstring p = iniPath(), tmp = p + L".tmp";
    FILE* f = _wfopen(tmp.c_str(), L"wb");
    if (!f) return false;
    const bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
    if (std::fclose(f) != 0 || !ok) { DeleteFileW(tmp.c_str()); return false; }
    if (!MoveFileExW(tmp.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    return true;
}

static bool readIni(std::string& text, FILETIME& mtime) {
    HANDLE h = CreateFileW(iniPath().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    FILETIME c, a;
    GetFileTime(h, &c, &a, &mtime);
    char buf[16384];
    DWORD n = 0;
    text.clear();
    while (ReadFile(h, buf, sizeof(buf), &n, nullptr) && n) text.append(buf, n);
    CloseHandle(h);
    return true;
}

// Nombre del .exe de la ventana en primer plano (ej. "PhantomBladeZero.exe").
// 'fullscreen' indica si la ventana cubre todo el monitor (como los juegos).
static std::string foregroundExe(bool* fullscreen = nullptr, DWORD* pidOut = nullptr) {
    HWND w = GetForegroundWindow();
    if (fullscreen) *fullscreen = false;
    if (pidOut) *pidOut = 0;
    if (!w) return {};
    if (fullscreen) {
        RECT wr{};
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetWindowRect(w, &wr) && GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi))
            *fullscreen = wr.left <= mi.rcMonitor.left && wr.top <= mi.rcMonitor.top &&
                          wr.right >= mi.rcMonitor.right && wr.bottom >= mi.rcMonitor.bottom;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (!pid || pid == GetCurrentProcessId()) return {};
    if (pidOut) *pidOut = pid;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return {};
    wchar_t buf[MAX_PATH * 2];
    DWORD n = DWORD(sizeof(buf) / sizeof(buf[0]));
    std::wstring name;
    if (QueryFullProcessImageNameW(h, 0, buf, &n)) {
        name.assign(buf, n);
        size_t k = name.find_last_of(L"\\/");
        if (k != std::wstring::npos) name = name.substr(k + 1);
    }
    CloseHandle(h);
    return narrow(name);
}

// ¿Sigue abierto el proceso? (para volver al modo general cuando se cierra el juego)
constexpr DWORD STILL_ACTIVE_CODE = 259;
static bool processAlive(DWORD pid) {
    if (!pid) return false;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    // Algunos juegos con antitrampas no dejan consultarlos: "acceso denegado" = sigue abierto
    if (!h) return GetLastError() == ERROR_ACCESS_DENIED;
    DWORD code = 0;
    bool alive = GetExitCodeProcess(h, &code) && code == STILL_ACTIVE_CODE;
    CloseHandle(h);
    return alive;
}

// ¿El proceso cargó una librería de mandos (XInput, DirectInput, GameInput)? Un juego que no
// usa el DualSense pero sí mandos de Xbox la carga; un reproductor de video no.
// Si no se puede mirar (antitrampas), se asume que sí.
static bool usesGamepadApi(DWORD pid) {
    HANDLE h = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!h) return true;
    std::vector<HMODULE> mods(1024);
    DWORD need = 0;
    bool found = false, ok = false;
    if (K32EnumProcessModulesEx(h, mods.data(), DWORD(mods.size() * sizeof(HMODULE)), &need, LIST_MODULES_ALL)) {
        ok = true;
        size_t n = std::min<size_t>(mods.size(), need / sizeof(HMODULE));
        for (size_t i = 0; i < n && !found; ++i) {
            wchar_t name[MAX_PATH];
            if (!K32GetModuleBaseNameW(h, mods[i], name, MAX_PATH)) continue;
            std::string m = ds5::ProfileSet::lower(narrow(name));
            found = m.rfind("xinput", 0) == 0 || m == "dinput8.dll" || m == "dinput.dll" ||
                    m == "gameinput.dll" || m == "windows.gaming.input.dll";
        }
    }
    CloseHandle(h);
    return ok ? found : true;
}

// Hace cuántos milisegundos arrancó el proceso (0 si no se sabe)
static unsigned long long processAgeMs(DWORD pid) {
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return 0;
    FILETIME created{}, exited{}, kernel{}, user{}, now{};
    unsigned long long age = 0;
    if (GetProcessTimes(h, &created, &exited, &kernel, &user)) {
        GetSystemTimeAsFileTime(&now);
        auto u = [](const FILETIME& f) { return (unsigned long long)f.dwHighDateTime << 32 | f.dwLowDateTime; };
        if (u(now) > u(created)) age = (u(now) - u(created)) / 10000;
    }
    CloseHandle(h);
    return age;
}

// Procesos que no son juegos (escritorio, navegadores, videos, launchers): no cambian el perfil
static bool ignoredForeground(const std::string& exe) {
    return ds5::isNonGameApp(exe);
}

// Muestra la batería del mando (sirve también con ds5haptics corriendo en segundo plano).
static int cmdBattery(const Options& opt) {
    HidDevice dev;
    if (!openDevice(opt, dev)) return 1;
    std::vector<uint8_t> buf;
    for (int i = 0; i < 300; ++i) {
        int n = dev.readReport(buf, 200);
        uint8_t usb[64];
        if (n > 0 && ds5::btInputToUsb(buf.data(), size_t(n), usb)) {
            ds5::BatteryInfo b = ds5::parseBattery(usb);
            std::printf(tr("Controller battery: %d%%%s\n"), b.percent,
                        b.full ? tr(" (fully charged)") : b.charging ? tr(" (charging)") : "");
            return 0;
        }
    }
    std::printf(tr("Could not read the battery (the controller sent no full reports).\n"));
    return 1;
}

static int cmdConfig() {
    ensureIni();
    std::wstring p = iniPath();
    std::printf(tr("Per-game profiles: %s\n"), narrow(p).c_str());
    std::wstring cmd = L"notepad.exe \"" + p + L"\"";
    std::vector<wchar_t> buf(cmd.begin(), cmd.end());
    buf.push_back(0);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(nullptr, buf.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        std::printf(tr("Opened in Notepad. Changes apply by themselves when you save.\n"));
    } else {
        std::printf(tr("Open it with Notepad yourself.\n"));
    }
    return 0;
}

// Verifica que el mando Bluetooth siga oculto en HidHide. Si al reconectarse Windows le dio
// otra ruta de instancia, HidHide ya no lo oculta y el juego podría leer el mando real.
static std::string ensureHiddenInHidHide(const std::wstring& instanceId) {
    if (instanceId.empty()) return tr("no instance path");
    std::wstring cli = findHidHideCli();
    if (cli.empty()) return tr("HidHide not installed");
    std::string out;
    if (runProgram(cli, L"--dev-list", out, 10000) != 0) return tr("could not query HidHide");
    std::string want = narrow(instanceId), hay = out;
    auto lower = [](std::string& x) { for (auto& ch : x) ch = char(std::tolower((unsigned char)ch)); };
    lower(want);
    lower(hay);
    // HidHideCLI puede escapar las barras en JSON: comparar también con barras dobles
    std::string wantEsc;
    for (char ch : want) { wantEsc += ch; if (ch == '\\') wantEsc += '\\'; }
    if (hay.find(want) != std::string::npos || hay.find(wantEsc) != std::string::npos) return tr("already hidden");
    std::string out2;
    int rc = runProgram(cli, L"--dev-hide \"" + instanceId + L"\" --cloak-on", out2, 10000);
    return rc == 0 ? tr("was NOT hidden: hidden now (") + narrow(instanceId) + ")"
                   : tr("is NOT hidden and could not be hidden (is the HidHide window open?)");
}

static int cmdVirtual(const Options& opt) {
    // Una sola instancia (el puerto 3240 y el mando no se pueden compartir)
    HANDLE instance = CreateMutexW(nullptr, TRUE, kInstanceMutexName);
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        std::printf(tr("ds5haptics is already running (maybe in the background). To stop it: ds5haptics stop\n"));
        if (instance) CloseHandle(instance);
        return 1;
    }
    // 'ds5haptics stop' señala este evento
    HANDLE stopEvent = CreateEventW(nullptr, TRUE, FALSE, kStopEventName);
    std::thread stopWatcher([stopEvent] {
        while (!g_stop) {
            if (stopEvent && WaitForSingleObject(stopEvent, 200) == WAIT_OBJECT_0) g_stop = true;
            else if (!stopEvent) Sleep(200);
        }
    });
    struct Cleanup {
        std::thread& w; HANDLE ev; HANDLE mx;
        ~Cleanup() { g_stop = true; if (w.joinable()) w.join(); if (ev) CloseHandle(ev); if (mx) { ReleaseMutex(mx); CloseHandle(mx); } }
    } cleanup{stopWatcher, stopEvent, instance};

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { std::printf(tr("Could not start Winsock.\n")); return 1; }
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);   // para el audio de Windows (restaurar la salida)
    // Acceso directo en el menú Inicio, para volver a abrirlo después de "Salir" sin reiniciar
    if (!ds5::startmenu::exists() &&
        ds5::startmenu::create(selfPath(), selfDir(), ds5::trw(L"DualSense over Bluetooth with haptics")))
        std::printf(tr("Created the \"ds5haptics\" shortcut in the Start menu (to open it again).\n"));

    // Opciones de [general] que se usan antes de cargar los perfiles (se actualizan al recargar)
    std::atomic<bool> voiceOn{true}, restoreAudioOn{true}, saverOn{true};
    // Luz según la pantalla: el hilo de la luz la aplica mientras ambientWanted (juego abierto)
    std::atomic<bool> ambientWanted{false}, ambientActive{false}, lightRhythmOn{true};
    std::atomic<float> lightPulse{0.0f};   // intensidad de la háptica del momento (para el ritmo)
    std::atomic<float> voiceVolume{2.0f};
    std::atomic<bool> shakeOn{true}, micStatsOn{true}, dsxOn{true}, menuOn{true};
    std::string statsHotkey;
    {
        ensureIni();
        std::string text;
        FILETIME t{};
        if (readIni(text, t)) {
            ds5::ProfileSet p0 = ds5::ProfileSet::parse(text);
            voiceOn = p0.voice;
            voiceVolume = p0.voiceVolume;
            restoreAudioOn = p0.restoreAudio;
            saverOn = p0.batterySaver;
            g_lightPct = p0.lightBrightness;
            shakeOn = p0.shake;
            micStatsOn = p0.micButtonStats;
            menuOn = p0.settingsMenu;
            statsHotkey = p0.statsHotkey;
            dsxOn = p0.dsxMods;
        }
    }
    ds5::AudioDefaultGuard audioGuard;
    audioGuard.snapshot();   // la salida y el micrófono de antes de que aparezca el mando

    if (opt.wait) {
        bool told = false;
        while (!g_stop) {
            bool found = false;
            for (const auto& d : enumerateDualSense()) found |= d.bluetooth;
            if (found) break;
            if (!told) { std::printf(tr("Waiting for you to turn on the DualSense (PS button)...\n")); std::fflush(stdout); told = true; }
            Sleep(2000);
        }
        if (g_stop) return 0;
    }

    HidDevice dev;
    if (!openDevice(opt, dev)) return 1;
    setLightbar(dev, opt, 0x00, 0x30, 0xFF);  // azul = modo mando virtual
    if (!findHidHideCli().empty())
        std::printf("HidHide: %s.\n", ensureHiddenInHidHide(dev.info().instanceId).c_str());

    // Features que los juegos piden al empezar: se leen una vez del mando real
    std::mutex featMu;
    std::map<uint8_t, std::vector<uint8_t>> featCache;
    for (uint8_t id : {uint8_t(0x05), uint8_t(0x09), uint8_t(0x20)}) {
        std::vector<uint8_t> f;
        if (dev.getFeature(id, f)) featCache[id] = f;
        else std::printf(tr("WARNING: could not read feature report 0x%02X from the controller.\n"), id);
    }

    // El mando real puede desconectarse y volver: se protege con un candado
    // (lectura compartida para escribir/pedir features; exclusiva para reabrirlo).
    std::shared_mutex devMu;
    std::atomic<uint8_t> outSeq{0};
    std::atomic<unsigned> outErrors{0};
    std::atomic<unsigned> outLogged{0};
    std::atomic<bool> btLost{false};
    std::mutex logMu;
    std::map<uint8_t, bool> featLogged;
    ds5::VirtualDualSense::Callbacks cb;
    cb.getFeature = [&](uint8_t id, std::vector<uint8_t>& out) {
        bool cached = false;
        {
            std::lock_guard<std::mutex> lk(featMu);
            auto it = featCache.find(id);
            if (it != featCache.end()) { out = it->second; cached = true; }
        }
        bool ok = cached;
        if (!cached) {
            std::shared_lock<std::shared_mutex> lk(devMu);
            ok = !btLost && dev.getFeature(id, out);
        }
        std::lock_guard<std::mutex> lk(logMu);
        if (!featLogged[id]) {
            featLogged[id] = true;
            std::printf(tr("\n[diag] The game requested feature report 0x%02X: %s\n"), id,
                        cached ? tr("answered from cache") : ok ? tr("read from the controller") : tr("NOT available"));
        }
        return ok;
    };
    // Las salidas del juego configuran el mando por partes (luces, gatillos, audio) y casi
    // siempre una sola vez. Se guardan las más recientes para volver a mandarlas si el mando
    // se apaga y se prende (al reconectarse arranca "de fábrica").
    // Se guarda la última salida de cada "tipo" (según qué partes declara que cambia: luces,
    // gatillos, audio...), así un ajuste que el juego mandó una sola vez (el LED del medio)
    // no se pierde aunque después mande miles de ajustes de gatillos.
    // Perfil por juego en uso (lo actualiza el bucle principal; lo leen los callbacks)
    std::atomic<float> profSpeakerGain{1.0f}, profHapticGain{1.0f};
    std::atomic<bool> profMaxVolume{false};
    std::atomic<int> lastGameVolume{-1};     // volumen del parlante que pidió el juego (-1 = ninguno)
    std::atomic<int> lastGameAudioCtl{-1};   // y por dónde pidió que salga el sonido (-1 = no lo dijo)
    std::atomic<int> trigR{-1}, trigL{-1};   // modo de efecto de los gatillos que pidió el juego
    // Batería: con poca carga, el LED del micrófono queda pulsando
    std::atomic<int> lowBatteryPct{15};
    std::atomic<bool> micPulsing{false};
    std::atomic<int> batteryPct{-1};
    std::atomic<bool> batteryCharging{false};
    std::mutex histMu;
    std::map<uint32_t, std::pair<uint64_t, std::vector<uint8_t>>> outByKind;
    uint64_t outCounter = 0;
    // own = color propio de la luz según la pantalla (no se descarta)
    auto forwardOutput = [&](const uint8_t* usb, size_t len, bool own = false) -> bool {
        uint8_t bt[ds5::kMainReportSize];
        if (!ds5::usbOutputToBt(usb, len, outSeq++, bt)) return false;
        // Con la luz según la pantalla, los colores que manda el juego (o un mod) no se aplican
        if (!own && ambientActive && (bt[4] & 0x04)) {
            bt[4] &= uint8_t(~0x04);
            uint32_t crc = ds5::crc32_bt(bt, ds5::kMainReportSize - 4);
            bt[74] = uint8_t(crc); bt[75] = uint8_t(crc >> 8); bt[76] = uint8_t(crc >> 16); bt[77] = uint8_t(crc >> 24);
        }
        // valid_flag0: 0x20 = el reporte trae el volumen del parlante (byte 6 por USB);
        // 0x80 = trae el control de audio (byte 8: por dónde sale el sonido).
        // Los reportes propios (own) no cuentan como "lo que pidió el juego".
        if (!own && len > 8 && (usb[1] & 0x80)) lastGameAudioCtl = usb[8];
        if (len > 6 && (usb[1] & 0x20)) {
            const int vol = usb[6];
            if (!own && lastGameVolume.exchange(vol) != vol) {
                std::lock_guard<std::mutex> lg(logMu);
                std::printf(tr("\n[diag] The game set the controller speaker volume to %d (0x%02X)%s\n"), vol, vol,
                            profMaxVolume ? tr(" -> forced to maximum by the profile") : "");
            }
            if (profMaxVolume && bt[3 + 5] != 0x64) {
                bt[3 + 5] = 0x64;   // máximo
                uint32_t crc = ds5::crc32_bt(bt, ds5::kMainReportSize - 4);
                bt[74] = uint8_t(crc); bt[75] = uint8_t(crc >> 8); bt[76] = uint8_t(crc >> 16); bt[77] = uint8_t(crc >> 24);
            }
        }
        if (opt.stripAudioFlags) {
            // valid_flag0: quitar selección de háptica y ajustes de volumen/ruta de audio
            bt[3] &= uint8_t(~(0x02 | 0x10 | 0x20 | 0x40 | 0x80));
            uint32_t crc = ds5::crc32_bt(bt, ds5::kMainReportSize - 4);
            bt[74] = uint8_t(crc); bt[75] = uint8_t(crc >> 8); bt[76] = uint8_t(crc >> 16); bt[77] = uint8_t(crc >> 24);
        }
        // Brillo de la luz (brillo_luz): valid_flag1 bit 0x04 = el reporte trae color (bytes 45..47 por USB)
        if (g_lightPct.load() < 100 && (bt[4] & 0x04)) {
            bt[47] = dimLight(bt[47]); bt[48] = dimLight(bt[48]); bt[49] = dimLight(bt[49]);
            uint32_t crc = ds5::crc32_bt(bt, ds5::kMainReportSize - 4);
            bt[74] = uint8_t(crc); bt[75] = uint8_t(crc >> 8); bt[76] = uint8_t(crc >> 16); bt[77] = uint8_t(crc >> 24);
        }
        // Batería baja: si el juego cambia el LED del micrófono, sigue pulsando igual
        if (micPulsing && (bt[3 + 1] & 0x01) && bt[3 + 8] != 2) {
            bt[3 + 8] = 2;
            uint32_t crc = ds5::crc32_bt(bt, ds5::kMainReportSize - 4);
            bt[74] = uint8_t(crc); bt[75] = uint8_t(crc >> 8); bt[76] = uint8_t(crc >> 16); bt[77] = uint8_t(crc >> 24);
        }
        std::shared_lock<std::shared_mutex> lk(devMu);
        if (btLost) return false;
        return dev.write(bt, sizeof(bt), opt.setOutputReport, 30);
    };
    cb.output = [&](const uint8_t* usb, size_t len) {
        // valid_flag0: 0x04 gatillo derecho, 0x08 gatillo izquierdo (modo en los bytes 11 y 22)
        if (len > 22 && usb[0] == 0x02) {
            if (usb[1] & 0x04) trigR = usb[11];
            if (usb[1] & 0x08) trigL = usb[22];
        }
        unsigned k = outLogged++;
        if (k < 5) {
            std::lock_guard<std::mutex> lk(logMu);
            std::printf(tr("\n[diag] Game output #%u (%zu bytes)%s:\n      %s\n"), k + 1, len,
                        opt.noOutput ? tr(" — NOT forwarded (--no-output)") : "",
                        hexBytes(usb, std::min<size_t>(len, 48)).c_str());
        }
        if (len >= 40) {
            std::lock_guard<std::mutex> lk(histMu);
            // Tipo = banderas de validez: valid_flag0, valid_flag1 y valid_flag2
            uint32_t kind = uint32_t(usb[1]) | (uint32_t(usb[2]) << 8) | (uint32_t(usb[39]) << 16);
            outByKind[kind] = {++outCounter, std::vector<uint8_t>(usb, usb + len)};
            if (outByKind.size() > 64) {          // protección: quitar el tipo más viejo
                auto oldest = outByKind.begin();
                for (auto it = outByKind.begin(); it != outByKind.end(); ++it)
                    if (it->second.first < oldest->second.first) oldest = it;
                outByKind.erase(oldest);
            }
        }
        if (opt.noOutput) return;
        if (!forwardOutput(usb, len) && !btLost) {
            if (outErrors++ == 0) {
                std::lock_guard<std::mutex> lg(logMu);
                std::printf(tr("\n[diag] Error forwarding the output to the controller: %s\n"), lastErr().c_str());
            }
        }
    };
    // Volver a mandar al mando todo lo que configuró el juego (en el mismo orden)
    auto replayGameState = [&]() -> size_t {
        std::vector<std::pair<uint64_t, std::vector<uint8_t>>> copy;
        {
            std::lock_guard<std::mutex> lk(histMu);
            for (const auto& kv : outByKind) copy.push_back(kv.second);
        }
        if (opt.noOutput) return 0;
        std::sort(copy.begin(), copy.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        for (auto& e : copy) {
            auto& v = e.second;
            v[3] = v[4] = 0;   // motores de vibración clásica: no repetir una vibración vieja
            forwardOutput(v.data(), v.size());
            Sleep(4);
        }
        return copy.size();
    };
    cb.setFeature = [&](uint8_t id, const uint8_t* d, size_t len) {
        std::lock_guard<std::mutex> lk(logMu);
        std::printf(tr("\n[diag] The game tried to write feature report 0x%02X (%zu bytes), ignored:\n      %s\n"),
                    id, len, hexBytes(d, std::min<size_t>(len, 48)).c_str());
    };
    cb.log = [&](const std::string& m) {
        std::lock_guard<std::mutex> lg(logMu);
        std::printf("\n%s\n", m.c_str());
    };

    // Sonidos de aviso: se piden desde cualquier hilo y los manda un hilo aparte
    // Avisos por el parlante del mando: sonidos cortos (voice_chime.h)
    enum SayKind { kSayOn = 0, kSayMode = 1, kSayBattery = 2, kSayDesktop = 3, kSayMenuOpen = 4, kSayMenuClose = 5,
                   kSayTick = 6 };   // "toc" al cambiar un volumen: arg = volumen en diezmilésimas; suena aunque los avisos estén apagados
    ds5::VoiceQueue voiceQ;   // avisos (sonidos o frases), se mezclan con el sonido del parlante
    const std::vector<float> tickPcm = ds5::chime(ds5::kChimeTick);
    std::atomic<bool> tickPending{false};   // sonó un "toc": el hilo de avisos apunta el parlante y después lo devuelve
    std::mutex sayMu;
    std::condition_variable sayCv;
    std::deque<std::pair<int, int>> sayQueue;
    auto say = [&](int kind, int arg) {
        if (kind == kSayTick) {
            // El "toc" no hace cola: suena ya, encima de lo que haya, uno por cada toque
#ifdef DS5_WITH_OPUS
            if (!opt.speaker) return;
#else
            return;
#endif
            voiceQ.overlay(tickPcm, arg / 10000.0f);
            tickPending = true;
            sayCv.notify_one();
            return;
        }
        if (!voiceOn) return;
        std::lock_guard<std::mutex> lk(sayMu);
        // Si se acumulan (cambios de modo seguidos), quedarse con el último de cada tipo
        for (auto it = sayQueue.begin(); it != sayQueue.end();)
            it = it->first == kind ? sayQueue.erase(it) : it + 1;
        sayQueue.emplace_back(kind, arg);
        sayCv.notify_one();
    };

    // Fase 3b: la háptica nativa llega como audio por los canales 3 y 4 del parlante.
    // Ya viene diseñada para los actuadores: sin AGC, sin compuerta y sin pasa-bajos.
    ds5::LiveConfig hcfg;
    hcfg.agc = false;
    hcfg.gain = 1.0f;   // la ganancia (--gain y perfiles) se aplica al recibir el audio
    hcfg.gate = 0.0f;
    hcfg.lowpassHz = opt.lowpassSet ? opt.lowpass : 0.0f;
    // Modo normal: pre-búfer de 20 ms (Windows manda el audio justo a tiempo, 12 ms daba cortes).
    // Modo directo (--fast): sin pre-búfer; este valor solo limita el atraso máximo.
    hcfg.latencyMs = opt.latencySet ? opt.latency : (opt.fast ? 11.0f : 20.0f);
    auto haptics = std::make_unique<ds5::LivePipeline>(hcfg);
    std::vector<float> hbuf;
    // Modo Xbox/PS4: háptica y parlante simulados a partir del sonido del juego
    ds5::SimFx simFx;
    std::atomic<bool> simActive{false}, simHapOn{true}, simSpkOn{false}, simVoices{false};
    std::atomic<bool> fastSim{false};         // haptica_rapida (experimental)
    // Bytes de háptica por reporte 0x32. Con menos de 64 el mando no rellena: reproduce el
    // reporte completo con ceros y suena un zumbido intermitente (probado). Quedan 64.
    std::atomic<int> fastSimBytes{64};
    std::atomic<int> simSens{5};
#ifdef DS5_WITH_OPUS
    const bool speakerOn = opt.speaker;
    ds5::SpeakerFifo speakerFifo;
    std::vector<float> sbuf;
#else
    const bool speakerOn = false;
    if (opt.speaker)
        std::printf(tr("WARNING: this build has no speaker support (libopus missing). Build with build.bat with CMake installed.\n"));
#endif
    cb.audioOut = [&](const int16_t* f, size_t n) {
#ifdef DS5_WITH_OPUS
        if (speakerOn) {
            sbuf.resize(n * 2);
            const float sg = profSpeakerGain.load();
            for (size_t i = 0; i < n; ++i) {
                sbuf[i * 2]     = ds5::softGain(f[i * 4] / 32768.0f, sg);       // canal 1
                sbuf[i * 2 + 1] = ds5::softGain(f[i * 4 + 1] / 32768.0f, sg);   // canal 2
            }
            speakerFifo.push(sbuf.data(), n);
        }
#endif
        if (opt.noHaptics && !speakerOn) return;
        hbuf.resize(n * 2);
        const float hg = opt.noHaptics ? 0.0f : profHapticGain.load();
        for (size_t i = 0; i < n; ++i) {
            hbuf[i * 2]     = f[i * 4 + 2] / 32768.0f * hg;   // canal 3 -> actuador izquierdo
            hbuf[i * 2 + 1] = f[i * 4 + 3] / 32768.0f * hg;   // canal 4 -> actuador derecho
        }
        haptics->feed(hbuf.data(), n, ds5::kAudioRate);
    };

    ds5::VirtualDualSense vds(cb);

    // ---- Modos de compatibilidad: el mando se presenta como DualShock 4 o Xbox 360 ----
    bool rumbleV2 = false;   // los DualSense con firmware nuevo usan otra bandera para la vibración
    {
        auto it = featCache.find(0x20);
        if (it != featCache.end() && it->second.size() >= 46)
            rumbleV2 = (it->second[44] | (it->second[45] << 8)) >= 0x0215;
    }
    std::atomic<int> padMode{ds5::kModePs5};
    ds5::SimplePad::Callbacks pcb;
    pcb.rumble = [&](uint8_t strong, uint8_t weak) {
        simFx.setRumble(strong, weak);
        if (opt.noOutput) return;
        uint8_t r[ds5::kUsbOutSize];
        ds5::buildRumbleReport(r, strong, weak, rumbleV2);
        forwardOutput(r, sizeof(r));
    };
    pcb.lightbar = [&](uint8_t r, uint8_t g, uint8_t b) {
        uint8_t o[ds5::kUsbOutSize];
        ds5::buildLightbarUsbReport(o, r, g, b);
        cb.output(o, sizeof(o));   // queda guardado: se reenvía si el mando se reconecta
    };
    pcb.getFeature = [&](uint8_t id, std::vector<uint8_t>& out) {
        {
            std::lock_guard<std::mutex> lk(featMu);
            auto it = featCache.find(id);
            if (it != featCache.end()) { out = it->second; return true; }
        }
        std::shared_lock<std::shared_mutex> lk(devMu);
        return !btLost && dev.getFeature(id, out);
    };
    ds5::VirtualDS4 vps4(pcb);
    ds5::VirtualXbox360 vxbox(pcb);
    // Color de la barra de luz según el modo: azul PS5, violeta PS4, verde Xbox
    auto modeLight = [&] {
        int m = padMode;
        if (m == ds5::kModePs4) setLightbar(dev, opt, 0x80, 0x00, 0xFF);
        else if (m == ds5::kModeXbox) setLightbar(dev, opt, 0x10, 0xD0, 0x10);
        else setLightbar(dev, opt, 0x00, 0x30, 0xFF);
    };

    // Mods hechos para DSX (experimental): mandan por UDP los gatillos y el color de la luz.
    // Van directo al mando real, así que andan en cualquier modo (también xbox y ps4).
    std::atomic<unsigned> dsxPackets{0}, dsxBad{0};
    std::atomic<DWORD> dsxLastMs{0};
    std::atomic<bool> dsxTouched{false};   // un mod cambió los gatillos (hay que soltarlos al cerrar el juego)
    ds5::DsxUdp dsxUdp;
    auto dsxHandle = [&](const char* d, size_t n) -> std::string {
        std::vector<ds5::dsx::Instruction> ins;
        if (!ds5::dsx::Json::parse(d, n, ins)) {
            if (dsxBad++ == 0) {
                std::lock_guard<std::mutex> lk(logMu);
                std::printf(tr("\n[mods] Got a UDP message that could not be understood: %.80s\n"),
                            std::string(d, std::min<size_t>(n, 80)).c_str());
            }
            return {};
        }
        if (!dsxOn) return {};
        ds5::dsx::Result r = ds5::dsx::toReports(ins);
        for (auto& o : r.reports) cb.output(o.data(), o.size());   // queda guardado: vuelve si el mando se reconecta
        if (r.triggers) dsxTouched = true;
        dsxLastMs = GetTickCount();
        if (dsxPackets++ == 0) {
            std::lock_guard<std::mutex> lk(logMu);
            std::printf(tr("\n[mods] A DSX mod connected (UDP 6969): %u trigger(s), %u light(s).\n"), r.triggers, r.lights);
        }
        return ds5::dsx::serverResponse(batteryPct, !btLost);
    };
    auto dsxRelease = [&] {   // gatillos sin efecto (los que dejó un mod)
        if (!dsxTouched.exchange(false) || opt.noOutput) return;
        auto r = ds5::dsx::toReports({ds5::dsx::Instruction{7, {}}});
        for (auto& o : r.reports) forwardOutput(o.data(), o.size());
    };
    auto applyDsx = [&](bool on) {
        if (on && !dsxUdp.running()) {
            if (!dsxUdp.start(6969, dsxHandle))
                std::printf(tr("\n[mods] Could not open UDP port 6969 (is DSX running?). DSX mods won't work with ds5haptics.\n"));
        } else if (!on && dsxUdp.running()) {
            dsxUdp.stop();
            dsxRelease();
        }
    };
    applyDsx(dsxOn);

    usbip::Server server;
    if (!server.start(vds, 3240, [](const std::string& m) { std::printf("\n%s\n", m.c_str()); })) {
        std::printf(tr("Could not open port 3240 on 127.0.0.1 (is another USB/IP program using it?).\n"));
        WSACleanup();
        return 1;
    }

    // Lector del mando real por Bluetooth (se reconecta solo si el mando se va y vuelve)
    std::atomic<unsigned> inputs{0};
    std::atomic<ds5ui::Tray*> trayPtr{nullptr};   // para que el botón de micrófono abra las estadísticas
    std::atomic<DWORD> lastPlayMs{0};             // última vez que el jugador usó el mando (modo automático)
    std::atomic<unsigned> shakeRequests{0};

    // ---- Menú de ajustes (mantener el botón de micrófono; se maneja con la cruceta) ----
    // El hilo del mando lo abre, lo mueve y lo cierra; el bucle principal le deja en menuCtx los
    // valores del momento y, al cerrarse, guarda en ds5haptics.ini lo que quedó en menuPending.
    std::mutex menuMu;                       // protege menu, menuCtx y menuPending
    ds5::SettingsMenu menu;
    ds5::MenuContext menuCtx;
    std::vector<ds5::MenuChange> menuPending;
    std::atomic<bool> menuIsOpen{false}, menuCommit{false};
    // Golpecito de prueba al cambiar la intensidad de la háptica (lo manda el hilo de envío)
    std::atomic<unsigned> pulseSeq{0};       // sube con cada golpecito pedido
    std::atomic<float> pulseAmp{0.0f};
    // Símbolo de cada ajuste (fuente "Segoe MDL2 Assets", que viene con Windows 10 y 11)
    auto menuIcon = [](int item) -> wchar_t {
        switch (item) {
        case ds5::kItemHaptics: return L'\xE877';       // vibración
        case ds5::kItemSpeaker: return L'\xE7F5';       // parlantes
        case ds5::kItemMode: return L'\xE7FC';          // mando
        case ds5::kItemLight: return L'\xEA80';         // lamparita
        case ds5::kItemScreenLight: return L'\xE7F4';   // pantalla
        case ds5::kItemSensitivity: return L'\xE9E9';   // ecualizador
        case ds5::kItemVoice: return L'\xEA8F';         // campanita
        case ds5::kItemVoiceVolume: return L'\xE767';   // volumen
        case ds5::kItemLanguage: return L'\xE774';      // globo
        }
        return 0;
    };
    // Llamar con menuMu tomado
    auto pushMenuView = [&] {
        ds5ui::Tray* tp = trayPtr.load();
        if (!tp) return;
        ds5ui::MenuView mv;
        mv.open = menu.open();
        if (mv.open) {
            mv.scope = menu.scopeText();
            const int sel = menu.selectedItem();
            for (int it : menu.visibleItems()) {
                ds5ui::MenuRow r;
                r.label = menu.label(it);
                r.value = menu.valueText(it);
                r.bar = menu.fraction(it);
                r.selected = it == sel;
                r.icon = menuIcon(it);
                mv.rows.push_back(r);
            }
            mv.hint1 = tr("D-pad: move and change");
            mv.hint2 = tr("Circle or mic button: save and close");
        }
        tp->setMenu(mv);
    };
    // Lo que se puede sentir o ver al instante se aplica mientras se elige (con menuMu tomado).
    // El modo y la luz según la pantalla se aplican al cerrar.
    auto previewMenu = [&](int item) {
        const ds5::MenuValues& v = menu.values();
        switch (item) {
        case ds5::kItemHaptics:
            profHapticGain = v.haptics * (opt.gainSet ? opt.gain : 1.0f);
            // Cada escalón (x0.5 a x5) se siente distinto: de ~0,2 a 1 sin llegar al tope antes
            pulseAmp = v.haptics <= 0.0f ? 0.0f : std::pow(std::min(1.0f, v.haptics / 5.0f), 0.7f);
            ++pulseSeq;
            break;
        case ds5::kItemSpeaker:
            profSpeakerGain = v.speaker;
            say(kSayTick, int(std::lround(ds5::tickGainForSpeaker(v.speaker) * 10000.0f)));   // se escucha qué tan fuerte queda
            break;
        case ds5::kItemLight:
            if (g_lightPct.exchange(v.light) != v.light && !opt.noOutput) {
                modeLight();
                replayGameState();
            }
            break;
        case ds5::kItemSensitivity: simSens = v.sensitivity; break;
        case ds5::kItemVoice:
            voiceOn = v.voice;
            if (v.voice) say(kSayMenuOpen, 0);   // se escucha que quedaron encendidos
            break;
        case ds5::kItemLanguage:   // el menú y las estadísticas pasan ya al idioma elegido
            ds5::setLanguage(menu.effectiveLanguage());
            break;
        case ds5::kItemVoiceVolume:
            voiceVolume = float(v.voiceVolume);
            say(kSayTick, int(std::lround(ds5::chimeGain(float(v.voiceVolume)) * 10000.0f)));   // un toque con el volumen nuevo
            break;
        default: break;
        }
    };
    auto openMenu = [&](DWORD now) {
        std::lock_guard<std::mutex> lk(menuMu);
        if (menu.open() || menuCommit) return;   // todavía se está guardando el cierre anterior
        menu.openWith(menuCtx, now);
        menuIsOpen = true;
        pushMenuView();
        say(kSayMenuOpen, 0);
    };
    auto closeMenu = [&](bool byUser) {
        std::lock_guard<std::mutex> lk(menuMu);
        if (!menu.open()) return;
        menuPending = menu.close(byUser);
        menuIsOpen = false;
        menuCommit = true;   // el bucle principal guarda y vuelve a aplicar el perfil
        pushMenuView();
        say(kSayMenuClose, 0);
    };
    auto navMenu = [&](ds5::MenuNav n, DWORD now) {
        std::lock_guard<std::mutex> lk(menuMu);
        const int changed = menu.nav(n, now);
        if (changed >= 0) previewMenu(changed);
        pushMenuView();
    };

    std::thread btThread([&] {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
        std::vector<uint8_t> buf;
        ds5::MenuInput menuInput;
        menuInput.reset(GetTickCount());
        DWORD lastFix = 0, lostAt = 0;
        int diagLeft = 0, diagFull = 0, diagSimple = 0;
        ds5::BatteryInfo battShown, battCandidate;
        DWORD battSince = 0;
        ds5::Gestures gestures;
        gestures.reset(GetTickCount());
        while (!g_stop) {
            if (btLost) {
                Sleep(1000);
                for (const auto& di : enumerateDualSense()) {
                    if (!di.bluetooth) continue;
                    std::unique_lock<std::shared_mutex> lk(devMu);
                    dev.close();
                    if (dev.open(di)) {
                        dev.enableFullMode();
                        btLost = false;
                        lk.unlock();
                        {
                            std::lock_guard<std::mutex> lg(logMu);
                            std::printf(tr("\n[diag] Bluetooth controller reconnected after %.1f s (%s).\n"),
                                        (GetTickCount() - lostAt) / 1000.0, narrow(di.instanceId).c_str());
                        }
                        std::string hh = ensureHiddenInHidHide(di.instanceId);
                        Sleep(300);   // dar tiempo al mando a terminar de conectarse
                        size_t replayed = replayGameState();
                        if (!replayed) modeLight();
                        gestures.reset(GetTickCount());      // el PS con que se prendió no cuenta
                        menuInput.reset(GetTickCount());
                        micPulsing = false;                  // el mando arranca con el LED normal:
                        battShown = ds5::BatteryInfo();      // se vuelve a evaluar la batería
                        std::lock_guard<std::mutex> lg(logMu);
                        std::printf(tr("[diag] HidHide: %s. Game settings re-sent: %zu reports.\n"),
                                    hh.c_str(), replayed);
                        say(kSayOn, 0);
                        diagLeft = 500;   // contar los tipos de reporte de entrada que llegan
                        diagFull = diagSimple = 0;
                    }
                    break;
                }
                continue;
            }
            int n = dev.readReport(buf, 100);
            if (n < 0) {
                std::string why = lastErr();
                lostAt = GetTickCount();
                btLost = true;
                closeMenu(false);   // sin mando no se puede manejar: guardar lo elegido y cerrar
                std::lock_guard<std::mutex> lg(logMu);
                std::printf(tr("\n[diag] Lost the connection to the Bluetooth controller (%s). Waiting for it to come back...\n"), why.c_str());
                continue;
            }
            if (n == 0) continue;
            if (diagLeft > 0) {
                if (buf[0] == 0x31) ++diagFull; else if (buf[0] == 0x01) ++diagSimple;
                if (--diagLeft == 0) {
                    std::lock_guard<std::mutex> lg(logMu);
                    std::printf(tr("\n[diag] After reconnecting: %d full reports (0x31), %d basic (0x01)%s\n"),
                                diagFull, diagSimple, diagSimple > diagFull ? tr(" — STUCK IN BASIC MODE") : "");
                }
            }
            uint8_t usb[64];
            if (ds5::btInputToUsb(buf.data(), size_t(n), usb)) {
                // Gestos: el botón de micrófono muestra las estadísticas (el juego también lo recibe);
                // agitar el mando cambia de modo (lo resuelve el hilo principal)
                ds5::Gestures::Events ge = gestures.feed(usb, GetTickCount());
                if (ge.playing) lastPlayMs = GetTickCount();
                // Botón de micrófono: toque = estadísticas; mantenerlo = menú de ajustes. Con el
                // menú abierto, 'usb' queda "en reposo": el juego no recibe la cruceta ni los botones.
                {
                    ds5ui::Tray* tp = trayPtr.load();
                    const DWORD nowM = GetTickCount();
                    const bool wasOpen = menuIsOpen;
                    ds5::MenuInput::Out mo = menuInput.feed(usb, nowM, micStatsOn, menuOn && tp != nullptr, wasOpen);
                    if (mo.toggleStats && tp) tp->toggleStats();
                    if (mo.openMenu) openMenu(nowM);
                    else if (wasOpen) {
                        bool expired;
                        { std::lock_guard<std::mutex> lk(menuMu); expired = menu.timedOut(nowM); }
                        if (mo.nav == ds5::MenuNav::Close) closeMenu(true);
                        else if (mo.nav != ds5::MenuNav::None) navMenu(mo.nav, nowM);
                        else if (expired) closeMenu(false);
                    }
                }
                if (ge.shaken && shakeOn && !menuIsOpen) ++shakeRequests;
                switch (padMode.load()) {
                    case ds5::kModePs4: vps4.pushInput(usb); break;
                    case ds5::kModeXbox: vxbox.pushInput(usb); break;
                    default: vds.pushInput(usb);
                }
                ++inputs;
                // Batería (el valor tiene que mantenerse 3 s, para no oscilar entre dos niveles)
                ds5::BatteryInfo b = ds5::parseBattery(usb);
                DWORD nowB = GetTickCount();
                if (b != battCandidate) { battCandidate = b; battSince = nowB; }
                else if (b != battShown && nowB - battSince > 3000) {
                    battShown = b;
                    batteryPct = b.percent;
                    batteryCharging = b.charging || b.full;
                    std::lock_guard<std::mutex> lg(logMu);
                    std::printf(tr("\nController battery: %d%%%s\n"), b.percent,
                                b.full ? tr(" (fully charged)") : b.charging ? tr(" (charging)") : "");
                    std::fflush(stdout);
                }
                int thr = lowBatteryPct.load();
                bool low = thr > 0 && battShown.percent >= 0 && !battShown.charging && !battShown.full &&
                           battShown.percent <= thr;
                if (low != micPulsing.load() && !opt.noOutput) {
                    micPulsing = low;
                    uint8_t r[ds5::kUsbOutSize];
                    ds5::buildMicLedReport(r, low ? 2 : 0);
                    forwardOutput(r, sizeof(r));
                    std::lock_guard<std::mutex> lg(logMu);
                    std::printf(low ? tr("\nLow battery (%d%%): the mic button light will keep pulsing.\n")
                                    : tr("\nBattery: the mic button light is back to normal (%d%%).\n"), battShown.percent);
                    std::fflush(stdout);
                    if (low) say(kSayBattery, battShown.percent);
                }
            } else if (buf[0] == 0x01 && GetTickCount() - lastFix > 1000) {
                lastFix = GetTickCount();   // volvió al modo simple: reactivar el completo
                std::shared_lock<std::shared_mutex> lk(devMu);
                dev.enableFullMode();
            }
        }
    });

    // Hilo de envío de háptica: un reporte 0x32 cada 10,667 ms mientras el juego mande audio
    std::atomic<unsigned> hapticReports{0};
    std::atomic<unsigned> savedReports{0};   // envíos evitados por silencio (ahorro_bateria)
    std::atomic<bool> hapticActive{false};
    std::atomic<unsigned> hapticGaps{0};
    std::atomic<unsigned> speakerErrors{0};
    (void)speakerErrors;
    std::atomic<unsigned long long> writeUsSum{0};
    std::atomic<unsigned> writeCount{0};
    std::thread hapticThread([&] {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
        PreciseClock clk;
        ds5::HapticsReport rep;
        // Con parlante, cada reporte 0x36 lleva siempre 64 bytes de háptica
        const size_t nbytes = (opt.fast && !speakerOn) ? size_t(opt.reportBytes) : ds5::kSampleBytes;
        const long long period = clk.ticks(double(nbytes / 2) / ds5::kSampleRate);
        long long next = clk.now();
        long long lastReal = next - clk.ticks(10.0);
        long long nextVoice = next;
        long long nextPulse = next;
        // Golpecito de prueba del menú de ajustes (160 Hz, ~96 ms, con entrada y salida suaves),
        // para sentir la intensidad elegida. Se suma a la háptica del juego si la hay.
        // Como con los sonidos de aviso, el mando necesita un poco de silencio antes (para "despertar")
        // y que se le siga mandando después (para vaciar su búfer): sin eso, un golpecito se quedaba
        // guardado y salía junto con el siguiente.
        const long kPulseFrames = long(ds5::kFramesPerReport) * 9;
        const long kPulseLead = long(ds5::kFramesPerReport) * 6;     // ~64 ms de silencio antes
        const long kPulseTail = long(ds5::kFramesPerReport) * 33;    // ~0,35 s de silencio después
        long pulsePos = kPulseFrames + kPulseTail;
        unsigned pulseSeen = pulseSeq.load();
        auto pulsePending = [&] {
            const unsigned s = pulseSeq.load();
            if (s != pulseSeen) {
                pulseSeen = s;
                // Uno nuevo empieza de cero; si el anterior ya había terminado del todo, con el silencio antes
                pulsePos = pulsePos < kPulseFrames + kPulseTail ? 0 : -kPulseLead;
            }
            return pulsePos < kPulseFrames + kPulseTail;
        };
        auto mixPulse = [&](int8_t* c, size_t bytes) {
            if (!pulsePending()) return;
            const float amp = pulseAmp.load();
            for (size_t i = 0; i < bytes / 2 && pulsePos < kPulseFrames + kPulseTail; ++i, ++pulsePos) {
                if (pulsePos < 0 || pulsePos >= kPulseFrames) continue;
                const double t = double(pulsePos) / ds5::kSampleRate;
                const double env = std::min(1.0, double(std::min(pulsePos, kPulseFrames - 1 - pulsePos)) / 24.0);
                const int s = int(std::lround(std::sin(2.0 * 3.14159265358979 * 160.0 * t) * env * amp * 127.0));
                for (int ch = 0; ch < 2; ++ch)
                    c[i * 2 + ch] = int8_t(std::clamp(int(c[i * 2 + ch]) + s, -127, 127));
            }
        };
        bool inGap = false;
        (void)nextVoice;
#ifdef DS5_WITH_OPUS
        ds5::SpeakerEncoder speakerEnc;
        ds5::AudioHapticsReport arep;
        bool encOk = speakerOn && speakerEnc.init();
        if (speakerOn && !encOk) std::printf(tr("\nWARNING: could not start the Opus encoder; haptics only.\n"));
        std::vector<float> spk(ds5::kSpeakerInFrames * 2);
        uint8_t opusPkt[ds5::kOpusBytes];
#endif
        // Háptica simulada sin parlante: reportes 0x32 (solo háptica, 142 bytes) en vez de los
        // 0x36 con audio Opus (398 bytes): sin codificar audio y menos tiempo en el aire
        const size_t liteBytes = size_t(std::clamp(fastSimBytes.load(), 16, 64)) & ~size_t(1);
        auto liteNow = [&] {
            return fastSim && padMode != ds5::kModePs5 && simActive && !simSpkOn && !voiceQ.active();
        };
        // Ahorro de batería: si la háptica y el parlante están en silencio desde hace ~0,3 s, no
        // se manda nada (la radio Bluetooth del mando descansa). Con el primer sonido se vuelve
        // a mandar enseguida. Los ~0,3 s dejan terminar las colas de los efectos.
        // Después de un aviso se siguen mandando reportes en silencio un rato: el mando guarda los
        // últimos paquetes de sonido y recién los toca cuando llegan más (un "toc" cortito quedaba
        // a medias y se escuchaba con el siguiente).
        long long voiceTail = 0;
        int quietRun = 0;
        constexpr int kQuietReports = 28;   // ~0,3 s de reportes de 10,7 ms
        auto hapticSilent = [](const int8_t* c, size_t n) {
            for (size_t i = 0; i < n; ++i)
                if (c[i] > 1 || c[i] < -1) return false;
            return true;
        };
        auto skipQuiet = [&](bool silent) {
            // (con un golpecito de prueba pendiente no se ahorra: su silencio de antes y de después cuenta)
            if (!silent || !saverOn || pulsePending()) { quietRun = 0; return false; }
            if (++quietRun <= kQuietReports) return false;
            ++savedReports;
            return true;
        };
        auto send = [&](const int8_t* chunk, size_t n = 0, bool lite = false) {
            if (!n) n = nbytes;
            (void)lite;
            if (ambientActive) {   // pico de este pedazo de háptica, para que la luz lata
                int pk = 0;
                for (size_t i = 0; i < n; ++i) pk = std::max(pk, std::abs(int(chunk[i])));
                const float v = pk / 127.0f;
                float cur = lightPulse.load();
                while (v > cur && !lightPulse.compare_exchange_weak(cur, v)) {}
            }
#ifdef DS5_WITH_OPUS
            if (encOk && !lite) {
                speakerFifo.pop(spk.data());
                // Un aviso (aunque esté en su silencio inicial) no se ahorra: ese silencio es el que
                // "despierta" el parlante, y lo que sigue al aviso vacía el búfer del mando
                const bool noticeNow = voiceQ.active();
                voiceQ.mixInto(spk.data(), ds5::kSpeakerInFrames);
                if (noticeNow) {
                    quietRun = 0;
                } else if (saverOn) {
                    bool silent = hapticSilent(chunk, n);
                    for (size_t i = 0; silent && i < spk.size(); ++i) silent = std::fabs(spk[i]) < 1e-4f;
                    if (skipQuiet(silent)) return;
                } else {
                    quietRun = 0;
                }
                if (speakerEnc.encode(spk.data(), opusPkt)) {
                    arep.build(chunk, opusPkt);
                    std::shared_lock<std::shared_mutex> lk(devMu);
                    DWORD us = 0;
                    if (!btLost && dev.write(arep.data(), arep.size(), opt.setOutputReport, 30, &us)) {
                        ++hapticReports; writeUsSum += us; ++writeCount;
                    }
                    return;
                }
                // No se pudo comprimir: no mandar un paquete de audio roto, solo la háptica
                ++speakerErrors;
            } else
#endif
            if (skipQuiet(hapticSilent(chunk, n))) return;
            rep.setSamples(chunk, n);
            std::shared_lock<std::shared_mutex> lk(devMu);
            DWORD us = 0;
            if (!btLost && dev.write(rep.data(), rep.size(), opt.setOutputReport, 30, &us)) {
                ++hapticReports; writeUsSum += us; ++writeCount;
            }
        };
        while (!g_stop) {
            int8_t chunk[ds5::kSampleBytes];
            if (opt.fast) {
                // Modo directo: revisar cada 1 ms y mandar todo lo que ya esté completo.
                // (Antes esto era una espera activa: un núcleo del procesador al 100% todo el tiempo.)
                clk.nap(0.001);
                bool any = false;
                const bool lite = liteNow();
                const size_t nb = lite ? liteBytes : nbytes;
                while (haptics->pullExact(chunk, nb)) { mixPulse(chunk, nb); send(chunk, nb, lite); any = true; }
                long long now = clk.now();
                if (any) { lastReal = now; inGap = false; nextVoice = now + period; }
#ifdef DS5_WITH_OPUS
                // Un sonido de aviso sin audio del juego: mandar reportes al ritmo normal (háptica en cero)
                else if (encOk && (voiceQ.active() ? (voiceTail = now + clk.ticks(0.35), true) : now < voiceTail) && now >= nextVoice) {
                    std::memset(chunk, 0, sizeof(chunk));
                    send(chunk);
                    nextVoice = (now - nextVoice > 3 * period) ? now + period : nextVoice + period;
                }
#endif
                // Golpecito de prueba sin háptica del juego: mandarlo a su propio ritmo
                if (any) nextPulse = now + period;
                else if (pulsePending() && now >= nextPulse) {
                    std::memset(chunk, 0, sizeof(chunk));
                    mixPulse(chunk, ds5::kSampleBytes);
                    send(chunk, ds5::kSampleBytes);
                    nextPulse = now + clk.ticks(ds5::kReportPeriodSec);
                }
                bool streaming = vds.speakerStreaming() && now - lastReal < clk.ticks(1.0);
                hapticActive = streaming;
                // Hueco: el juego transmite pero no llegó audio a tiempo para el siguiente reporte
                if (streaming && !any && !inGap && now - lastReal > period + period / 2) { inGap = true; ++hapticGaps; }
                continue;
            }
            bool real = haptics->pull(chunk);
            long long now = clk.now();
            if (real) lastReal = now;
            const bool pulsing = pulsePending();
            if (pulsing) {
                if (!real) std::memset(chunk, 0, sizeof(chunk));
                mixPulse(chunk, ds5::kSampleBytes);
            }
            // Seguir mandando 1 s después del último audio (silencio), después callar
            if (voiceQ.active()) voiceTail = now + clk.ticks(0.35);
            bool active = now - lastReal < clk.ticks(1.0) || voiceQ.active() || now < voiceTail || pulsing;
            hapticActive = active && real;
            clk.sleepUntil(next);
            if (active) send(chunk);
            next += period;
            if (clk.now() - next > 3 * period) next = clk.now();
        }
    });

    // Hilo de los avisos: manda cada sonido (voice_chime.h) al parlante del mando
    // Volumen y salida del parlante del mando (si ningún juego los configuró, el aviso no sonaría)
    auto routeSpeaker = [&] {
        if (opt.noOutput) return;
        uint8_t r[ds5::kUsbOutSize] = {};
        r[0] = 0x02;
        r[1] = 0x20 | 0x80;   // valid_flag0: volumen del parlante + control de audio
        r[6] = 0x64;          // volumen del parlante: el máximo (como volumen_mando_max)
        r[8] = 0x30;          // control de audio: salida por el parlante del mando
        uint8_t bt[ds5::kMainReportSize];
        if (!ds5::usbOutputToBt(r, sizeof(r), outSeq++, bt)) return;
        std::shared_lock<std::shared_mutex> lk(devMu);
        if (!btLost) dev.write(bt, sizeof(bt), opt.setOutputReport, 30);
    };
    // Después de un aviso: devolverle al parlante el volumen y la salida que había pedido el juego
    // (lo que no pidió queda como lo dejó el aviso). Un solo reporte, solo con el audio: no hace
    // falta volver a mandar luces ni gatillos.
    auto restoreGameAudio = [&] {
        if (opt.noOutput) return;
        const int vol = lastGameVolume.load(), ctl = lastGameAudioCtl.load();
        if (vol < 0 && ctl < 0) return;
        uint8_t r[ds5::kUsbOutSize] = {};
        r[0] = 0x02;
        if (vol >= 0) { r[1] |= 0x20; r[6] = uint8_t(vol); }
        if (ctl >= 0) { r[1] |= 0x80; r[8] = uint8_t(ctl); }
        forwardOutput(r, sizeof(r), true);
    };
    (void)routeSpeaker;
    (void)restoreGameAudio;
    // Hilo de la luz según la pantalla (luz_pantalla): ~30 veces por segundo calcula el color,
    // mira la pantalla ~15 veces por segundo y manda el color al mando solo si cambió
    std::thread ambientThread([&] {
        ds5::ScreenSampler sampler;
        ds5::AmbientLight amb;
        ds5::ScreenColor target;
        DWORD lastGrab = 0, last = GetTickCount();
        bool loggedOk = false;
        while (!g_stop) {
            if (!ambientWanted || opt.noOutput || btLost) {
                if (ambientActive) { ambientActive = false; sampler.close(); amb.reset(); target = ds5::ScreenColor(); }
                Sleep(200);
                last = GetTickCount();
                continue;
            }
            ambientActive = true;
            Sleep(33);
            const DWORD now = GetTickCount();
            const float dt = float(now - last);
            last = now;
            if (now - lastGrab >= 66) {
                lastGrab = now;
                if (sampler.grab()) {
                    target = ds5::dominantColor(sampler.pixels(), sampler.width(), sampler.height(), sampler.stride(), sampler.bgra());
                    if (!loggedOk) {
                        loggedOk = true;
                        std::lock_guard<std::mutex> lg(logMu);
                        std::printf(tr("\nScreen light: on (%dx%d image).\n"), sampler.width(), sampler.height());
                    }
                }
            }
            amb.setRhythm(lightRhythmOn);
            const ds5::Rgb c = amb.update(target, lightPulse.exchange(0.0f), dt);
            if (!amb.changed(c)) continue;
            uint8_t r[ds5::kUsbOutSize] = {};
            r[0] = 0x02;
            r[2] = 0x04;   // valid_flag1: barra de luz
            r[45] = c.r;
            r[46] = c.g;
            r[47] = c.b;
            forwardOutput(r, sizeof(r), true);
        }
    });

    std::thread voiceThread([&] {
#ifdef DS5_WITH_OPUS
        if (!speakerOn) return;
        bool tickRouted = false;
        while (!g_stop) {
            std::pair<int, int> req;
            {
                std::unique_lock<std::mutex> lk(sayMu);
                sayCv.wait_for(lk, std::chrono::milliseconds(tickRouted ? 50 : 300),
                               [&] { return !sayQueue.empty() || g_stop.load() || (tickPending.load() && !tickRouted); });
                if (g_stop) break;
                if (sayQueue.empty()) {
                    lk.unlock();
                    // "Toc" del menú: apuntar el parlante al primero y, cuando se callan, devolverle
                    // al juego la salida y el volumen que había puesto
                    if (tickPending && !tickRouted) { routeSpeaker(); tickRouted = true; }
                    else if (tickRouted && !voiceQ.active()) {
                        tickPending = false;
                        tickRouted = false;
                        if (!voiceQ.active()) restoreGameAudio();
                    }
                    continue;
                }
                req = sayQueue.front();
                sayQueue.pop_front();
            }
            if (!voiceOn) continue;
            const int kind = req.first == kSayOn ? ds5::kChimeOn
                           : req.first == kSayDesktop ? ds5::kChimeDesktop
                           : req.first == kSayBattery ? ds5::kChimeBattery
                           : req.first == kSayMenuOpen ? ds5::kChimeMenuOpen
                           : req.first == kSayMenuClose ? ds5::kChimeMenuClose
                           : req.second == ds5::kModeXbox ? ds5::kChimeModeXbox
                           : req.second == ds5::kModePs4 ? ds5::kChimeModePs4 : ds5::kChimeModePs5;
            routeSpeaker();
            voiceQ.pushRaw(ds5::chime(kind), ds5::chimeGain(voiceVolume.load()));
            for (int i = 0; i < 1500 && voiceQ.active() && !g_stop; ++i) Sleep(10);
            Sleep(200);
            restoreGameAudio();
        }
#endif
    });

    if (speakerOn)
        std::printf(tr("Speaker enabled (experimental): haptics + speaker sound in report 0x36 (Opus).\n"));
    else if (opt.fast)
        std::printf(tr("Direct mode: each haptics report (%d bytes, %.1f ms) is sent as soon as the audio is there.\n"),
                    opt.reportBytes, opt.reportBytes / 2.0 / ds5::kSampleRate * 1000);
    std::printf(tr("USB/IP server listening on 127.0.0.1:3240 (device 1-1).\n"));
    auto attachVirtual = [&](int attempts) {
        if (opt.noAttach) return;
        std::wstring usbip = findUsbip();
        if (usbip.empty()) {
            std::printf(tr("usbip.exe not found. Install usbip-win2 or attach it by hand with:\n  usbip attach -r 127.0.0.1 -b 1-1\n"));
            return;
        }
        std::printf(tr("Connecting through usbip-win2...\n"));
        std::string out;
        int rc = 1;
        // Al iniciar Windows el servicio de usbip-win2 puede tardar: reintentar
        for (int attempt = 0; attempt < attempts && !g_stop; ++attempt) {
            if (attempt) Sleep(3000);
            out.clear();
            rc = runProgram(usbip, L"attach -r 127.0.0.1 -b 1-1", out, 20000);
            if (rc == 0 || server.imported()) break;
        }
        while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
        if (!out.empty()) std::printf("usbip: %s\n", out.c_str());
        if (rc != 0 && !server.imported())
            std::printf(tr("usbip attach exited with code %d. If it says 'access denied', run ds5haptics as administrator.\n"), rc);
        std::fflush(stdout);
    };
    // Desde cuándo está el DualSense virtual "enchufado" (para no juzgar juegos que no lo vieron)
    std::atomic<DWORD> dsPresentSince{GetTickCount()};
    auto deviceFor = [&](int m) -> usbip::Device& {
        if (m == ds5::kModePs4) return vps4;
        if (m == ds5::kModeXbox) return vxbox;
        return vds;
    };
    auto describeMode = [](int m) {
        return m == ds5::kModePs4 ? tr("PS4 (DualShock 4): classic rumble, no haptics or adaptive triggers")
             : m == ds5::kModeXbox ? tr("Xbox 360: classic rumble, no haptics or adaptive triggers")
                                   : tr("PS5 (full DualSense)");
    };
    // Cambia en caliente el mando que ve Windows: "desenchufa" el actual y "enchufa" el nuevo
    bool closingGame = false;   // el cambio de modo es porque se cerró el juego
    auto switchMode = [&](int m) {
        if (m == padMode) return;
        std::printf(tr("\nSwitching the virtual controller to %s mode...\n"), describeMode(m));
        std::fflush(stdout);
        { std::lock_guard<std::mutex> lk(histMu); outByKind.clear(); }
        lastGameVolume = -1;      // lo que pidió el juego valía para el mando virtual anterior
        lastGameAudioCtl = -1;
        dsxRelease();   // los gatillos de un mod no quedan puestos en el modo nuevo
        if (!opt.noOutput) {
            uint8_t r[ds5::kUsbOutSize];
            ds5::buildRumbleReport(r, 0, 0, rumbleV2);       // cortar cualquier vibración en curso
            if (padMode != ds5::kModePs5) forwardOutput(r, sizeof(r));
            if (m == ds5::kModePs5) {                         // sin banderas de vibración: vuelve la háptica por audio
                r[1] = 0; r[39] = 0;
                forwardOutput(r, sizeof(r));
            }
        }
        padMode = m;
        server.setDevice(deviceFor(m));
        server.dropClient();
        for (int i = 0; i < 50 && server.imported(); ++i) Sleep(100);
        // Esperar a que Windows quite el mando anterior (y por si usbip-win2 reconecta solo)
        for (int i = 0; i < 20 && !server.imported(); ++i) Sleep(100);
        if (!server.imported()) attachVirtual(5);
        if (m == ds5::kModePs5) dsPresentSince = GetTickCount();
        modeLight();
        if (closingGame) say(kSayDesktop, m); else say(kSayMode, m);
    };

    // Modo inicial: el de la línea de comandos o el de [general] en ds5haptics.ini
    {
        ensureIni();
        std::string text;
        FILETIME t{};
        int m0 = opt.mode;
        if (m0 < 0 && readIni(text, t)) m0 = ds5::ProfileSet::parse(text).general.mode;
        if (m0 > 0) {
            padMode = m0;
            server.setDevice(deviceFor(m0));
            modeLight();
        }
        std::printf(tr("Virtual controller mode: %s.\n"), describeMode(padMode));
    }
    attachVirtual(opt.wait ? 10 : 1);
    say(kSayOn, 0);
    if (padMode != ds5::kModePs5)
        std::printf(tr("While this is open, Windows sees the selected compatibility controller.\nCtrl+C to stop.\n"));
    else
    std::printf(tr("While this is open, Windows sees a wired DualSense, with speaker.\n"
"The controller mic does NOT work over Bluetooth: pick your own mic in Discord and other apps.\n"
"The game's native haptics (speaker channels 3 and 4) are sent to the controller over Bluetooth.\n"
"If Windows picks the controller as the audio output or mic, ds5haptics switches back to the one\n"
"you had (restore_audio in ds5haptics.ini).\n"
"Ctrl+C to stop.\n"
"Hide the real Bluetooth controller with HidHide so games don't see two controllers.\n\n"));

    unsigned lastInputs = 0;
    DWORD lastT = GetTickCount();
    std::fflush(stdout);

    // Ícono en la bandeja y cuadro de estadísticas (botón de micrófono o atajo de teclado)
    ds5ui::Tray tray;
    auto applyHotkey = [&](const std::string& text) {
        unsigned mods = 0, vk = 0;
        std::string label;
        if (!ds5::ProfileSet::trim(text).empty() && !ds5::parseHotkey(text, mods, vk, &label)) {
            std::printf(tr("\nstats_hotkey = \"%s\" not understood; no keyboard shortcut.\n"), text.c_str());
            mods = vk = 0;
            label.clear();
        }
        tray.setHotkey(mods, vk, label);
    };
    if (!opt.noTray) {
        applyHotkey(statsHotkey);
        ds5ui::Tray::Callbacks tcb;
        tcb.exit = [] { g_stop = true; };
        tcb.autostartOn = [] { return autostartIsOn(); };
        tcb.setAutostart = [&](bool on) {
            bool ok = autostartSet(on);
            std::lock_guard<std::mutex> lg(logMu);
            std::printf(tr("\nStart with Windows %s%s.\n"), on ? tr("on") : tr("off"), ok ? "" : tr(" (could not be changed)"));
            std::fflush(stdout);
        };
        tcb.log = [&](const std::string& m) {
            std::lock_guard<std::mutex> lg(logMu);
            std::printf("\n%s\n", m.c_str());
            std::fflush(stdout);
        };
        tray.start(tcb);
        trayPtr = &tray;
    }
    // Perfiles: se recarga ds5haptics.ini si cambia y se mira el juego en primer plano
    ensureIni();
    ds5::ProfileSet profiles;
    FILETIME iniTime{};
    std::string currentGame, currentProfile = "?";
    DWORD currentPid = 0;
    unsigned tick = 0;
    // Xbox automático: ¿el juego le habló al DualSense virtual (calibración, luces, gatillos)?
    DWORD lastDsActivity = 0;                 // última vez que alguien usó el DualSense virtual
    unsigned lastDsCount = vds.outputs() + vds.featureRequests();
    bool autoWatching = false;                // esperando a ver si el juego usa el DualSense
    DWORD autoSince = 0, autoTick = 0, autoPlayedMs = 0;   // autoPlayedMs: tiempo usando el mando desde entonces
    int autoOverride = -1;                    // modo decidido automáticamente para el juego actual
    DWORD kAutoWaitMs = 50000;                // espera_automatico (se toma del ini)
    std::map<std::string, bool> usedDualSense;   // juegos que en esta sesión usaron el DualSense
    auto applyProfile = [&](bool force) {
        std::string matched;
        ds5::ProfileValues v = profiles.resolve(currentGame, &matched);
        if (autoOverride >= 0) v.mode = autoOverride;
        if (!force && matched == currentProfile) return;
        currentProfile = matched;
        // Los valores de línea de comandos (--gain) multiplican al perfil
        profSpeakerGain = v.speakerGain;
        profHapticGain = v.hapticGain * (opt.gainSet ? opt.gain : 1.0f);
        bool maxChanged = profMaxVolume.exchange(v.maxSpeakerVolume) != v.maxSpeakerVolume;
        // Idioma del .ini (se puede cambiar desde el menú de ajustes); --lang manda sobre él
        if (!g_langForced)
            ds5::setLanguage(profiles.language >= 0 ? profiles.language : ds5::langFromWindows(GetUserDefaultUILanguage()));
        lowBatteryPct = profiles.lowBattery;
        kAutoWaitMs = DWORD(profiles.autoWaitSec) * 1000;
        shakeOn = profiles.shake;
        micStatsOn = profiles.micButtonStats;
        menuOn = profiles.settingsMenu;
        if (dsxOn.exchange(profiles.dsxMods) != profiles.dsxMods) applyDsx(profiles.dsxMods);
        if (!opt.noTray && profiles.statsHotkey != statsHotkey) { statsHotkey = profiles.statsHotkey; applyHotkey(statsHotkey); }
        simHapOn = v.simHaptics && !opt.noHaptics;
        simSpkOn = v.simSpeaker && speakerOn;
        simSens = v.sensitivity;
        simVoices = v.speakerVoices;
        fastSim = profiles.fastHaptics;
        voiceOn = profiles.voice;
        voiceVolume = profiles.voiceVolume;
        restoreAudioOn = profiles.restoreAudio;
        saverOn = profiles.batterySaver;
        if (g_lightPct.exchange(profiles.lightBrightness) != profiles.lightBrightness && !opt.noOutput) {
            modeLight();          // volver a mandar el color con el brillo nuevo
            replayGameState();    // (y el del juego, si puso uno)
        }
        const int wantMode = opt.mode >= 0 ? opt.mode : v.mode;
        std::printf(tr("\nProfile %s%s%s: mode %s, speaker x%.1f, haptics x%.1f%s\n"),
                    matched.empty() ? "general" : ("[" + matched + "]").c_str(),
                    currentGame.empty() ? "" : tr(" for "), currentGame.c_str(), ds5::padModeName(wantMode),
                    v.speakerGain, v.hapticGain, v.maxSpeakerVolume ? tr(", controller volume at maximum") : "");
        std::fflush(stdout);
        if (wantMode != padMode) switchMode(wantMode);
        else if (maxChanged) replayGameState();   // reenviar el volumen con el ajuste nuevo
    };
    {
        std::string text;
        if (readIni(text, iniTime)) profiles = ds5::ProfileSet::parse(text);
        applyProfile(true);
    }
    // Captura del sonido del juego para la háptica y el parlante simulados (modo Xbox/PS4)
    ds5::ProcessCapture procCap;
    ds5::LoopbackCapture outCap;
    bool simRunning = false;
    DWORD simPid = 0, simFailedPid = 0;
    std::string simSource;
    std::vector<float> simHap, simSpk;
    auto simFeed = [&](const float* f, size_t n, unsigned rate) {
        if (!simActive) return;
        ds5::SimFx::Config c;
        c.haptics = simHapOn;
        c.speaker = simSpkOn;
        c.sensitivity = simSens;
        c.hapticGain = profHapticGain;
        c.speakerGain = profSpeakerGain;
        c.speakerVoices = simVoices;
        simFx.configure(c);
        simSpk.clear();
        simFx.process(f, n, rate, simHap, simSpk);
#ifdef DS5_WITH_OPUS
        // El parlante va antes que la háptica: el hilo de envío manda en cuanto la háptica completa
        // un reporte, y el audio de ese reporte ya tiene que estar en la cola (si no, salía un
        // hueco de silencio). Mismo margen que con un juego de DualSense: con menos, los paquetes
        // de audio que llegan juntos se descartaban y el sonido se entrecortaba
        if (c.speaker && !simSpk.empty()) speakerFifo.push(simSpk.data(), simSpk.size() / 2);
#endif
        haptics->feed(simHap.data(), n, rate);
    };
    auto stopSim = [&] {
        if (!simRunning) return;
        simActive = false;
        procCap.stop();
        outCap.stop();
        simRunning = false;
    };
    auto updateSim = [&] {
        const bool want = padMode != ds5::kModePs5 && (simHapOn || simSpkOn) && currentPid != 0 && !btLost;
        if (want && simRunning && simPid == currentPid) return;
        stopSim();
        if (!want || currentPid == simFailedPid) return;
        simPid = currentPid;
        simActive = true;
        if (procCap.start(simPid, simFeed)) {
            simSource = tr("game sound only");
        } else if (outCap.start(L"", -1, -1, false, simFeed, [&](const std::string& m) {
                       std::lock_guard<std::mutex> lg(logMu);
                       std::printf("\n%s\n", m.c_str());
                   })) {
            simSource = tr("all Windows sound (this Windows can't capture a single program)");
        } else {
            simActive = false;
            simFailedPid = simPid;
            std::lock_guard<std::mutex> lg(logMu);
            std::printf(tr("\nCould not capture the game's sound: no simulated haptics or speaker.\n"));
            return;
        }
        simRunning = true;
        if (simSpkOn) routeSpeaker();
        std::lock_guard<std::mutex> lg(logMu);
        std::printf(tr("\nSimulated haptics%s from %s (sensitivity %d).\n"),
                    !simSpkOn ? "" : simVoices ? tr(", plus the sound with voices on the speaker,")
                                               : tr(", plus high-pitched sounds on the speaker,"), simSource.c_str(), simSens.load());
    };

    bool wasImported = false;
    DWORD importedSince = 0;
    while (!g_stop) {
        Sleep(500);
        // Se cerró el menú de ajustes: guardar lo elegido en ds5haptics.ini y volver a aplicar el perfil
        if (menuCommit) {
            std::vector<ds5::MenuChange> changes;
            {
                std::lock_guard<std::mutex> lk(menuMu);
                changes.swap(menuPending);
            }
            if (!changes.empty()) {
                bool modeChanged = false;
                std::string where;
                for (const auto& c : changes) {
                    if (c.item == ds5::kItemMode) modeChanged = true;
                    const std::string sec = "[" + (c.section.empty() ? std::string("general") : c.section) + "]";
                    if (where.find(sec) == std::string::npos) where += (where.empty() ? "" : ", ") + sec;
                }
                std::string text;
                FILETIME t{};
                if (readIni(text, t) && writeIni(ds5::iniApplyMenuChanges(text, changes))) {
                    // Releer ya, para que no cuente después como un cambio hecho a mano
                    std::string t2;
                    if (readIni(t2, iniTime)) profiles = ds5::ProfileSet::parse(t2);
                    if (modeChanged) { autoOverride = -1; autoWatching = false; }   // manda lo que eligió el jugador
                    std::printf(tr("\nSettings menu: %zu change(s) saved in ds5haptics.ini, in %s.\n"), changes.size(), where.c_str());
                } else {
                    std::printf(tr("\nSettings menu: could not save to ds5haptics.ini; the previous values are back.\n"));
                }
                applyProfile(true);   // (si no se pudo guardar, deshace lo que se había aplicado en vivo)
            }
            menuCommit = false;
        }
        // Agitar el mando: siguiente modo (xbox -> ps4 -> ps5 -> xbox), anotado en el perfil del juego
        if (shakeRequests.exchange(0) && shakeOn && opt.mode < 0) {
            const int cur = padMode;
            const int next = cur == ds5::kModeXbox ? ds5::kModePs4 : cur == ds5::kModePs4 ? ds5::kModePs5 : ds5::kModeXbox;
            autoOverride = next;
            autoWatching = false;
            std::printf(tr("\nController shaken: switching to %s mode"),
                        ds5::padModeName(next));
            if (!currentGame.empty()) {
                std::string sec = (!currentProfile.empty() && currentProfile != "?") ? currentProfile : ds5::ProfileSet::baseName(currentGame);
                if (appendIni(ds5::shakeProfileBlock(sec, next))) {
                    std::printf(tr(" and saving it in the [%s] profile.\n"), sec.c_str());
                    std::string t2;
                    if (readIni(t2, iniTime)) profiles = ds5::ProfileSet::parse(t2);
                } else {
                    std::printf(".\n");
                }
                std::printf(tr("If the game does not pick up the controller, restart it.\n"));
            } else {
                std::printf(".\n");
            }
            applyProfile(true);
        }
        updateSim();
        {
            // Restaurar la salida/micrófono de audio si Windows eligió al mando recién aparecido
            bool imp = server.imported();
            if (imp && !wasImported) importedSince = GetTickCount();
            wasImported = imp;
        }
        // Luz según la pantalla: solo con un juego abierto. Al terminar, vuelve el color de siempre
        {
            const bool want = profiles.screenLight && currentPid != 0 && !btLost;
            lightRhythmOn = profiles.lightRhythm;
            if (ambientWanted.exchange(want) && !want && !opt.noOutput) {
                for (int i = 0; i < 10 && ambientActive; ++i) Sleep(50);   // que el hilo de la luz suelte
                modeLight();
                replayGameState();
            }
        }
        if (tick % 4 == 2 && restoreAudioOn) {
            bool watching = importedSince && GetTickCount() - importedSince < 60000;
            std::wstring done = audioGuard.poll(watching);
            if (!done.empty())
                std::printf(tr("\nWindows had picked the controller as an audio device: switching back to %s.\n"),
                            narrow(done).c_str());
        }
        if (++tick % 4 == 0) {   // cada 2 s
            std::string text;
            FILETIME t{};
            if (readIni(text, t) && CompareFileTime(&t, &iniTime) != 0) {
                iniTime = t;
                profiles = ds5::ProfileSet::parse(text);
                std::printf(tr("\nds5haptics.ini changed: profiles reloaded.\n"));
                applyProfile(true);
            }
            // Se cerró el juego: volver al modo general (DualSense, barra azul)
            if (currentPid && !processAlive(currentPid)) {
                std::printf(tr("\n%s closed: back to the general profile.\n"), currentGame.c_str());
                closingGame = true;
                currentGame.clear();
                currentPid = 0;
                autoWatching = false;
                autoOverride = -1;
                applyProfile(true);
                closingGame = false;
            }
            bool full = false;
            DWORD fgPid = 0;
            std::string fg = foregroundExe(&full, &fgPid);
            std::string fgMatch;
            profiles.resolve(fg, &fgMatch);
            // Cambiar solo por una app con perfil o a pantalla completa (un juego): pasar un
            // momento al navegador no le quita el perfil al juego que está corriendo.
            if (!ignoredForeground(fg) && (full || !fgMatch.empty()) &&
                (ds5::ProfileSet::lower(fg) != ds5::ProfileSet::lower(currentGame) || fgPid != currentPid)) {
                currentGame = fg;
                currentPid = fgPid;
                autoOverride = -1;
                autoWatching = false;
                std::printf(tr("\nGame in the foreground: %s\n"), fg.c_str());
                applyProfile(true);
                // Modo automático (xbox o ps4): solo para juegos sin "modo" en su perfil, con el modo general en ps5
                if (profiles.autoXbox && opt.mode < 0 && profiles.explicitMode(fg) < 0 &&
                    profiles.general.mode == ds5::kModePs5 && padMode == ds5::kModePs5 &&
                    !usedDualSense.count(ds5::ProfileSet::baseName(fg))) {
                    // ¿Usó el DualSense desde que arrancó el juego? Entonces lo admite.
                    unsigned long long age = processAgeMs(fgPid);
                    DWORD nowA = GetTickCount();
                    bool usedSinceStart = lastDsActivity && age && (nowA - lastDsActivity) <= age + 2000;
                    // Si el DualSense virtual apareció después de que arrancó el juego (por un cambio
                    // de modo), el juego pudo no verlo: no se puede juzgar, mejor no tocar nada.
                    bool dsSinceStart = age && (nowA - dsPresentSince.load()) >= age + 3000;
                    if (usedSinceStart) usedDualSense[ds5::ProfileSet::baseName(fg)] = true;
                    else if (dsSinceStart) {
                        autoWatching = true;
                        autoSince = autoTick = nowA;
                        autoPlayedMs = 0;
                        std::printf(tr("Game without a profile: watching whether it uses the DualSense while you play (%u s of controller use; loading screens don't count). If not, switching to %s mode.\n"),
                                    unsigned(kAutoWaitMs / 1000), ds5::padModeName(profiles.autoMode));
                    }
                }
            }
        }
        // Actividad del juego sobre el DualSense virtual (pedidos de calibración, luces, gatillos)
        {
            unsigned c = vds.outputs() + vds.featureRequests();
            if (c != lastDsCount) { lastDsCount = c; lastDsActivity = GetTickCount(); }
        }
        if (autoWatching) {
            DWORD nowA = GetTickCount();
            // Solo cuenta el tiempo en que el jugador usa el mando: la primera vez muchos juegos
            // compilan shaders o cargan un buen rato antes de abrir el mando, y eso no es "no usar
            // el DualSense"
            if (nowA - lastPlayMs.load() < 1500) autoPlayedMs += nowA - autoTick;
            autoTick = nowA;
            if (lastDsActivity && lastDsActivity >= autoSince) {
                autoWatching = false;
                usedDualSense[ds5::ProfileSet::baseName(currentGame)] = true;
                std::printf(tr("\n%s uses the DualSense: staying in PS5 mode.\n"), currentGame.c_str());
            } else if (autoPlayedMs >= kAutoWaitMs && !usesGamepadApi(currentPid)) {
                autoWatching = false;
                std::printf(tr("\n%s does not use controllers: nothing changed.\n"), currentGame.c_str());
            } else if (autoPlayedMs >= kAutoWaitMs) {
                autoWatching = false;
                autoOverride = profiles.autoMode == ds5::kModePs4 ? ds5::kModePs4 : ds5::kModeXbox;
                std::printf(tr("\n%s did not use the DualSense in %u s of play: switching to %s mode"), currentGame.c_str(),
                            unsigned(kAutoWaitMs / 1000), ds5::padModeName(autoOverride));
                if (appendIni(ds5::autoProfileBlock(currentGame, autoOverride))) {
                    std::printf(tr(" and saving it in ds5haptics.ini as [%s].\n"),
                                ds5::ProfileSet::baseName(currentGame).c_str());
                    // Evitar que la recarga del archivo cuente como un cambio hecho a mano
                    std::string t2;
                    if (readIni(t2, iniTime)) profiles = ds5::ProfileSet::parse(t2);
                } else {
                    std::printf(tr(" (could not save it in ds5haptics.ini).\n"));
                }
                std::printf(tr("If the game does not pick up the controller, restart it.\n"));
                applyProfile(true);
            }
        }
        {   // Valores del momento, para cuando se abra el menú de ajustes
            ds5::MenuContext c;
            std::string matched;
            const ds5::ProfileValues v = profiles.resolve(currentGame, &matched);
            if (!currentGame.empty()) c.section = !matched.empty() ? matched : ds5::ProfileSet::baseName(currentGame);
            c.values.haptics = v.hapticGain;
            c.values.speaker = v.speakerGain;
            c.values.mode = opt.mode >= 0 ? opt.mode : autoOverride >= 0 ? autoOverride : v.mode;
            c.values.light = profiles.lightBrightness;
            c.values.screenLight = profiles.screenLight;
            c.values.sensitivity = v.sensitivity;
            c.values.voice = profiles.voice;
            c.values.voiceVolume = std::clamp(int(std::lround(profiles.voiceVolume)), 1, 10);
            c.modeLocked = opt.mode >= 0;
            c.values.language = profiles.language;
            c.langLocked = g_langForced;
            c.autoLang = ds5::langFromWindows(GetUserDefaultUILanguage());
            std::lock_guard<std::mutex> lk(menuMu);
            menuCtx = c;
        }
        DWORD now = GetTickCount();
        unsigned in = inputs.load();
        double hz = (in - lastInputs) * 1000.0 / std::max<DWORD>(1, now - lastT);
        lastInputs = in;
        lastT = now;
        float pk = std::min(1.0f, haptics->takePeak());
        if (!opt.noTray) {
            ds5ui::Stats st;
            const int pmS = padMode;
            const bool confS = pmS == ds5::kModePs4 ? vps4.configured() : pmS == ds5::kModeXbox ? vxbox.configured() : vds.configured();
            st.winState = server.imported() ? (confS ? tr("virtual controller connected") : tr("connecting the virtual controller..."))
                                            : tr("waiting for usbip-win2");
            st.btOk = !btLost;
            st.inputHz = btLost ? 0 : hz;
            st.mode = pmS;
            st.game = currentGame;
            st.profile = currentProfile == "?" ? "" : currentProfile;
            st.battery = batteryPct;
            st.charging = batteryCharging;
            st.full = batteryCharging && batteryPct >= 100;
            st.lowWarn = micPulsing;
            st.hapticState = opt.noHaptics ? "desactivada"
                             : (pmS != ds5::kModePs5 && simRunning) ? tr("simulated")
                             : vds.speakerStreaming() ? (hapticActive ? "activa" : tr("silent")) : tr("game sends none");
            st.hapticLevel = (pmS != ds5::kModePs5 && simRunning) ? simFx.level() : pk;
            st.hapticGain = profHapticGain;
            unsigned wc = writeCount.exchange(0);
            unsigned long long ws = writeUsSum.exchange(0);
            st.writeMs = wc ? ws / 1000.0 / wc : -1;
            if (pmS == ds5::kModePs5 && vds.speakerStreaming() && hapticActive) {
                // Lo que agrega ds5haptics: lo que espera en el búfer + juntar un reporte + enviarlo
                double fill = opt.fast ? ds5::kReportPeriodSec * 1000 / 2 : 0;
                st.ownLatencyMs = haptics->bufferedMs() + fill + (st.writeMs >= 0 ? st.writeMs : 0);
            }
            st.gaps = hapticGaps;
            {   // ahorro de batería: % de envíos evitados por silencio (desde que arrancó)
                const unsigned sv = savedReports, sent = hapticReports;
                st.savedPct = (sv + sent) ? int(100.0 * sv / double(sv + sent) + 0.5) : 0;
                st.saverOn = saverOn;
            }
            st.speakerEnabled = speakerOn;
            st.speakerStreaming = vds.speakerStreaming() || (pmS != ds5::kModePs5 && simRunning && simSpkOn);
            st.gameVolume = lastGameVolume;
            st.volumeForced = profMaxVolume;
            st.speakerGain = profSpeakerGain;
            st.trigR = trigR;
            st.trigL = trigL;
            st.dsxMod = dsxPackets > 0 && GetTickCount() - dsxLastMs < 30000;
            st.gameOutputs = vds.outputs();
            st.menuHint = menuOn;
            tray.update(st);
        }
        if (opt.quiet) continue;
        int bars = int(pk * 10 + 0.5f);
        std::string meter = std::string(size_t(bars), '#') + std::string(size_t(10 - bars), '.');
        const char* hstate = opt.noHaptics ? "desactivada"
                             : vds.speakerStreaming() ? (hapticActive ? "activa" : "silencio")
                                                      : tr("no audio");
        char lat[64] = "";
        if (vds.speakerStreaming()) {
            if (opt.fast) std::snprintf(lat, sizeof(lat), tr(" | gaps %u%s"), hapticGaps.load(),
                                        speakerOn ? (speakerErrors ? tr(" | speaker: Opus ERROR") : tr(" | speaker")) : "");
            else std::snprintf(lat, sizeof(lat), tr(" | buffer %2.0fms dropouts %u"), haptics->bufferedMs(), haptics->underruns());
        }
        const int pm = padMode;
        const bool conf = pm == ds5::kModePs4 ? vps4.configured() : pm == ds5::kModeXbox ? vxbox.configured() : vds.configured();
        const unsigned outs = pm == ds5::kModePs4 ? vps4.outputs() : pm == ds5::kModeXbox ? vxbox.outputs() : vds.outputs();
        char batt[16] = "";
        if (batteryPct >= 0) std::snprintf(batt, sizeof(batt), " %d%%%s", batteryPct.load(), batteryCharging ? "+" : "");
        const char* state = server.imported() ? (conf ? "conectado" : "enumerando") : tr("waiting");
        // Línea corta (cabe en 100 columnas) para que la consola no la parta
        if (pm != ds5::kModePs5)
            std::printf(tr("\r %s | mode %s | BT %s %3.0fHz%s | outputs %-5u%s | %s hits %u speaker %u      "),
                        state, ds5::padModeName(pm), btLost ? "PERDIDO" : "ok", hz, batt, outs,
                        outErrors ? (" err " + std::to_string(outErrors.load())).c_str() : "",
                        simRunning ? tr("simulated haptics") : tr("classic rumble"), simFx.impacts(), simFx.speakerHits());
        else
            std::printf(tr("\r %s | BT %s %3.0fHz%s | outputs %-5u%s | haptics [%s] %-9s%s    "),
                        state, btLost ? "PERDIDO" : "ok", hz, batt, outs,
                        outErrors ? (" err " + std::to_string(outErrors.load())).c_str() : "",
                        meter.c_str(), hstate, lat);
        std::fflush(stdout);
    }

    std::printf(tr("\nClosing the virtual controller...\n"));
    simActive = false;
    procCap.stop();
    outCap.stop();
    trayPtr = nullptr;
    tray.stop();
    server.stop();
    btThread.join();
    hapticThread.join();
    ambientThread.join();
    sayCv.notify_all();
    voiceThread.join();
    CoUninitialize();
    WSACleanup();
    return 0;
}

static void usage() {
    std::printf("ds5haptics %s\n", DS5_VERSION);
    std::printf(
        tr("ds5haptics — DualSense over Bluetooth with haptics\n\nUsage:\n  ds5haptics list                      List connected DualSense controllers\n  ds5haptics info                      Check full mode and writing (green light bar)\n  ds5haptics test sine [Hz] [sec]      Sine (default 150 Hz, 3 s)\n  ds5haptics test sweep [sec]          40-400 Hz sweep\n  ds5haptics test pulses [sec]         Taps alternating left/right\n  ds5haptics play file.wav             Play a WAV file as haptics\n  ds5haptics raw file.raw              Raw s8 stereo 3000 Hz (SAxense format)\n  ds5haptics sources                   List Windows audio outputs\n  ds5haptics live                      Turn whatever plays on the PC into haptics\n  ds5haptics virtual                   Create a virtual USB DualSense (needs usbip-win2)\n  ds5haptics background               Same as 'virtual --speaker', without a window\n  ds5haptics stop                      Stop the background instance\n  ds5haptics autostart on|off|status   Start by itself with Windows\n  ds5haptics hidhide-setup             Set up HidHide automatically\n  ds5haptics config                    Open per-game profiles (mode, speaker, haptics, battery)\n  ds5haptics battery                   Show the controller battery\n\nGeneral options:\n  --device N      Use controller N from 'list'\n  --gain G        Extra gain (1.0; live without AGC: 2.0)\n  --ch L,R        Channels to use, from 1 (4-channel WAV: 3,4; live: 1,2)\n  --loop          Repeat the file until Ctrl+C\n  --setreport     Send with HidD_SetOutputReport instead of WriteFile\n  --seq           Experimental: number reports in the high nibble of byte 1\n  --no-lightbar   Do not change the light bar color\n  --lang CODE     Language: en, es, ko, ja, zh, zh-tw, de, fr, pt, it, ru (default: the Windows language)\n\n'live' options:\n  --source N      Output to capture, from 'sources' (default: the default output)\n  --lowpass Hz    Low-pass to keep bass and hits (300; 0 = off)\n  --gate X        Below this level there is no vibration (0.001 with AGC, 0.01 without; 0 = off)\n  --latency ms    Pre-buffer: less = faster, more = fewer dropouts (25)\n  --level X       Fixed haptics intensity, 0.05-1.0 (0.9 = 90%%)\n  --agc-release ms  How fast it adapts when the volume drops (1000)\n  --no-agc        No fixed intensity: haptics follow the audio volume\n  --no-volcomp    Do not compensate the Windows volume\n\n'virtual' options:\n  --mode M        ps5, ps4 or xbox: how games see the controller (otherwise profiles decide)\n  --no-attach     Do not run 'usbip attach' (attach it by hand)\n  --wait          Wait for the controller to be turned on instead of exiting\n  --no-tray       No tray icon or stats panel\n  --log file      Write the output to a file (no status line)\n  --no-output     Diagnostics: do not forward game outputs to the controller\n  --no-haptics    Do not turn game audio into haptics\n  --strip-audio-flags  Diagnostics: do not forward the game's audio settings\n  --gain G        Native haptics gain (1.0)\n  --speaker       Experimental: the controller speaker sound too\n  --normal        Pre-buffered mode (the default is direct mode, with lower latency)\n  --report-bytes N  Experimental, direct mode: 32 = a report every 5.3 ms (default 64)\n  --latency ms    Pre-buffer for normal mode (20)\n"));
}

int wmain(int argc, wchar_t** wargv) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCtrlHandler(onCtrl, TRUE);

    std::vector<std::string> args;
    for (int i = 1; i < argc; ++i) args.push_back(narrow(wargv[i]));

    // Idioma: --lang, si no "idioma" en ds5haptics.ini, si no el de Windows
    {
        int lang = -1;
        for (size_t i = 0; i + 1 < args.size(); ++i)
            if (args[i] == "--lang") {
                std::string l = ds5::ProfileSet::lower(args[i + 1]);
                lang = ds5::langFromName(l);
            }
        g_langForced = lang >= 0;
        if (lang < 0) {
            std::string text;
            FILETIME t{};
            if (readIni(text, t)) lang = ds5::ProfileSet::parse(text).language;
        }
        if (lang < 0) lang = ds5::langFromWindows(GetUserDefaultUILanguage());
        ds5::setLanguage(lang);
    }

    Options opt;
    std::vector<std::string> pos;
    for (size_t i = 0; i < args.size(); ++i) {
        const std::string& a = args[i];
        auto next = [&](const char* name) -> std::string {
            if (i + 1 >= args.size()) { std::printf(tr("Missing value for %s\n"), name); std::exit(2); }
            return args[++i];
        };
        if (a == "--device") opt.device = std::atoi(next("--device").c_str());
        else if (a == "--gain") { opt.gain = float(std::atof(next("--gain").c_str())); opt.gainSet = true; }
        else if (a == "--source") opt.source = std::atoi(next("--source").c_str());
        else if (a == "--lowpass") { opt.lowpass = float(std::atof(next("--lowpass").c_str())); opt.lowpassSet = true; }
        else if (a == "--gate") { opt.gate = float(std::atof(next("--gate").c_str())); opt.gateSet = true; }
        else if (a == "--no-agc") opt.agc = false;
        else if (a == "--level") opt.level = std::clamp(float(std::atof(next("--level").c_str())), 0.05f, 1.0f);
        else if (a == "--agc-release") opt.agcRelease = std::max(50.0f, float(std::atof(next("--agc-release").c_str())));
        else if (a == "--no-volcomp") opt.volComp = false;
        else if (a == "--no-attach") opt.noAttach = true;
        else if (a == "--no-output") opt.noOutput = true;
        else if (a == "--strip-audio-flags") opt.stripAudioFlags = true;
        else if (a == "--no-haptics") opt.noHaptics = true;
        else if (a == "--fast") opt.fast = true;
        else if (a == "--normal") opt.fast = false;
        else if (a == "--speaker") opt.speaker = true;
        else if (a == "--mode") {
            opt.mode = ds5::parsePadMode(next("--mode"));
            if (opt.mode < 0) { std::printf(tr("--mode must be ps5, ps4 or xbox\n")); return 2; }
        }
        else if (a == "--wait") opt.wait = true;
        else if (a == "--no-tray") opt.noTray = true;
        else if (a == "--lang") next("--lang");   // ya se aplicó al arrancar
        else if (a == "--quiet") opt.quiet = true;
        else if (a == "--log") { opt.logFile = next("--log"); opt.quiet = true; }
        else if (a == "--report-bytes") {
            opt.reportBytes = std::atoi(next("--report-bytes").c_str()) & ~1;
            if (opt.reportBytes < 16 || opt.reportBytes > 64) { std::printf(tr("--report-bytes must be between 16 and 64\n")); return 2; }
        }
        else if (a == "--latency") { opt.latency = std::max(11.0f, float(std::atof(next("--latency").c_str()))); opt.latencySet = true; }
        else if (a == "--ch") {
            std::string v = next("--ch");
            if (std::sscanf(v.c_str(), "%d,%d", &opt.chL, &opt.chR) != 2) { std::printf(tr("--ch expects L,R\n")); return 2; }
            opt.chL--; opt.chR--;
        }
        else if (a == "--loop") opt.loop = true;
        else if (a == "--setreport") opt.setOutputReport = true;
        else if (a == "--seq") opt.seq = true;
        else if (a == "--no-lightbar") opt.noLightbar = true;
        else if (a == "-h" || a == "--help") { usage(); return 0; }
        else pos.push_back(a);
    }
    if (pos.empty()) {
        // ¿Doble clic? Entonces la consola es solo nuestra (desde cmd o PowerShell hay más procesos)
        DWORD ids[4];
        if (GetConsoleProcessList(ids, 4) <= 1) return cmdOpen();
        usage();
        return 0;
    }

    const std::string& cmd = pos[0];
    auto num = [&](size_t i, double def) { return pos.size() > i ? std::atof(pos[i].c_str()) : def; };
    float amp = std::min(1.0f, 0.8f * opt.gain);

    if (cmd == "list") return cmdList();
    if (cmd == "info") return cmdInfo(opt);
    if (cmd == "sources") return cmdSources();
    if (cmd == "live") return cmdLive(opt);
    if (cmd == "virtual") {
        if (!opt.logFile.empty()) {
            FILE* f = _wfreopen(widen(opt.logFile).c_str(), L"w", stdout);
            if (f) { setvbuf(stdout, nullptr, _IOLBF, 1024); std::printf(tr("ds5haptics in the background\n")); }
        }
        return cmdVirtual(opt);
    }
    if (cmd == "background") return cmdBackground(std::vector<std::string>(pos.begin() + 1, pos.end()));
    if (cmd == "stop") return cmdStop();
    if (cmd == "autostart") return cmdAutostart(pos.size() > 1 ? pos[1] : "status");
    if (cmd == "hidhide-setup") return cmdHidHideSetup();
    if (cmd == "config") return cmdConfig();
    if (cmd == "version" || cmd == "--version") { std::printf("ds5haptics %s\n", DS5_VERSION); return 0; }
    if (cmd == "battery" || cmd == "bateria") return cmdBattery(opt);

    std::vector<int8_t> pcm;
    if (cmd == "test") {
        std::string kind = pos.size() > 1 ? pos[1] : "sine";
        if (kind == "sine") pcm = ds5::genSine(num(2, 150), num(3, 3), amp, 0);
        else if (kind == "sweep") pcm = ds5::genSweep(40, 400, num(2, 4), amp);
        else if (kind == "pulses") pcm = ds5::genPulses(num(2, 4), amp);
        else { std::printf(tr("Unknown test: %s\n"), kind.c_str()); return 2; }
    } else if (cmd == "play" && pos.size() > 1) {
        ds5::AudioBuffer ab;
        std::string err;
        if (!ds5::loadWav(pos[1], ab, err)) { std::printf("WAV: %s\n", err.c_str()); return 1; }
        int l = opt.chL, r = opt.chR;
        if (l < 0) { if (ab.channels >= 4) { l = 2; r = 3; } else { l = 0; r = ab.channels > 1 ? 1 : 0; } }
        std::printf(tr("WAV: %u Hz, %u channels, %.2f s -> using channels %d and %d\n"),
                    ab.sampleRate, ab.channels, double(ab.frames()) / ab.sampleRate, l + 1, r + 1);
        std::vector<float> st;
        ds5::pickStereo(ab, l, r, st);
        pcm = ds5::toS8(ds5::resampleStereo(st, ab.sampleRate, ds5::kSampleRate), opt.gain);
    } else if (cmd == "raw" && pos.size() > 1) {
        std::string err;
        if (!ds5::loadRawS8(pos[1], pcm, err)) { std::printf("RAW: %s\n", err.c_str()); return 1; }
        if (opt.gain != 1.0f) for (auto& s : pcm) s = int8_t(std::clamp(int(s * opt.gain), -127, 127));
    } else {
        usage();
        return 2;
    }
    if (pcm.empty()) { std::printf(tr("No samples to send.\n")); return 1; }
    return playBuffer(pcm, opt);
}
