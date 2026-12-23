/* [MM10] The flow around Mega Man 10's special stages (DLC; crossover 144-146 = st0e Enker, st0f Punk, st10 Ballade), mm6_spec10.c.
 *
 * Each stands alone: picked on a page of their own ("MM10 SPECIAL", after MM10's), back to it when beaten or left. Punk's and Ballade's rooms have MM6's boss doors, so
 * they end as a Robot Master's stage does (mm6_bosses.c). Enker's is entered through the floor: no MM6 boss room, he calls mm6_spec10_boss_down.
 *
 * QA: MM6_SPEC10_CLEAR=N clears the stage N frames after it loads. */
#ifndef MM6_SPEC10_H
#define MM6_SPEC10_H
#define MM6_SPEC10_PAGE 11      /* their page of the stage select, after MM10's */
void mm6_spec10_boss_down(int k, int hold);    /* the stage's boss is beaten: clear `hold` frames later */
int mm6_spec10_result(void);                   /* from mm6_exit.c's hooks: 3E:CD84 the result (1 = RTS taken), 3E:CDC3 a load */
void mm6_spec10_stage_begin(void);
void mm6_spec10_leave(void);
void mm6_spec10_frame(void);
void mm6_spec10_enable(int on);
void mm6_spec10_register(void);
#endif
