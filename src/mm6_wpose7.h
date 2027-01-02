#pragma once
/* [WPOSE7] The pictures of a Mega Man 7 weapon's own pose, for each character (mm6_wpose7.c): the Slash Claw's stroke; both arms up and out. Which one it
 * is and how long: mm6_wpose.c. */
#include "mm6_proto.h"
#define MM6_BODY_POSE7 7                       /* Mm6ProtoBody.who: pose is who * MM6_WPOSE7_N + the picture */
enum { MM6_WPOSE7_ARMS = 12, MM6_WPOSE7_N = 19, MM6_WPOSE7_COUNT = 4 * MM6_WPOSE7_N };
int mm6_wpose7_body(Mm6ProtoBody *b);          /* 1: whoever plays is drawn so now */
const uint8_t *mm6_wpose7_picture(int pose);   /* laid out as mm6_bass_picture, in the colours of mm6_wpose7_who(pose) */
int mm6_wpose7_who(int pose);                  /* the Mm6ProtoBody.who whose colours it has */
