/* ROM 0x0C9A4A: scroll-decay timer. While the long A5+0x1C4A is positive and
 * the scroll A5+0x1BC4 is at or past 0xFE00, it counts A5+0x1C6E up to 0x258,
 * decays the decrement A5+0x1C4E by 0x120 per call while above 0x1800,
 * subtracts A5+0x1C4E from A5+0x1C4A (clamping at 0) and publishes the
 * negated integer part of A5+0x1C4A to A5+0xA3C. */
#include "ea_auto.h"

int Ea_0C9A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    int32_t v;

    /* 0x0C9A4A tst.l $1c4a(a5) ; 0x0C9A4E ble */
    if ((int32_t)rd32(m, a5 + 0x1C4Au) > 0) {
        /* 0x0C9A50 cmpi.w #$fe00,$1bc4(a5) ; 0x0C9A56 blt */
        if ((int16_t)rd16(m, a5 + 0x1BC4u) >= (int16_t)0xFE00) {
            wr16(m, a5 + 0x1C6Eu, (uint16_t)(rd16(m, a5 + 0x1C6Eu) + 1u)); /* 0x0C9A58 */
            /* 0x0C9A5C cmpi.w #$258,$1c6e(a5) ; 0x0C9A62 blt */
            if ((int16_t)rd16(m, a5 + 0x1C6Eu) >= 0x0258) {
                /* 0x0C9A64 cmpi.l #$1800,$1c4e(a5) ; 0x0C9A6C ble */
                if ((int32_t)rd32(m, a5 + 0x1C4Eu) > 0x1800)
                    wr32(m, a5 + 0x1C4Eu, rd32(m, a5 + 0x1C4Eu) - 0x120u); /* 0x0C9A6E */
                d0 = rd32(m, a5 + 0x1C4Eu);           /* 0x0C9A76 */
                v = (int32_t)(rd32(m, a5 + 0x1C4Au) - d0);  /* 0x0C9A7A sub.l */
                wr32(m, a5 + 0x1C4Au, (uint32_t)v);
                if (v < 0)                            /* 0x0C9A7E bpl */
                    wr32(m, a5 + 0x1C4Au, 0u);        /* 0x0C9A80 clr.l */
                /* 0x0C9A84 move.w $1c4a(a5),d0 (the HIGH word) ; 0x0C9A88 neg.w */
                d0 = (uint16_t)(0u - (uint16_t)(rd32(m, a5 + 0x1C4Au) >> 16));
                r->d[0] = (rd32(m, a5 + 0x1C4Eu) & 0xFFFF0000u) | d0;
                wr16(m, a5 + 0x0A3Cu, (uint16_t)d0);  /* 0x0C9A8A */
            }
        }
    }
    r->a[7] += 4u;                                    /* 0x0C9A8E rts */
    return 0;
}
