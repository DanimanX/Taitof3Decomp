/* ROM 0x0CE71A: update boss facing (A6+0x6E / A6+3 bit 0 / A5+0x6EFE) from
 * wall-hit bits 2/3 of A6+1, decrement timer A6+0x62, and on underflow reload
 * 0x60 and switch to sub-state 1 (A6+0x72 = 2, A6+0x68 = 0). */
#include "bb_auto.h"

int Bb_0CE71A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t;

    if (rd8(m, a6 + 1u) & 0x04u) {              /* 0x0CE71A btst.b #$2,$1(a6) */
        wr8(m, a6 + 0x6Eu, 1u);                 /* 0x0CE722 move.b #$1,$6e(a6) */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0CE728 bset.b #$0,$3(a6) */
        wr8(m, a5 + 0x6EFEu, 1u);               /* 0x0CE72E move.b #$1,$6efe(a5) */
    } else if (rd8(m, a6 + 1u) & 0x08u) {       /* 0x0CE736 btst.b #$3,$1(a6) */
        wr8(m, a6 + 0x6Eu, 0u);                 /* 0x0CE73E clr.b $6e(a6) */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CE742 bclr.b #$0,$3(a6) */
        wr8(m, a5 + 0x6EFEu, 1u);               /* 0x0CE748 move.b #$1,$6efe(a5) */
    }
    t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);   /* 0x0CE74E subq.w #$1,$62(a6) */
    wr16(m, a6 + 0x62u, t);
    if (t & 0x8000u) {                          /* 0x0CE752 bpl.b $ce76a */
        wr16(m, a6 + 0x62u, 0x0060u);           /* 0x0CE754 move.w #$60,$62(a6) */
        wr8(m, a6 + 0x6Cu, 1u);                 /* 0x0CE75A move.b #$1,$6c(a6) */
        wr16(m, a6 + 0x72u, 2u);                /* 0x0CE760 move.w #$2,$72(a6) */
        wr32(m, a6 + 0x68u, 0u);                /* 0x0CE766 clr.l $68(a6) */
    }
    r->a[7] += 4u;                              /* 0x0CE76A rts */
    return 0;
}
