/* ROM 0x054220: set skip/confirm word A5-0x1E96 to 0x0101 if any active-low button in A1+1[2:0] or A0+1[7:4] is pressed. */
#include "kk_auto.h"

int Kk_054220(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x054220 movem.l d0,-(a7) */

    if (((~rd8(m, r->a[1] + 1u)) & 0x07u) != 0u ||                 /* 0x054224..0x05422E */
        ((~rd8(m, r->a[0] + 1u)) & 0xF0u) != 0u) {                 /* 0x054230..0x05423A */
        wr16(m, r->a[5] - 0x1E96u, 0x0101u);                       /* 0x05423C move.w #$101,-$1e96(a5) */
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x054242 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x054246 rts */
    return 0;
}
