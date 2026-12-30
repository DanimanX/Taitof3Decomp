/* ROM 0x08BC3C: compute fixed-point reciprocal/scale step in D0 from D0>>2 and sign flag A5-0x0628. */
#include "pb_auto.h"

int Pb_08BC3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t u0 = r->d[0];
    int32_t d1 = (int32_t)u0;
    int32_t d0;

    push_long(m, r, r->d[1]);                      /* 0x08BC3C movem.l d1, -(a7) */

    d1 = (d1 < 0) ? (int32_t)(~((~(uint32_t)d1) >> 2)) : (int32_t)((uint32_t)d1 >> 2); /* 0x08BC40..0x08BC42 move.l d0, d1 ; asr.l #$2, d1 */
    if (d1 != 0) {                                 /* 0x08BC44 beq.b $8bc5a */
        d0 = (int32_t)0x40000000 / d1;             /* 0x08BC46..0x08BC4C move.l #$40000000, d0 ; divs.l d1, d0 */
        d0 = -d0;                                  /* 0x08BC50 neg.l d0 */
        d0 = (int32_t)((uint32_t)d0 + 0x00010000u); /* 0x08BC52 addi.l #$10000, d0 */
    } else {
        d0 = 0;                                    /* 0x08BC5A moveq #$0, d0 */
    }

    if (rd16(m, a5 - 0x0628u) != 0u) {             /* 0x08BC5C..0x08BC60 tst.w -$628(a5) ; beq.b $8bc64 */
        d0 = -d0;                                  /* 0x08BC62 neg.l d0 */
    }

    r->d[0] = (uint32_t)d0;
    r->d[1] = rd32(m, r->a[7]);                    /* 0x08BC64 movem.l (a7)+, d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x08BC68 rts */
    return 0;
}
