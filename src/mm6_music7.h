/* [MM7] The Mega Man 7 stages' music and sound effects: Rockman 7 FC's own (its bgm and se), from the player's files
 * (mm6_music7.c). Same calls as mm6_music9.h, named mm6_music7_*. */
#ifndef MM6_MUSIC7_H
#define MM6_MUSIC7_H
#include <stddef.h>
#include <stdint.h>
/* its songs, by the names of their files; the second: it is played again and again (BGM.Play $45B948) */
#define M7_SONGS(X) X(burst, 1) X(spring, 1) X(freeze, 1) X(slash, 1) X(cloud, 1) X(junk, 1) X(turbo, 1) X(shade, 1) \
    X(boss1, 1) X(start, 0) X(victory, 0) X(weapon, 1) X(select, 1) X(shade_intro, 0) X(shade_a, 1) X(start_a, 0) \
    X(wily1, 1) X(wily2, 1) X(wily3, 1) X(wily4, 1) X(boss2, 1) X(boss3, 1) X(forte, 1) X(superforte, 1) X(victory2, 0) X(castle, 0) \
    X(op1, 0) X(op2, 0) X(title, 0) X(labo, 0) X(ending, 1)
/* its effects: name, file, the one of its eight channels it plays on (-1: the first free one of 2 to 7; none: not at all),
 * 1: it stops what is there (0: it is not played), and for the two that go on until they are stopped, the frames after
 * their last call (SE.Play $45BC90 and its callers) */
#define SE7_SOUNDS(X) X(athit, "athit", 0, 1, 0) X(atreflect, "atreflect", 0, 1, 0) X(block, "block", 7, 0, 0) X(boost, "boost", 7, 1, 0) \
    X(bubble, "bubble", -1, 1, 0) X(buster, "buster", 0, 1, 0) X(countdown, "countdown", -1, 1, 0) X(d6s2, "d6s2", -1, 1, 0) \
    X(blast, "d6s2", 0, 1, 0) X(damage, "damage", 7, 1, 0) X(dwrap, "dwrap", 0, 1, 0) X(eq, "eq", 7, 1, 0) X(etyakuti, "etyakuti", -1, 1, 0) \
    X(explosion, "explosion", -1, 1, 0) X(generalea, "generalea", -1, 1, 0) X(generalea7, "generalea", 7, 0, 0) X(hprecover, "hprecover", 1, 1, 10) \
    X(gage, "hprecover", 7, 0, 10) X(minishot, "minishot", -1, 1, 0) X(oneup, "oneup", -1, 1, 0) X(shatter, "shatter", -1, 1, 0) \
    X(teleportin, "teleportin", 1, 1, 0) X(teleportout, "teleportout", 1, 1, 0) X(thiun, "thiun", -1, 1, 0) X(tyakuti, "tyakuti", 1, 1, 0) \
    X(waterin, "waterin", -1, 1, 0) X(select, "select", 7, 1, 0) X(start, "start", 7, 1, 0) \
    X(alert, "alert", 7, 1, 10) X(armreturn, "armreturn", -1, 1, 0) X(blues, "blues", -1, 1, 0) X(boostmini, "boostmini", -1, 1, 0) \
    X(byon, "byon", -1, 1, 0) X(car, "car", -1, 1, 0) X(carloop, "car", 6, 1, 10) X(charge, "charge", 4, 1, 0) X(chargeloop, "charge_loop", 4, 1, 10) \
    X(chargeshot, "chargeshot", -1, 1, 0) X(claw, "claw", -1, 1, 0) X(cn1, "cn1", -1, 1, 0) X(cn2, "cn2", -1, 1, 0) X(coil1, "coil1", 4, 1, 0) \
    X(coil2, "coil2", 6, 1, 0) X(dcrasher, "dcrasher", 4, 1, 0) X(dcrasherloop, "dcrasher", -1, 1, 10) X(elevstart, "elevator_start", 4, 1, 0) \
    X(elevloop, "elevator_loop", 4, 1, 10) X(elevend, "elevator_end", 4, 1, 0) X(energy, "energy", -1, 1, 10) X(beam, "beam", 4, 1, 10) \
    X(explosion4, "explosion", 4, 1, 0) X(eq2, "eq", -1, 1, 0) X(fall, "fall", -1, 1, 0) X(fcracker, "fcracker", -1, 1, 0) X(fire, "fire", 4, 1, 0) \
    X(floorfreeze, "floor_freeze", -1, 1, 0) X(gokkiroti, "gokkiroti", 7, 0, 10) X(habataki, "habataki", -1, 1, 0) X(jet, "jet", 4, 1, 0) \
    X(junkhit, "junk_tyakuti", -1, 1, 0) X(lift, "lift", 4, 0, 0) X(mucus, "mucus", -1, 1, 0) X(pounce, "pounce", -1, 1, 0) \
    X(shadeeq, "shade_eq", -1, 1, 0) X(sirokuma, "sirokuma", -1, 1, 0) X(spin, "spin", 4, 1, 0) X(tec, "tec", -1, 1, 0) \
    X(thunder, "thunder", -1, 1, 0) X(tstrike, "tstrike", 4, 1, 0) X(icebreak, "turara_break", -1, 1, 0) X(icemake, "turara_make", -1, 1, 0) \
    X(turbocharge, "turbo_charge", 4, 1, 10) X(turborun, "turbo_run", 4, 1, 0) X(wind, "wind", 6, 0, 0) X(wildcoil, "wildcoil", 0, 1, 0) \
    X(wclaw, "claw", 0, 1, 0) X(wfcracker, "fcracker", 0, 1, 0) X(wicebreak, "turara_break", 0, 1, 0) X(wtstrike, "tstrike", 0, 1, 0) \
    X(wcn1, "cn1", 0, 1, 0) X(wcn2, "cn2", 0, 1, 0) X(bwheel, "bwheel", 0, 1, 0) X(wthunder, "thunder", 0, 1, 0) X(wabsorb, "absorb", 0, 1, 0) \
    X(wchargeloop, "charge_loop", 0, 1, 10) X(wcharge, "charge", 0, 1, 0) X(combine, "combine", -1, 1, 0) \
    X(wilyroot, "wily_root", 4, 1, 10)
#define M7_ID(name, loop) M7_##name,
#define SE7_ID(name, file, chan, force, hold) SE7_##name,
enum { M7_SONGS(M7_ID) M7_NSONGS };
enum { SE7_SOUNDS(SE7_ID) SE7_COUNT };
#undef M7_ID
#undef SE7_ID
int mm6_music7_ready(void);
int mm6_music7_sfx(int id);                             /* 0 = not there: the caller plays its MM6 one */
int mm6_music7_sfx_on(int id);
void mm6_music7_sfx_stop(int id);
/* effect SE7_name, or MM6's sound in its place */
#define SFX7(name, mm6) do { if (!mm6_music7_sfx(SE7_##name)) SOUND(mm6); } while (0)
/* mm6_music.c only */
void mm6_music7_start(int song);
void mm6_music7_stop(void);
void mm6_music7_pause(int on);
void mm6_music7_fade(void);
void mm6_music7_fade_frames(int frames);
int mm6_music7_song(void);                              /* the song on, -1 none */
void mm6_music7_frame(void);
void mm6_music7_mix(int16_t *samples, size_t count);
void mm6_music7_register(void);
void mm6_music7_hold(int on);                           /* [JB] as mm6_music9_hold */
int mm6_music7_scan(int song, unsigned *intro, unsigned *loop);   /* [JB] a song's length in 60 Hz frames up to its loop, and of the loop (0: it ends) */
int mm6_music7_wav(const char *spec);                   /* QA: MM6_MUSIC7_WAV=SONG:SECONDS:FILE writes the song and nothing else */
#endif
