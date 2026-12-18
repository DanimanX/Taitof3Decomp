/* ROM 0x044A66: toggle portrait/stage select side bit 2 at A2+0x1E, decrement index A2+0x18 if toggled to non-zero, and load entry fields from table 0x08B058. */
#include "kk_auto.h"

int Kk_044A66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t val1e = (uint16_t)(rd16(m, a2 + 0x1Eu) ^ 0x0004u);    /* 0x044A66 eori.w #$4,$1e(a2) */
    uint16_t idx;
    uint32_t prod, a0, a1;

    wr16(m, a2 + 0x1Eu, val1e);
    if (val1e != 0u) {                                             /* 0x044A6C beq.b $44a7a */
        idx = (uint16_t)(rd16(m, a2 + 0x18u) - 1u);                /* 0x044A6E subq.w #$1,$18(a2) */
        if ((int16_t)idx < 0) {                                    /* 0x044A72 bpl.b $44a7a */
            idx = 0u;                                              /* 0x044A74 move.w #$0,$18(a2) */
        }
        wr16(m, a2 + 0x18u, idx);
    } else {
        idx = rd16(m, a2 + 0x18u);
    }

    a0 = 0x0008B058u;                                              /* 0x044A7A lea.l $8b058.l,a0 */
    prod = (uint32_t)idx * 0x002Au;                                /* 0x044A80..0x044A84 move.w $18(a2),d0 ; mulu.w #$2a,d0 */
    a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(prod & 0xFFFFu)); /* 0x044A88 adda.w d0,a0 */
    wr16(m, a2 + 0x14u, (uint16_t)(idx << 2));                     /* 0x044A8A..0x044A92 move.w $18(a2),d0 ; add.w d0,d0 ; add.w d0,d0 ; move.w d0,$14(a2) */
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x24u));                      /* 0x044A96 move.w $24(a0),$c(a2) */
    a1 = rd32(m, (uint32_t)((int32_t)a0 + 0x1C + (int32_t)(int16_t)val1e)); /* 0x044A9C..0x044AA0 move.w $1e(a2),d0 ; movea.l $1c(a0,d0.w),a1 */
    wr32(m, a2 + 0x1Au, a1);                                       /* 0x044AA4 move.l a1,$1a(a2) */
    wr16(m, a2 + 0x10u, rd16(m, a1 - 2u));                         /* 0x044AA8 move.w -$2(a1),$10(a2) */
    wr16(m, a2 + 0x0Eu, 0u);                                       /* 0x044AAE clr.w $e(a2) */

    r->d[0] = (prod & 0xFFFF0000u) | val1e;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x044AB2 rts */
    return 0;
}
