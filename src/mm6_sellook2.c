/* [SL] MM2's page in MM2's own stage select (tools/crossover/select/SELECT_MM2.md). Not built yet: the page keeps
 * MM6's frame (build = 0). */
#include "mm6_sellook.h"
static int build(SelPic *p, const SelState *s) { (void)p; (void)s; return 0; }
const SelLook mm6_sellook2 = {build, 0, 0, 0, 0, 0};
