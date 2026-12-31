#!/usr/bin/env python3
"""List the remix's own texts that have no Japanese yet: upper-case strings in src/ which mm6_lang_ja.inc does not have, by file.
    python3 tools/crossover/lang/untold.py [-c]     -c: only the count for each file
Not every one is shown to a player (names of files, tables for the tests), so it is a list to go through, no test."""
import collections
import os
import re
import sys

src = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'src')
have = {m[1] for m in re.finditer(r'\{"((?:[^"\\]|\\.)*)", *"', open(os.path.join(src, 'mm6_lang_ja.inc'), encoding='utf-8').read())}
out = collections.OrderedDict()
for f in sorted(os.listdir(src)):
    if not re.search(r'\.(c|h|inc)$', f) or f.startswith('mm6_lang'):
        continue
    s = re.sub(r'/\*.*?\*/', lambda m: '\n' * m[0].count('\n'), open(os.path.join(src, f), encoding='utf-8').read(), flags=re.S)
    for n, line in enumerate(s.split('\n'), 1):
        if re.search(r'getenv|fprintf|#include|nes_mod_|snd_|LOG', line) and 'snprintf' not in line:
            continue
        for m in re.finditer(r'"((?:[^"\\]|\\.)*)"', line):
            t = m[1]
            if len(re.findall('[A-Z]', t)) < 2 or re.search('[a-z_/]', re.sub(r'%[-0-9.*]*[a-zA-Z]|\\n', '', t)) or t in have or t.strip() in have or t.startswith('MM6'):
                continue
            out.setdefault(f, []).append((n, t))
total = 0
for f, q in out.items():
    total += len(q)
    print(f'{f}: {len(q)}' if '-c' in sys.argv else f'== {f} ({len(q)})\n' + '\n'.join(f'{n}: {t}' for n, t in q))
print(total, 'texts')
