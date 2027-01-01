# The Japanese text

The Japanese in this game is a **machine translation**. No native speaker has checked it yet. Corrections are very welcome, and so is a full
translation by hand. You don't need to build the game or know how to program.

**The easiest way:** open an [issue](https://github.com/visions85/MegaManNESRemix/issues), say where you saw the line, and write how it should
read. A picture helps.

**Or edit the list yourself:** every text is in [src/mm6_lang_ja.inc](../../../src/mm6_lang_ja.inc), the English first and the Japanese beside it:

```
{"CUT MAN", "カットマン"},
```

Change only the second text, and send it as a pull request or paste it into an issue.

## What to know

- **Letters.** The game has all hiragana and katakana, but only the kanji of Mega Man 9's Japanese font. Without one of them, write the word in
  kana, with spaces between words as the NES games do. `python3 tools/crossover/lang/check.py` names every letter that is missing.
- **Length.** A line has room for about as many letters as its place on the screen: 30 at most, often fewer. か and が both take one.
- **Line breaks.** `\n` starts a new line. Story pages have several. Some English sentences are split over two or three entries, one for each
  line on the screen. Their Japanese only has to read well from top to bottom.
- **Names.** Write Rockman's, as [issue 76](https://github.com/visions85/MegaManNESRemix/issues/76) lists them: ロックマン, ブルース, フォルテ. When the player
  picks MEGAMAN, the game changes them to メガマン, プロトマン and ベース itself. Dr. Light is ライトはかせ, as in Mega Man 9: its font has no 博士.
- **`%d` and `%s`** stand for numbers and names. Keep them in the same order.
- **What isn't in the list.** The stories and endings of Mega Man 9 and 10 are Capcom's own Japanese texts, read from the player's files. The staff
  rolls stay in Latin letters, as in the Japanese games. The launcher is in English.

## For programmers

- The two settings are kept in the settings file beside the save (`language`, `localization`). OPTIONS and the launcher (`choice_get` in
  `src/mm6_files.c`; recomp-ui draws them) both write there.
- `src/mm6_lang.c`: the setting, `mm6_tr()` (a text in the language in use) and `mm6_names()` (Rockman's names in English texts).
- `src/mm6_words.c`: Japanese letters on the console's own screens, painted over blank tiles.
- `check.py`: missing letters, doubled entries, lines that are too wide. `untold.py`: texts without Japanese.
- `MM6_LANG=1` starts the game as Rockman in English, `2` as Rockman in Japanese, `3` as Mega Man in Japanese, for tests.
