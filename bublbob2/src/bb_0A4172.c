/* ROM 0x0A4172: (task body, prefix) clear the tile-slot maps (0x09B918) and
 * place the tile list 0x0A4748 in palette group 3, then copy palette-map
 * entries into two sprite records (A5-0x66F8+0xE/+0x2E from +0 and
 * A5-0x6BB8+0x80+0xE/+0x2E from +0x11) around the text-list draw 0x0A4482.
 *
 * PREFIX ONLY: the 0x09B942 call at 0x0A4184 ends at the Line-A 0xA010 yield
 * inside 0x09B97E (ROM 0x09B9F0), which is where the capture's post state is
 * taken; 0x0A418A adda.w #$a,a7 .. 0x0A41DE rts (no capture reaches it yet,
 * not counted). */
#include "bb_auto.h"

int Bb_0A4172(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A4178u);              /* 0x0A4172 jsr 0x09B918 */
    if (Bb_09B918(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A4748u);              /* 0x0A4178 pea.l $a4748(pc) */
    push_long(m, r, 0u);                       /* 0x0A417C pea.l $0 */
    push_word(m, r, 3u);                       /* 0x0A4180 move.w #$3,-(a7) */
    push_long(m, r, 0x000A418Au);              /* 0x0A4184 jsr 0x09B942 */
    if (Bb_09B942(m, r) < 0)
        return -1;
    /* 0x0A418A adda.w #$a,a7: on the captured path 0x09B942 is suspended at
     * its 0xA010 yield (0x09B9F0), where the post state is taken. */
    return 0;
}
