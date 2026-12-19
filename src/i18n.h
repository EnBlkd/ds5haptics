// SPDX-License-Identifier: MPL-2.0
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
//
// i18n.h — Message language. English is the source language: the code says
// tr("English text") and each other language has a catalog (src/lang/*.h) that maps the
// English text to its translation. A text that a catalog does not have falls back to the
// catalog's parent language (Rioplatense Spanish -> Spanish) and finally to English, so a
// partial translation is always usable.
//
//   tr("Battery")             UTF-8, for printf and std::string
//   trw(L"Battery")           the same, wide (Win32 menus and GDI text)
//   trc("light", "off")       same English text, different translation by context: the
//                             catalog key is "light|off"
//
// The language is chosen at startup (--lang, "language" in ds5haptics.ini, or the Windows
// display language) and does not change afterwards.
//
// Adding a language: create src/lang/xx.h with its entries, add it to Lang and to the
// kLangs table below, and run scripts/check_i18n.py (it verifies that every key exists in
// the code and that the printf placeholders match).
#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>

namespace ds5 {

enum Lang {
    kLangEn = 0,
    kLangEs,
    kLangEsAr,     // "argento": Spanish with Rioplatense idioms in a few messages
    kLangKo,
    kLangJa,
    kLangZhHans,
    kLangZhHant,
    kLangDe,
    kLangFr,
    kLangPt,
    kLangIt,
    kLangRu,
    kLangCount
};

struct LangEntry {
    const char* en;
    const char* text;
};

}  // namespace ds5

#include "lang/es.h"
#include "lang/es_ar.h"
#include "lang/ko.h"
#include "lang/ja.h"
#include "lang/zh_hans.h"
#include "lang/zh_hant.h"
#include "lang/de.h"
#include "lang/fr.h"
#include "lang/pt.h"
#include "lang/it.h"
#include "lang/ru.h"

namespace ds5 {

struct LangInfo {
    const char* code;        // what goes in "language = ..."
    const char* name;        // its own name, for the docs and messages
    const LangEntry* entries;
    size_t count;
    int parent;              // catalog to try before English (-1 = none)
    unsigned winPrimary;     // Windows primary language id (for the display language and the voice)
};

#define DS5_CATALOG(a) a, sizeof(a) / sizeof(a[0])
inline const LangInfo& langInfo(int lang) {
    static const LangInfo kLangs[kLangCount] = {
        {"en", "English", nullptr, 0, -1, 0x09},
        {"es", "Espa\xc3\xb1ol", DS5_CATALOG(kLangEsEntries), -1, 0x0A},
        {"argento", "Espa\xc3\xb1ol rioplatense", DS5_CATALOG(kLangEsArEntries), kLangEs, 0x0A},
        {"ko", "\xed\x95\x9c\xea\xb5\xad\xec\x96\xb4", DS5_CATALOG(kLangKoEntries), -1, 0x12},
        {"ja", "\xe6\x97\xa5\xe6\x9c\xac\xe8\xaa\x9e", DS5_CATALOG(kLangJaEntries), -1, 0x11},
        {"zh", "\xe7\xae\x80\xe4\xbd\x93\xe4\xb8\xad\xe6\x96\x87", DS5_CATALOG(kLangZhHansEntries), -1, 0x04},
        {"zh-tw", "\xe7\xb9\x81\xe9\xab\x94\xe4\xb8\xad\xe6\x96\x87", DS5_CATALOG(kLangZhHantEntries), -1, 0x04},
        {"de", "Deutsch", DS5_CATALOG(kLangDeEntries), -1, 0x07},
        {"fr", "Fran\xc3\xa7" "ais", DS5_CATALOG(kLangFrEntries), -1, 0x0C},
        {"pt", "Portugu\xc3\xaas", DS5_CATALOG(kLangPtEntries), -1, 0x16},
        {"it", "Italiano", DS5_CATALOG(kLangItEntries), -1, 0x10},
        {"ru", "\xd0\xa0\xd1\x83\xd1\x81\xd1\x81\xd0\xba\xd0\xb8\xd0\xb9", DS5_CATALOG(kLangRuEntries), -1, 0x19},
    };
    return kLangs[lang >= 0 && lang < kLangCount ? lang : 0];
}
#undef DS5_CATALOG

namespace i18n_detail {

using Table = std::unordered_map<std::string_view, const char*>;

// The table of a language: its own entries over its parent's. Built once, never freed.
inline const Table* tableFor(int lang) {
    static std::mutex mu;
    static const Table* tables[kLangCount] = {};
    if (lang <= kLangEn || lang >= kLangCount) return nullptr;
    std::lock_guard<std::mutex> lk(mu);
    if (!tables[lang]) {
        auto* t = new Table();
        const LangInfo& li = langInfo(lang);
        for (size_t i = 0; i < li.count; ++i) (*t)[li.entries[i].en] = li.entries[i].text;
        for (int p = li.parent; p > kLangEn && p < kLangCount; p = langInfo(p).parent) {
            const LangInfo& pi = langInfo(p);
            for (size_t i = 0; i < pi.count; ++i) t->emplace(pi.entries[i].en, pi.entries[i].text);
        }
        tables[lang] = t;
    }
    return tables[lang];
}

inline std::atomic<int>& langFlag() {
    static std::atomic<int> l{kLangEn};
    return l;
}
inline std::atomic<const Table*>& tableFlag() {
    static std::atomic<const Table*> t{nullptr};
    return t;
}

// UTF-8 <-> wide, portable (wchar_t is UTF-16 on Windows and UTF-32 elsewhere)
inline std::string toUtf8(const wchar_t* w) {
    std::string out;
    for (size_t i = 0; w[i]; ++i) {
        uint32_t c = uint32_t(w[i]);
        if (sizeof(wchar_t) == 2 && c >= 0xD800 && c <= 0xDBFF && w[i + 1]) {
            c = 0x10000 + ((c - 0xD800) << 10) + (uint32_t(w[i + 1]) - 0xDC00);
            ++i;
        }
        if (c < 0x80) out += char(c);
        else if (c < 0x800) { out += char(0xC0 | (c >> 6)); out += char(0x80 | (c & 0x3F)); }
        else if (c < 0x10000) { out += char(0xE0 | (c >> 12)); out += char(0x80 | ((c >> 6) & 0x3F)); out += char(0x80 | (c & 0x3F)); }
        else { out += char(0xF0 | (c >> 18)); out += char(0x80 | ((c >> 12) & 0x3F)); out += char(0x80 | ((c >> 6) & 0x3F)); out += char(0x80 | (c & 0x3F)); }
    }
    return out;
}
inline std::wstring toWide(const char* s) {
    std::wstring out;
    const unsigned char* p = reinterpret_cast<const unsigned char*>(s);
    while (*p) {
        uint32_t c = *p++;
        int extra = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
        if (extra) c &= 0x3Fu >> extra;
        for (; extra > 0 && (*p & 0xC0) == 0x80; --extra) c = (c << 6) | (*p++ & 0x3F);
        if (sizeof(wchar_t) == 2 && c >= 0x10000) {
            c -= 0x10000;
            out += wchar_t(0xD800 + (c >> 10));
            out += wchar_t(0xDC00 + (c & 0x3FF));
        } else {
            out += wchar_t(c);
        }
    }
    return out;
}

}  // namespace i18n_detail

inline void setLanguage(int lang) {
    if (lang < 0 || lang >= kLangCount) lang = kLangEn;
    i18n_detail::tableFlag() = i18n_detail::tableFor(lang);
    i18n_detail::langFlag() = lang;
}
inline int language() { return i18n_detail::langFlag().load(std::memory_order_relaxed); }
inline bool isEnglish() { return language() == kLangEn; }
// Spanish (either one): decides the key names of a ds5haptics.ini created from scratch
inline bool isSpanish() { return language() == kLangEs || language() == kLangEsAr; }

// "ko", "korean", "한국어"... -> Lang; -1 if it is not a language (e.g. "auto")
inline int langFromName(std::string v) {
    for (char& c : v)
        if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
        else if (c == '_') c = '-';
    static const struct { const char* name; int lang; } kNames[] = {
        {"en", kLangEn}, {"english", kLangEn}, {"ingles", kLangEn}, {"ingl\xc3\xa9s", kLangEn}, {"en-us", kLangEn}, {"en-gb", kLangEn},
        {"es", kLangEs}, {"spanish", kLangEs}, {"espanol", kLangEs}, {"espa\xc3\xb1ol", kLangEs}, {"es-es", kLangEs},
        {"argento", kLangEsAr}, {"es-ar", kLangEsAr}, {"ar", kLangEsAr}, {"rioplatense", kLangEsAr},
        {"ko", kLangKo}, {"korean", kLangKo}, {"ko-kr", kLangKo}, {"kr", kLangKo}, {"\xed\x95\x9c\xea\xb5\xad\xec\x96\xb4", kLangKo},
        {"ja", kLangJa}, {"japanese", kLangJa}, {"ja-jp", kLangJa}, {"jp", kLangJa}, {"\xe6\x97\xa5\xe6\x9c\xac\xe8\xaa\x9e", kLangJa},
        {"zh", kLangZhHans}, {"chinese", kLangZhHans}, {"zh-cn", kLangZhHans}, {"zh-hans", kLangZhHans}, {"cn", kLangZhHans},
        {"\xe7\xae\x80\xe4\xbd\x93\xe4\xb8\xad\xe6\x96\x87", kLangZhHans}, {"\xe4\xb8\xad\xe6\x96\x87", kLangZhHans},
        {"zh-tw", kLangZhHant}, {"zh-hant", kLangZhHant}, {"zh-hk", kLangZhHant}, {"tw", kLangZhHant},
        {"\xe7\xb9\x81\xe9\xab\x94\xe4\xb8\xad\xe6\x96\x87", kLangZhHant},
        {"de", kLangDe}, {"german", kLangDe}, {"deutsch", kLangDe}, {"de-de", kLangDe},
        {"fr", kLangFr}, {"french", kLangFr}, {"francais", kLangFr}, {"fran\xc3\xa7" "ais", kLangFr}, {"fr-fr", kLangFr},
        {"pt", kLangPt}, {"portuguese", kLangPt}, {"portugues", kLangPt}, {"portugu\xc3\xaas", kLangPt}, {"pt-br", kLangPt}, {"pt-pt", kLangPt}, {"br", kLangPt},
        {"it", kLangIt}, {"italian", kLangIt}, {"italiano", kLangIt}, {"it-it", kLangIt},
        {"ru", kLangRu}, {"russian", kLangRu}, {"\xd0\xa0\xd1\x83\xd1\x81\xd1\x81\xd0\xba\xd0\xb8\xd0\xb9", kLangRu}, {"ru-ru", kLangRu}, {"\xd1\x80\xd1\x83\xd1\x81\xd1\x81\xd0\xba\xd0\xb8\xd0\xb9", kLangRu},
    };
    for (const auto& n : kNames)
        if (v == n.name) return n.lang;
    return -1;
}

// Windows display language (a LANGID) -> Lang; English for anything without a catalog
inline int langFromWindows(unsigned langId) {
    const unsigned primary = langId & 0x3FF;
    if (primary == 0x04) {
        // Traditional: Taiwan (0x0404), Hong Kong (0x0C04), Macao (0x1404), zh-Hant (0x7C04)
        const bool hant = langId == 0x0404 || langId == 0x0C04 || langId == 0x1404 || langId == 0x7C04;
        return hant ? kLangZhHant : kLangZhHans;
    }
    for (int l = kLangEs; l < kLangCount; ++l)
        if (l != kLangEsAr && l != kLangZhHant && langInfo(l).winPrimary == primary) return l;
    return kLangEn;
}

// format_arg: the compiler checks the %d/%s of the English text in every printf.
// (scripts/check_i18n.py and tests/test_i18n.cpp verify that the translations have the same.)
#if defined(__GNUC__) || defined(__clang__)
#define DS5_FORMAT_ARG(n) __attribute__((format_arg(n)))
#else
#define DS5_FORMAT_ARG(n)
#endif

// Marks a text that is translated later, through a variable (so check_i18n.py finds it)
#define DS5_TR_MARK(text) text

DS5_FORMAT_ARG(1) inline const char* tr(const char* en) {
    const i18n_detail::Table* t = i18n_detail::tableFlag().load(std::memory_order_relaxed);
    if (!t) return en;
    auto it = t->find(std::string_view(en));
    return it == t->end() ? en : it->second;
}

// Same English text, a different translation depending on the context ("light|off")
inline const char* trc(const char* context, const char* en) {
    const i18n_detail::Table* t = i18n_detail::tableFlag().load(std::memory_order_relaxed);
    if (!t) return en;
    std::string key = std::string(context) + "|" + en;
    auto it = t->find(std::string_view(key));
    return it == t->end() ? tr(en) : it->second;
}

// Wide version. The returned pointer stays valid for the life of the program.
inline const wchar_t* trw(const wchar_t* en) {
    const int lang = language();
    if (lang == kLangEn) return en;
    static std::mutex mu;
    static std::map<std::pair<int, std::wstring>, std::wstring> cache;
    std::lock_guard<std::mutex> lk(mu);
    auto key = std::make_pair(lang, std::wstring(en));
    auto it = cache.find(key);
    if (it == cache.end()) {
        const std::string en8 = i18n_detail::toUtf8(en);
        const char* text = tr(en8.c_str());
        it = cache.emplace(key, text == en8.c_str() ? std::wstring(en) : i18n_detail::toWide(text)).first;
    }
    return it->second.c_str();
}

}  // namespace ds5
