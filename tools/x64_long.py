#!/usr/bin/env python3
"""Rewrites the game source's `long` types to the patch layer's macros, for the Linux build (docs/LINUX.md).

    python3 tools/x64_long.py [DIR]          (default x64/tree/Source; rewrites in place, prints a count per file)

Windows keeps `long` at 32 bits on x64 (LLP64); Linux makes it 64 (LP64), which would move every structure,
packet and save field the game declares as `long` or `unsigned long` (its DWORDs, FILETIMEs, sockaddrs ...).
Every such type becomes a macro:

    long, signed long, long int        -> D2_LONG     (`long` unless defined; Linux defines `int`)
    unsigned long, unsigned long int   -> D2_ULONG    (`unsigned long` unless defined; Linux `unsigned int`)

`long long`, `unsigned long long` and `long double` are left as they are. Comments, strings, character literals
and #pragma lines are left untouched. The macros' defaults are the tokens they replace, so the Windows builds
compile the same code.
Run after tools/x64_apply.py has applied the patches before this one, then `x64_apply.py --refresh 0060-long-widths`.
"""
import os, re, sys

TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_][A-Za-z_0-9]*|\s+|.', re.S)


def rewrite(text):
    toks = TOKEN.findall(text)
    out, i, n = [], 0, 0

    def next_word(j):
        """Index of the next identifier/punctuation token after j that isn't whitespace or a comment."""
        j += 1
        while j < len(toks) and (toks[j].isspace() or toks[j].startswith('//') or toks[j].startswith('/*')):
            j += 1
        return j

    while i < len(toks):
        t = toks[i]
        if t in ('unsigned', 'signed', 'long'):
            words, idx = [t], [i]
            j = next_word(i)
            while j < len(toks) and toks[j] in ('long', 'int') and len(words) < 4:
                words.append(toks[j]); idx.append(j)
                j = next_word(j)
            nlong = words.count('long')
            if nlong == 1 and 'double' != (toks[j] if j < len(toks) else ''):
                macro = 'D2_ULONG' if words[0] == 'unsigned' else 'D2_LONG'
                # keep whatever lay between the words only if it was whitespace (comments inside a type are rare)
                out.append(macro)
                n += 1
                i = idx[-1] + 1
                continue
            if words[0] in ('unsigned', 'signed') and nlong == 0:
                out.append(t); i += 1
                continue
            # long long / long double / unsigned long long: copy unchanged
            out.extend(toks[i:idx[-1] + 1]); i = idx[-1] + 1
            continue
        out.append(t)
        i += 1
    return ''.join(out), n


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), '..', 'x64', 'tree', 'Source')
    total = files = 0
    for d, _, names in os.walk(root):
        for name in sorted(names):
            if not name.lower().endswith(('.c', '.cpp', '.h', '.hpp', '.inl')):
                continue
            path = os.path.join(d, name)
            with open(path, 'rb') as f:
                raw = f.read()
            text = raw.decode('latin-1')
            new, n = rewrite(text)
            # A #pragma's words are the pragma's own (`#pragma section(".CRT$XIU", long, read)`): kept as they were.
            old_lines, new_lines = text.split('\n'), new.split('\n')
            for k, line in enumerate(old_lines):
                if re.match(r'\s*#\s*pragma\b', line) and new_lines[k] != line:
                    new_lines[k] = line
                    n -= 1
            new = '\n'.join(new_lines)
            if n:
                with open(path, 'wb') as f:
                    f.write(new.encode('latin-1'))
                total += n; files += 1
    print('%d types in %d files' % (total, files))


if __name__ == '__main__':
    main()
