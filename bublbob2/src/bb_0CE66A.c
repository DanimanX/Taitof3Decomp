/* ROM 0x0CE66A: count down A6+0x62 (reload 0x14, increment A6+0x64); once
 * A6+0x64 reaches 3 (signed), advance A6+0x6C and clear A6+0x62 and A6+0x64. */
#include "bb_auto.h"

int Bb_0CE66A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u); /* 0x0CE66A subq.w #$1,$62(a6) */

    wr16(m, a6 + 0x62u, t);
    if (t & 0x8000u) {                          /* 0x0CE66E bpl.b $ce67a */
        wr16(m, a6 + 0x62u, 0x0014u);           /* 0x0CE670 move.w #$14,$62(a6) */
        wr32(m, a6 + 0x64u, rd32(m, a6 + 0x64u) + 1u); /* 0x0CE676 addq.l #$1,$64(a6) */
    }
    if ((int32_t)rd32(m, a6 + 0x64u) >= 3) {    /* 0x0CE67A cmpi.l #$3,$64(a6) ; blt */
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0CE684 addq.b #$1,$6c(a6) */
        wr16(m, a6 + 0x62u, 0u);                /* 0x0CE688 clr.w $62(a6) */
        wr32(m, a6 + 0x64u, 0u);                /* 0x0CE68C clr.l $64(a6) */
    }
    r->a[7] += 4u;                              /* 0x0CE690 rts */
    return 0;
}
