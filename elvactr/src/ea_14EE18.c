/* ROM 0x14EE18: latch the "input seen" flag at A5+0x3732 when the pad bytes
 * at A5-0x6105 report a new press (bit 0 / bit 1) and the matching edge
 * history byte (A5-0x7F47 / A5-0x7F43) still has one of bits 4-5 set. */
#include "ea_auto.h"

int Ea_14EE18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];

    if (rd8(m, a5 - 0x6105u) & 0x01u) {                /* 0x14EE18 btst.b #$0 */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F47u); /* 0x14EE22 move.b */
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x0030u);      /* 0x14EE26 andi.w #$30,d1 */
        if (d1 & 0xFFFFu)                              /* 0x14EE2A beq.w */
            wr16(m, a5 + 0x3732u, 1u);                 /* 0x14EE2E move.w #$1 */
    }

    if (rd8(m, a5 - 0x6105u) & 0x02u) {                /* 0x14EE34 btst.b #$1 */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F43u); /* 0x14EE3E move.b */
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x0030u);      /* 0x14EE42 andi.w #$30,d1 */
        if (d1 & 0xFFFFu)                              /* 0x14EE46 beq.w */
            wr16(m, a5 + 0x3732u, 1u);                 /* 0x14EE4A move.w #$1 */
    }

    /* 0x14EE50 tst.w $3732(a5): condition codes only */
    {
        uint16_t v = rd16(m, a5 + 0x3732u);
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((v & 0x8000u) ? 0x0008u : 0u) | (v == 0u ? 0x0004u : 0u));
    }
    r->d[1] = d1;
    r->a[7] = r->a[7] + 4u;                            /* 0x14EE54 rts */
    return 0;
}
