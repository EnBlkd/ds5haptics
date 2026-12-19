// SPDX-License-Identifier: MPL-2.0
// Translation catalogs: every entry keeps the printf placeholders of its English text, no
// duplicated keys, fallback to the parent language and to English, wide and context lookups,
// and language names.
#include "i18n.h"
#include <cstdio>
#include <set>
#include <string>
#include <vector>

static int failures = 0;
#define CHECK(c, ...) do { if (!(c)) { std::printf("FAIL: " __VA_ARGS__); std::printf("\n"); ++failures; } } while (0)

// "%d", "%5.1f", "%zu", "%%"... in order
static std::vector<std::string> placeholders(const char* s) {
    std::vector<std::string> out;
    for (const char* p = s; *p; ++p) {
        if (*p != '%') continue;
        const char* q = p + 1;
        if (*q == '%') { out.push_back("%%"); p = q; continue; }
        while (*q && std::string("-+#0").find(*q) != std::string::npos) ++q;
        while (*q >= '0' && *q <= '9') ++q;
        if (*q == '.') { ++q; while (*q >= '0' && *q <= '9') ++q; }
        while (*q == 'h' || *q == 'l' || *q == 'z') ++q;
        if (*q && std::string("diuxXsfgc").find(*q) != std::string::npos) { out.push_back(std::string(p, q + 1)); p = q; }
    }
    return out;
}

static bool validUtf8(const char* s) {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(s);
    while (*p) {
        int extra = *p < 0x80 ? 0 : (*p >> 5) == 6 ? 1 : (*p >> 4) == 14 ? 2 : (*p >> 3) == 30 ? 3 : -1;
        if (extra < 0) return false;
        ++p;
        for (; extra > 0; --extra, ++p)
            if ((*p & 0xC0) != 0x80) return false;
    }
    return true;
}

int main() {
    using namespace ds5;
    // ---- every catalog ----
    for (int l = kLangEs; l < kLangCount; ++l) {
        const LangInfo& li = langInfo(l);
        CHECK(li.count > 0, "%s: empty catalog", li.code);
        std::set<std::string> seen;
        for (size_t i = 0; i < li.count; ++i) {
            const LangEntry& e = li.entries[i];
            CHECK(seen.insert(e.en).second, "%s: duplicated key '%s'", li.code, e.en);
            CHECK(placeholders(e.en) == placeholders(e.text), "%s: placeholders differ in '%s' -> '%s'", li.code, e.en, e.text);
            CHECK(e.text[0] != 0 && validUtf8(e.text), "%s: empty or invalid UTF-8 for '%s'", li.code, e.en);
            // A message that starts or ends with a line break keeps it (the log layout depends on it)
            const std::string en = e.en, tx = e.text;
            CHECK((en.front() == '\n') == (tx.front() == '\n') && (en.back() == '\n') == (tx.back() == '\n'),
                  "%s: leading/trailing line break differs in '%s'", li.code, e.en);
        }
        CHECK(langFromName(li.code) == l, "%s: the code selects the language", li.code);
        CHECK(langFromName(li.name) == l || l == kLangEsAr, "%s: its own name selects the language", li.code);
    }

    // ---- lookups ----
    setLanguage(kLangEn);
    CHECK(std::string(tr("Battery")) == "Battery" && isEnglish() && !isSpanish(), "English returns the text itself");
    CHECK(std::wstring(trw(L"Battery")) == L"Battery", "English, wide");
    setLanguage(kLangEs);
    CHECK(std::string(tr("Battery")) == "Bater\xc3\xad" "a" && isSpanish() && !isEnglish(), "Spanish (%s)", tr("Battery"));
    CHECK(std::wstring(trw(L"Battery")) == L"Bater\u00eda", "Spanish, wide");
    CHECK(trw(L"Battery") == trw(L"Battery"), "the wide pointer is stable");
    CHECK(std::string(tr("no such text")) == "no such text", "unknown text: English");
    CHECK(std::wstring(trw(L"no such text")) == L"no such text", "unknown text, wide: English");
    CHECK(std::string(trc("light", "off")) == "apagada" && std::string(tr("off")) == "desactivado", "context (%s / %s)", trc("light", "off"), tr("off"));
    CHECK(std::string(trc("nothing", "off")) == "desactivado", "unknown context: the plain translation");
    // Rioplatense: its own entries, the rest from Spanish
    setLanguage(kLangEsAr);
    CHECK(isSpanish() && std::string(tr("Battery")) == "Bater\xc3\xad" "a", "argento falls back to Spanish");
    CHECK(std::string(tr("\nController shaken: switching to %s mode")) == "\nAgitaste el joystick: pasamos a modo %s" &&
          std::wstring(trw(L"Battery")) == L"Bater\u00eda", "argento overrides only some");
    setLanguage(kLangKo);
    CHECK(std::string(tr("Battery")) == "\xeb\xb0\xb0\xed\x84\xb0\xeb\xa6\xac", "Korean (%s)", tr("Battery"));
    CHECK(std::wstring(trw(L"Battery")) == L"\ubc30\ud130\ub9ac", "Korean, wide");
    setLanguage(999);
    CHECK(language() == kLangEn, "out of range: English");

    // ---- names and Windows ids ----
    CHECK(langFromName("auto") == -1 && langFromName("") == -1 && langFromName("klingon") == -1, "not a language");
    CHECK(langFromName("EN") == kLangEn && langFromName("Korean") == kLangKo && langFromName("pt_BR") == kLangPt &&
          langFromName("zh-Hant") == kLangZhHant && langFromName("zh") == kLangZhHans && langFromName("argento") == kLangEsAr, "names");
    CHECK(langFromWindows(0x0412) == kLangKo && langFromWindows(0x0411) == kLangJa && langFromWindows(0x0409) == kLangEn &&
          langFromWindows(0x0C0A) == kLangEs && langFromWindows(0x2C0A) == kLangEs, "Windows ids");
    CHECK(langFromWindows(0x0804) == kLangZhHans && langFromWindows(0x0404) == kLangZhHant && langFromWindows(0x0C04) == kLangZhHant, "Chinese: simplified and traditional");
    CHECK(langFromWindows(0x0407) == kLangDe && langFromWindows(0x040C) == kLangFr && langFromWindows(0x0416) == kLangPt &&
          langFromWindows(0x0410) == kLangIt && langFromWindows(0x0419) == kLangRu && langFromWindows(0x041D) == kLangEn, "more Windows ids; unknown is English");

    // ---- UTF-8 <-> wide ----
    CHECK(i18n_detail::toUtf8(L"a\u00e9\ud55c") == "a\xc3\xa9\xed\x95\x9c" && i18n_detail::toWide("a\xc3\xa9\xed\x95\x9c") == L"a\u00e9\ud55c", "conversion");
    CHECK(i18n_detail::toUtf8(i18n_detail::toWide("\xf0\x9f\x8e\xae").c_str()) == "\xf0\x9f\x8e\xae", "conversion beyond the BMP");

    if (!failures) std::printf("OK: translation catalogs\n");
    return failures ? 1 : 0;
}
