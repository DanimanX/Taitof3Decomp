/* ROM 0x0A543C: draw text row group 3: drop the 10 bytes of stacked arguments
 * the caller pushed, copy four bytes of the slot map template A5+0x23BC into
 * A5+0x6978..0x697B (byte 0x11 -> 0x6978, 0x15 -> 0x6979, 0 -> 0x697A,
 * 0x16 -> 0x697B), reset the palette slot maps (0x09B918), then hand the tile
 * list at 0x0A5912 (ROM), a null source block and group word 3 to 0x09B942.
 * 0x09B942/0x09B97E end at the Line-A 0xA010 frame yield (0x09B9F0), which is
 * the captured exit; 0x0A5474 (a separate function) resumes there later and
 * drops the three arguments. PREFIX ONLY. */
#include "bb_auto.h"

int Bb_0A543C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4;

    r->a[7] += 0x0Au;                                 /* 0x0A543C adda.w #$a,a7 */
    a4 = a5 + 0x23BCu;                                /* 0x0A5440 lea.l $23bc(a5),a4 */
    r->a[4] = a4;
    wr8(m, a5 + 0x6978u, rd8(m, a4 + 0x11u));         /* 0x0A5444 move.b $11(a4),$6978(a5) */
    wr8(m, a5 + 0x6979u, rd8(m, a4 + 0x15u));         /* 0x0A544A move.b $15(a4),$6979(a5) */
    wr8(m, a5 + 0x697Au, rd8(m, a4 + 0x00u));         /* 0x0A5450 move.b $0(a4),$697a(a5) */
    wr8(m, a5 + 0x697Bu, rd8(m, a4 + 0x16u));         /* 0x0A5456 move.b $16(a4),$697b(a5) */
    push_long(m, r, 0x000A5462u);                     /* 0x0A545C jsr 0x09B918 */
    Bb_09B918(m, r);

    push_long(m, r, 0x000A5912u);                     /* 0x0A5462 pea.l $a5912(pc) */
    push_long(m, r, 0u);                              /* 0x0A5466 pea.l $0.w */
    push_word(m, r, 3u);                              /* 0x0A546A move.w #$3,-(a7) */
    push_long(m, r, 0x000A5474u);                     /* 0x0A546E jsr 0x09B942 */
    if (Bb_09B942(m, r) < 0)
        return -1;
    /* 0x09B942 stops at the $A010 yield (0x09B9F0): the captured post state. */
    return 0;
}
