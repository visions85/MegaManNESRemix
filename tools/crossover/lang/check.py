#!/usr/bin/env python3
"""check.py: the Japanese texts (src/mm6_lang_ja.inc) against the font and the sources.
  letters Mega Man 9's font does not have; an English text twice; %d and the like that differ; lines wider than 30 cells;
  -m FILE ...: the texts in these sources without a Japanese line. Exit 1 for all but the last."""
import re, sys, os
top = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'src')
inc = open(os.path.join(top, 'mm6_lang_ja.inc'), encoding='utf-8').read()
lang = open(os.path.join(top, 'mm6_lang.c'), encoding='utf-8').read()
pairs = re.findall(r'\{"((?:[^"\\]|\\.)*)", "((?:[^"\\]|\\.)*)"\}', inc)
part = lang[lang.index('k_hiragana[]'):lang.index('static const uint8_t *font(void)\n{')]
have = set(''.join(re.findall(r'"([^"]*)"', part))) | {chr(int(x, 16)) for x in re.findall(r'\{0x([0-9A-F]{4}), 0x', part)}
have |= {chr(int(x, 16)) for x in re.findall(r'\{0x([0-9A-F]{4}), \{0', lang)}
VOICED = dict(zip('がぎぐげござじずぜぞだぢづでどばびぶべぼ', 'かきくけこさしすせそたちつてとはひふへほ'))
VOICED.update(dict(zip('ぱぴぷぺぽ', 'はひふへほ')))
VOICED.update({chr(ord(a) + 0x60): chr(ord(b) + 0x60) for a, b in list(VOICED.items())}); VOICED['ヴ'] = 'ウ'
bad = 0
def say(*a):
    global bad
    bad = 1
    print(*a)
seen = {}
for en, ja in pairs:
    if en in seen: say('twice:', en)
    seen[en] = ja
    for c in ja.replace('\\n', ''):
        if ord(c) >= 0x80 and VOICED.get(c, c) not in have: say(f'not in the font: {c} in "{ja}" ({en})')
        elif ord(c) < 0x80 and c.islower() and not re.search('%' + c, ja): say(f'small letter {c} in "{ja}"')
    if re.findall(r'%\w', en) != re.findall(r'%\w', ja): say('its numbers differ:', en, '|', ja)
    if any(len(l) > 30 for l in ja.split('\\n')): say('too wide:', ja)
print(len(pairs), 'texts')
if '-m' in sys.argv:
    for f in sys.argv[sys.argv.index('-m') + 1:]:
        s = re.sub(r'/\*.*?\*/', '', open(f, encoding='utf-8').read(), flags=re.S)
        for t in dict.fromkeys(re.findall(r'"((?:[^"\\]|\\.)*)"', s)):
            if re.search('[A-Z]{2}', t) and not re.search('[a-z_]', re.sub(r'%\d*[a-z]', '', t)) and t not in seen: print(f'{os.path.basename(f)}: no Japanese: {t}')
sys.exit(bad)
