/* ROM 0x0CE692: set bit 2 on every active enemy slot (A5-0x3EB8, 16 x 0x80,
 * bit 7 set) other than A6, and advance A6+0x6C. Saved d0-d2/a0-a3 are
 * restored.
 * Fixed: the movem.l d0-d2/a0-a3 frame at 0x0CE692 is now written.
 */
#include "bb_auto.h"

int Bb_0CE692(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = a5 - 0x3EB8u;                 /* 0x0CE696 lea -$3eb8(a5),a0 */
    int i;

    push_movem(m, r, 0x0F07u);                  /* 0x0CE692 movem.l d0-d2/a0-a3,-(a7) */

    for (i = 0x0F; i >= 0; i--) {               /* 0x0CE69A move.w #$f,d0 ... dbra */
        if ((rd8(m, a0) & 0x80u) != 0u && a0 != a6) { /* 0x0CE69E / 0x0CE6A4 */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0CE6A8 bset.b #$2,(a0) */
        }
        a0 += 0x80u;                            /* 0x0CE6AC adda.w #$80,a0 */
    }
    r->a[7] += 28u;                             /* 0x0CE6B4 movem.l (a7)+,d0-d2/a0-a3 */
    wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0CE6B8 addq.b #$1,$6c(a6) */
    r->a[7] += 4u;                              /* 0x0CE6BC rts */
    return 0;
}
