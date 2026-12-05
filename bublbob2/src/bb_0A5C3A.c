/* ROM 0x0A5C3A: (task body, prefix) clear the tile-slot maps (0x09B918) and
 * place the tile list 0x0A6180 in palette group 3, then copy palette-map
 * bytes into A5+0x6990/+0x6993/+0x6998, re-place the same list in group 1 and
 * copy five more map bytes into A5+0x6991../+0x6996 before its own one-frame
 * yield at 0x0A5C86.
 *
 * PREFIX ONLY: the 0x09B942 call at 0x0A5C4C ends at the Line-A 0xA010 yield
 * inside 0x09B97E (ROM 0x09B9F0), which is where the capture's post state is
 * taken; 0x0A5C52 adda.w #$a,a7 .. 0x0A5C8C (no capture reaches it yet, not
 * counted). */
#include "bb_auto.h"

int Bb_0A5C3A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A5C40u);              /* 0x0A5C3A jsr 0x09B918 */
    if (Bb_09B918(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A6180u);              /* 0x0A5C40 pea.l $a6180(pc) */
    push_long(m, r, 0u);                       /* 0x0A5C44 pea.l $0 */
    push_word(m, r, 3u);                       /* 0x0A5C48 move.w #$3,-(a7) */
    push_long(m, r, 0x000A5C52u);              /* 0x0A5C4C jsr 0x09B942 */
    if (Bb_09B942(m, r) < 0)
        return -1;
    /* 0x0A5C52 adda.w #$a,a7: on the captured path 0x09B942 is suspended at
     * its 0xA010 yield (0x09B9F0), where the post state is taken. */
    return 0;
}
