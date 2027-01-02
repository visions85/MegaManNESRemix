# [STYLE] OPTIONS, PRESENTATION: whose screens (user, 2027-01-02)

User: an option for the intro, the title, the weapon-get, save and game over screens (random, one game, and for the last three the stage's own game), and one
above them, "presentation style": REMIX (the presentation as it was), one game, or CUSTOM, which opens the five.

`src/mm6_style.c` holds the style and CUSTOM's five values and says what each part shows now (`mm6_style_shows`, `mm6_style_game`). Everything else asks it.

| Part | Choices besides RANDOM | Asked by |
|---|---|---|
| INTRO | REMIX, MM2, 4, 5, 6, 7, 9, 10 | `style_intro` in `mm6_title.c` |
| TITLE | MM1-7, 9, 10 | `style_title` |
| WEAPON GET | MATCH STAGE, MM2-7, 9, 10 | `pick` in `mm6_wget.c` |
| SAVE SCREEN | MATCH STAGE, MM1-6, 9 | `mm6_post_pick` in `mm6_post.c` |
| GAME OVER | MATCH STAGE, MM1-6, 9 | the same with `$F0` = 3; `over_pick` for SAVE AND QUIT |

- A game without such a screen has another's (`stand_in`): weapon get MM1 -> MM2; save and game over MM7 -> MM6, MM10 -> MM9. MM1 and MM3 have no intro: the page says NONE.
  A game whose files are missing falls back on random.
- REMIX (MM1's title has its ending theme since the same day, `TITLE_MM1.md`): every part random, the intro is the title's own, and the first launch has the remix's. The pictures are the same as before, frame by frame.
- CUSTOM with INTRO and TITLE at RANDOM keeps them a pair; with one of them named the other is picked by itself.
- STYLE MEGA MAN 6 has MM6's own tournament story before the title, not the remix's.
- Online everything is random (`mm6_net_begun`): each computer has its own settings.
- Settings file: `presentation` (1 + the style), `intro-screen`, `title-screen`, `weapon-get`, `save-screen`, `game-over-screen`; what is 0 is not written. A file with `weapon-get` and no
  `presentation` is from before: it becomes CUSTOM with that weapon-get screen.

## One game's intro before another's title

`P` in `mm6_title.c`: the intro, the title and which part `T.game` plays now (`mm6_title_part.h`). The games' modules ask `mm6_title_part()` at their start, at the intro's end and when the title has waited long
enough, and call `mm6_title_over()` there; `next_part` ends one game and begins the other in the same frame.

- MM6's own title, and the remix's intro (it shows MM6's moon), need MM6's picture: `jump` sends MM6's thread from its title loop through its fade-out to 3E:CCEB (the title) or 3E:CCE7 (its intro).
- MM6's own intro is MM6's, not ours. The hook `mm6.title.load` (3E:D0A6, called from CCF0: MM6 begins to load its title) puts the other title after it.
- MM1's, MM3's and MM6's titles wait for ever, or for MM6's own intro: `idle_over` counts 1800 frames without a button.
- MM7's title is painted over MM6's, which was seen for one frame when it ended: MM6's colours are black while it runs (`black`).
- A new STYLE, INTRO or TITLE shows when the options close: `restart` goes to the named title at once, the intro comes after a while or at the next start.
- The yields of `mm6_title2.c` are line numbers, and save states hold them: its changes are on lines that were there.

## QA

`MM6_STYLE=style[,intro,title,weapon get,save,game over]`: style 0 REMIX, 20 CUSTOM, else the game; values 0 random, 11 the remix's intro, 13 MATCH STAGE, else the game. `MM6_TITLE_GAME`, `MM6_WGET_GAME`,
`MM6_POST_GAME` and `MM6_OVER_GAME` go before it. `MM6_TITLE_DEBUG=1` says which part begins.

Checked on Linux, headless (2027-01-02): every intro before another game's title, to its end or with START, and every title after another's intro; the intro again after the wait; each title's song;
the page in English, Japanese and Spanish, and over the pause menu; weapon get, save and game over with one game's style and with MATCH STAGE; MM6's game over after MM3's save screen and from the SELECT window; an old settings file; save
states during an intro, a title and that game over, and one from 0.99.21; REMIX beside 0.99.21 (eight titles, a boss, the first launch): no picture differs.

Not tried: a real window, Windows, Mac, Android, online, two players; a change made over the pause menu; all 90 pairs of intro and title.
