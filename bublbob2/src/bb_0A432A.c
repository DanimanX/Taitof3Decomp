/* ROM 0x0A432A: (task body, prefix) clear the tile-slot maps (0x09B918), place
 * the tile list 0x0A4754 in palette group 1, then build the 38-entry effect
 * record list at A5-0x6BB8 from the ROM tables 0x0A4618 (words at +4/+6/+0xA
 * and two bytes per record), 0x0A4752 (word index into the palette map) and
 * 0x0A4778 (longs at +0x14); the sprite code at +0xE comes from A5+0x23BC.
 *
 * PREFIX ONLY: the 0x09B942 call at 0x0A433C ends at the Line-A 0xA010 yield
 * inside 0x09B97E (ROM 0x09B9F0), which is where the capture's post state is
 * taken; 0x0A4342 adda.w #$a,a7 and the 0x0A4346..0x0A43A4 record loop (no
 * capture reaches it yet, not counted). */
#include "bb_auto.h"

int Bb_0A432A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A4330u);              /* 0x0A432A jsr 0x09B918 */
    if (Bb_09B918(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A4754u);              /* 0x0A4330 pea.l $a4754(pc) */
    push_long(m, r, 0u);                       /* 0x0A4334 pea.l $0 */
    push_word(m, r, 1u);                       /* 0x0A4338 move.w #$1,-(a7) */
    push_long(m, r, 0x000A4342u);              /* 0x0A433C jsr 0x09B942 */
    if (Bb_09B942(m, r) < 0)
        return -1;
    /* 0x0A4342 adda.w #$a,a7: on the captured path 0x09B942 is suspended at
     * its 0xA010 yield (0x09B9F0), where the post state is taken. */
    return 0;
}
