#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Checks the translation catalogs (src/lang/*.h) against the code.

  python scripts/check_i18n.py            verify; exit code 1 on errors
  python scripts/check_i18n.py --list     print every English text used by the code (JSON)
  python scripts/check_i18n.py --missing  also list, per language, the texts without translation

Errors: a catalog key that no tr()/trw()/trc() call uses (a typo, or the English text
changed), duplicated keys, and translations whose printf placeholders differ from the
English text. Missing translations are not errors: they fall back to English.
"""
import glob, json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CALL = re.compile(r'(?<![A-Za-z0-9_])(tr|trw|trc|DS5_TR_MARK)\(')
CONTEXT_KEYS = set()
SPEC = re.compile(r'%(?:%|[-+#0]*\d*(?:\.\d+)?(?:hh|h|ll|l|z)?[diuxXsfgc])')


def literal_run(s, i):
    """Adjacent string literals starting at s[i] (after whitespace). Returns (text, end) or (None, i)."""
    parts = []
    while True:
        while i < len(s) and s[i] in ' \t\r\n':
            i += 1
        if i < len(s) and (s[i] == '"' or (s[i] == 'L' and s[i + 1:i + 2] == '"')):
            j = i + (2 if s[i] == 'L' else 1)
            start = j
            while s[j] != '"':
                j += 2 if s[j] == '\\' else 1
            parts.append(s[start:j])
            i = j + 1
        else:
            break
    if not parts:
        return None, i
    return decode(''.join(parts)), i


def decode(body):
    """C string literal body -> text (UTF-8 bytes given as \\x escapes are joined back)."""
    out = bytearray()
    i = 0
    simple = {'n': 10, 't': 9, 'r': 13, '\\': 92, '"': 34, "'": 39, '0': 0}
    while i < len(body):
        c = body[i]
        if c != '\\':
            out += c.encode('utf-8')
            i += 1
            continue
        n = body[i + 1]
        if n == 'x':
            j = i + 2
            while j < len(body) and body[j] in '0123456789abcdefABCDEF':
                j += 1
            out.append(int(body[i + 2:j], 16) & 0xFF)
            i = j
        elif n == 'u':
            out += chr(int(body[i + 2:i + 6], 16)).encode('utf-8')
            i += 6
        else:
            out.append(simple[n])
            i += 2
    return out.decode('utf-8')


def used_texts():
    used = {}
    files = glob.glob(os.path.join(ROOT, 'src', '*.h')) + glob.glob(os.path.join(ROOT, 'src', '*.cpp'))
    for path in sorted(files):
        if os.path.basename(path) == 'i18n.h':
            continue
        s = open(path, encoding='utf-8').read()
        for m in CALL.finditer(s):
            text, end = literal_run(s, m.end())
            if text is None:
                continue
            if m.group(1) == 'trc':
                rest = s[end:].lstrip()
                if not rest.startswith(','):
                    continue
                second, _ = literal_run(s, end + s[end:].index(',') + 1)
                if second is None:
                    continue
                used.setdefault(second, set()).add(os.path.basename(path))
                text = text + '|' + second
                CONTEXT_KEYS.add(text)
            used.setdefault(text, set()).add(os.path.basename(path))
    return used


def catalog(path):
    s = open(path, encoding='utf-8').read()
    s = s[s.index('LangEntry'):]
    s = re.sub(r'//[^\n]*', '', s[s.index('{') + 1:])
    entries, i = [], 0
    while True:
        i = s.find('{', i)
        if i < 0:
            break
        key, j = literal_run(s, i + 1)
        j = s.index(',', j) + 1
        val, j = literal_run(s, j)
        entries.append((key, val))
        i = j
    return entries


def main():
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(encoding='utf-8')
    used = used_texts()
    if '--list' in sys.argv:
        json.dump({k: sorted(v) for k, v in used.items()}, sys.stdout, ensure_ascii=False, indent=1)
        return 0
    errors = 0
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', 'lang', '*.h'))):
        name = os.path.basename(path)
        entries = catalog(path)
        seen = set()
        for key, val in entries:
            if key in seen:
                print(f'{name}: duplicated key {key!r}')
                errors += 1
            seen.add(key)
            if key not in used:
                print(f'{name}: key not used by the code: {key!r}')
                errors += 1
            if [x for x in SPEC.findall(key)] != [x for x in SPEC.findall(val)]:
                print(f'{name}: placeholders differ: {key!r} -> {val!r}')
                errors += 1
        missing = [k for k in used if k not in seen and k not in CONTEXT_KEYS]
        print(f'{name}: {len(entries)} entries, {len(missing)} of {len(used) - len(CONTEXT_KEYS)} texts fall back')
        if '--missing' in sys.argv:
            for k in missing:
                print(f'    {k!r}')
    print('OK' if not errors else f'{errors} error(s)')
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
