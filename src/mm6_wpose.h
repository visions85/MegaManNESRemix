#pragma once
/* [WPOSE] The pictures of a weapon's own pose (mm6_wpose.c; issues 87, 89 and 95): the open hand of a throw, Hard Knuckle's punch,
 * Top Spin's spin. MM6 has only its shooting pose for a weapon. */
#include "mm6_proto.h"
#define MM6_BODY_POSE 6                        /* Mm6ProtoBody.who: Mega Man with his helmet, drawn over MM6's sprite; pose is one of these: */
enum { MM6_WPOSE_FRAMES = 29,                  /* 0-28: a frame of MM9's set $140 */
       MM6_WPOSE_PUNCH = 29, MM6_WPOSE_SPIN = 32, MM6_WPOSE_SWIRL = 36,   /* MM3's: ground, air, ladder; four; the spin's lines alone */
       MM6_WPOSE_SIT = 37,                     /* MM1's, on his behind: Guts Man's landing (issue 112) */
       MM6_WPOSE_CARRY = 38,                   /* MM1's, a hand up at the Super Arm's block: stand, step, run (3), air (issue 129) */
       MM6_WPOSE_WIRE = 44,                    /* MM4's Wire: he looks up, throws it, hangs on it, shoots as he hangs */
       MM6_WPOSE_COUNT = 48 };
#define MM6_BODY_SWIRL 2                       /* a bit of Mm6ProtoBody.native_palette: the lines are drawn around him (whoever he is) */
enum { MM6_WPOSE_NONE, MM6_WPOSE_THROW, MM6_WPOSE_FIST, MM6_WPOSE_CLAW, MM6_WPOSE_ARMS, MM6_WPOSE_COIL };   /* (the last three: MM7's, mm6_wpose7.c; the coil's: the arms, faster) */
void mm6_wpose_fired(int k);                   /* the player in RAM fired crossover weapon k, with a pose (mm6_weapons.c) */
int mm6_wpose_now(void);                       /* what his shooting pose ($98) is of */
int mm6_wpose_stops(void);                     /* he stands still in it on the ground: 1 MM2's throws (issue 99), 2 MM7's, and he does not turn either */
int mm6_wpose_frames(void);                    /* how long the pose of the weapon fired last is: $97 */
/* Mega Man in wet concrete (MM9's Concrete Man; issue 96): his row of colours is MM9's set 15, outline light grey, all else dark */
enum { MM6_STONE_LINE = 0x10, MM6_STONE = 0x00, MM6_SEIZED = 0x40 };
int mm6_wpose_stone(void);                     /* he is in it now */
int mm6_wpose_body(Mm6ProtoBody *b);           /* Mega Man with his helmet: 1, he is drawn so now */
void mm6_wpose_swirl(Mm6ProtoBody *b);         /* the others in Top Spin: the lines, every other picture */
const uint8_t *mm6_wpose_picture(int pose);    /* laid out as mm6_bass_picture; colours as mm6_hair_picture */
int mm6_wpn3_top_phase(void);                  /* mm6_wpn3_top.c: which of the spin's four pictures it is at; -1: no spin */
int mm6_wpn3_top_right(void);                  /* ...and which way he really faces */
int mm6_wpn1_arm_holds(void);                  /* mm6_wpn1_arm.c: he has a block in his hands */
int mm6_wpn4_wire_out(void);                   /* mm6_wpn4_wire.c: his Wire is out */
int mm6_wpn4_wire_holds(void);                 /* ...asked once as his turn begins: it holds him, no step and no turn (A and Down let go) */
enum { MM6_WIRE_NONE, MM6_WIRE_LOOK, MM6_WIRE_THROW, MM6_WIRE_HANG, MM6_WIRE_SHOOT };
int mm6_wpn4_wire_pose(void);                  /* ...and what he does with it: the order of MM6_WPOSE_WIRE's pictures */
int mm6_boss1_guts_stunned(void);              /* mm6_boss1_guts.c: the player in RAM sits stunned by Guts Man's landing */
