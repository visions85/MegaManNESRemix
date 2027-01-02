#!/usr/bin/env python3
"""check.py: the texts in other languages (src/mm6_lang_ja.inc, mm6_lang_es.inc and Spain's own mm6_lang_es_es.inc) against the fonts and the sources.
  letters Mega Man 9's fonts do not have; an English text twice; %d and the like that differ; lines wider than 30 cells (PLAYER SELECT's help: 46);
  Spanish: a Japanese line's English text without a Spanish one, a text of Spain's the other list does not have or says the same way, and a text that
  is an English one with another translation (mm6_tr is used twice here and there);
  -m FILE ...: the texts in these sources without a line. Exit 1 for all but the last."""
import re, sys, os
top = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'src')
def read(n): return open(os.path.join(top, n), encoding='utf-8').read()
def pairs(n): return re.findall(r'\{"((?:[^"\\]|\\.)*)", "((?:[^"\\]|\\.)*)"\}', read(n))
lang = read('mm6_lang.c')
part = lang[lang.index('k_hiragana[]'):lang.index('static const uint8_t *font(void)\n{')]
have = set(''.join(re.findall(r'"([^"]*)"', part))) | {chr(int(x, 16)) for x in re.findall(r'\{0x([0-9A-F]{4}), 0x', part)}
have |= {chr(int(x, 16)) for x in re.findall(r'\{0x([0-9A-F]{4}), \{0', lang)}
VOICED = dict(zip('がぎぐげござじずぜぞだぢづでどばびぶべぼ', 'かきくけこさしすせそたちつてとはひふへほ'))
VOICED.update(dict(zip('ぱぴぷぺぽ', 'はひふへほ')))
VOICED.update({chr(ord(a) + 0x60): chr(ord(b) + 0x60) for a, b in list(VOICED.items())}); VOICED['ヴ'] = 'ウ'
LATIN = {chr(c) for c in range(0xC0, 0xE0) if c != 0xD7} | set('¡¿')
bad = 0
def say(*a):
    global bad
    bad = 1
    print(*a)
def check(name, letters):
    seen = {}
    for en, to in pairs(name):
        if en in seen: say(f'{name}: twice:', en)
        seen[en] = to
        for c in to.replace('\\n', ''):
            if ord(c) >= 0x80 and VOICED.get(c, c) not in letters and not (letters is LATIN and 0xFF00 < ord(c) < 0xFF5F):   # (the wide ones: signs a screen's own letters lack)
                say(f'{name}: not in the font: {c} in "{to}" ({en})')
            elif ord(c) < 0x80 and c.islower() and not re.search('%' + c, to): say(f'{name}: small letter {c} in "{to}"')
        if re.findall(r'%\w', en) != re.findall(r'%\w', to): say(f'{name}: its numbers differ:', en, '|', to)
        if any(len(l) > (46 if en.startswith('PLAYER SELECT: ') else 30) for l in to.split(' ' if len(en) > 30 and '\\n' not in to else '\\n')): say(f'{name}: too wide:', to)   # (longer than a line in English too: put in lines word by word, mm6_upscreen.c)
    print(name, len(seen), 'texts')
    return seen
ja, es, spain = check('mm6_lang_ja.inc', have), check('mm6_lang_es.inc', LATIN), check('mm6_lang_es_es.inc', LATIN)
if '-n' in sys.argv: print('no Spanish (names stay):', ', '.join(k for k in ja if k not in es and ja[k] != k))
for en, to in spain.items():
    if en not in es: say('mm6_lang_es_es.inc: not in the other list:', en)
    elif es[en] == to: say('mm6_lang_es_es.inc: the same in both:', en)
for who, l in (('mm6_lang_es.inc', es), ('mm6_lang_es_es.inc', {**es, **spain})):
    for en, to in l.items():
        if to != en and l.get(to, to) != to: say(f'{who}: {en} -> {to} -> {l[to]}')
if '-m' in sys.argv:
    for f in sys.argv[sys.argv.index('-m') + 1:]:
        s = re.sub(r'/\*.*?\*/', '', open(f, encoding='utf-8').read(), flags=re.S)
        for t in dict.fromkeys(re.findall(r'"((?:[^"\\]|\\.)*)"', s)):
            if re.search('[A-Z]{2}', t) and not re.search('[a-z_]', re.sub(r'%\d*[a-z]', '', t)):
                no = [n for n, l in (('Japanese', ja), ('Spanish', es)) if t not in l]
                if no: print(f'{os.path.basename(f)}: no {" or ".join(no)}: {t}')
sys.exit(bad)
