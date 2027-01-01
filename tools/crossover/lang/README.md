# The Spanish and Japanese texts

The Spanish and the Japanese in this game are **machine translations**. No native speaker has checked them yet. Corrections are very welcome,
and so is a full translation by hand. You don't need to build the game or know how to program.

**The easiest way:** open an [issue](https://github.com/visions85/MegaManNESRemix/issues), say where you saw the line, and write how it should
read. A picture helps. For Spanish, say which one you play in: ESPAÑOL LAT or ESPAÑOL ESP.

**Or edit the list yourself.** Each language has one, the English first and the translation beside it:

| Language | List |
| --- | --- |
| Spanish (Latin America, and all that both share) | [src/mm6_lang_es.inc](../../../src/mm6_lang_es.inc) |
| Spanish (only what Spain says in another way) | [src/mm6_lang_es_es.inc](../../../src/mm6_lang_es_es.inc) |
| Japanese | [src/mm6_lang_ja.inc](../../../src/mm6_lang_ja.inc) |

```
{"STAGES CLEARED", "NIVELES COMPLETADOS"},
```

Change only the second text, and send it as a pull request or paste it into an issue.

## What to know

- **Length.** A line has room for about as many letters as its place on the screen: 30 at most, often fewer. Where a line is strangely short,
  there was no more room.
- **Line breaks.** `\n` starts a new line. Story pages have several. Some English sentences are split over two or three entries, one for each
  line on the screen. Their translation only has to read well from top to bottom.
- **Keys with a place in them.** `{"EXIT BOX: STAGE", "NIVEL"}` is the word STAGE in the exit box only. What stands before the colon isn't shown.
- **`%d` and `%s`** stand for numbers and names. Keep them in the same order.
- **What isn't in the lists.** The staff rolls stay in English, and so does the launcher.

### Spanish

- **Letters.** Capitals only, with all accents, Ñ, Ü, ¡ and ¿. They come from Mega Man 9's own font.
- **Names.** Robots, people and weapons keep their English names. What the shop sells is translated.
- **Two kinds.** The first list avoids words that only one country uses, and speaks to several people as *ustedes*. Spain's list has *vosotros*,
  *habéis vencido* in place of *vencieron*, and the like. A line that isn't in Spain's list is the same in both.
- **Mega Man 9's story and ending** are Capcom's own Spanish, read from the player's files. It is Spain's, so the first list has other words
  for a few of its lines (`MM9 SAY`, `MM9 PAGE`). **Mega Man 10 has no Spanish at all:** its whole story is in the list (`MM10 PAGE`, `MM10 SAY`).

### Japanese

- **Letters.** The game has all hiragana and katakana, but only the kanji of Mega Man 9's Japanese font. Without one of them, write the word in
  kana, with spaces between words as the NES games do. か and が both take one place.
- **Names.** Write Rockman's, as [issue 76](https://github.com/visions85/MegaManNESRemix/issues/76) lists them: ロックマン, ブルース, フォルテ. When the player
  picks MEGAMAN, the game changes them to メガマン, プロトマン and ベース itself. Dr. Light is ライトはかせ, as in Mega Man 9: its font has no 博士.
- **The stories and endings of Mega Man 9 and 10** are Capcom's own Japanese texts, read from the player's files.

`python3 tools/crossover/lang/check.py` names every letter that is missing and every line that is too wide, in all three lists.

## For programmers

- The two settings are kept in the settings file beside the save (`language`, `localization`). OPTIONS and the launcher (`choice_get` in
  `src/mm6_files.c`; recomp-ui draws them) both write there.
- `src/mm6_lang.c`: the setting, `mm6_tr()` (a text in the language in use), `mm6_told()` (is there one?) and `mm6_names()` (Rockman's names in
  English texts).
- `src/mm6_words.c`: letters that the console's own screens don't have, painted over blank tiles.
- `src/mm6_scene9.c`: Mega Man 9's and 10's stories: Capcom's texts from the player's files, or our own.
- `check.py`: missing letters, doubled entries, lines that are too wide; `-n` lists what has no Spanish. `untold.py`: texts without Japanese.
- `MM6_LANG=1` starts the game as Rockman in English, `2` as Rockman in Japanese, `3` as Mega Man in Japanese, `4` in Latin American Spanish,
  `5` in Spain's, `6` as Rockman in Latin American Spanish, for tests.
