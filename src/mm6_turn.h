#pragma once
/* [TURN] Tornado Man's rope platforms take whoever stands on them round the rope (mm6_gimmicks9x.h: ai_turner). MM9's five pictures of it
 * are Mega Man's with his helmet; mm6_turn.c has them for everybody else, drawn in their place by mm6_view.c. */
#include "mm6_proto.h"
#define MM6_BODY_TURN 7                        /* Mm6ProtoBody.who: pose is a picture below, form the slot of the object it is drawn for (0: two players) */
enum { MM6_TURN_PICTURES = 10 * 5 };
void mm6_turn_body(Mm6ProtoBody *b);           /* b is how he is drawn standing: now as he turns, if he does */
const uint8_t *mm6_turn_picture(int pose);     /* laid out as mm6_bass_picture; NULL: not there */
int mm6_turn_colors(int pose, int *index);     /* whose colour it is (Mm6ProtoBody.who), and which */
int mm6_en9x_turning(int *slot, int *y);       /* mm6_gimmicks9x.h: the picture 0-4, -1 none */
