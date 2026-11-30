/* ROM 0x0F4FB4: format the long at A6+8 as a decimal string at *(A6+0xC):
 * leading zeroes suppressed (digit weights 1000,100,10,1 over the high and
 * the low four digits), padded in front with the char at A6+0x10 up to
 * (A6+0x12) columns, NUL-terminated. Same code as elvactr 0x0007A6.
 * Every register is saved/restored (movem d1-d5/d7/a0, link/unlk a6). */
#include "bb_auto.h"

/* divu.w: quotient in the low word, remainder in the high word; on overflow
 * the destination is left unchanged. */
static uint32_t divu_w(uint32_t v, uint16_t d)
{
    uint32_t q = v / (uint32_t)d;

    if (q > 0xFFFFu)
        return v;
    return ((v % (uint32_t)d) << 16) | q;
}

int Bb_0F4FB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t d1, d2, d3, d4, d5, d7, a0;

    wr32(m, a6, r->a[6]);                       /* 0x0F4FB4 link.w a6,#0 */
    /* 0x0F4FB8 movem.l d1-d5/d7/a0,-(a7): 7 longs below A6 */
    wr32(m, a6 - 28u, r->d[1]);
    wr32(m, a6 - 24u, r->d[2]);
    wr32(m, a6 - 20u, r->d[3]);
    wr32(m, a6 - 16u, r->d[4]);
    wr32(m, a6 - 12u, r->d[5]);
    wr32(m, a6 - 8u, r->d[7]);
    wr32(m, a6 - 4u, r->a[0]);

    d7 = rd32(m, a6 + 0x08u);                   /* 0x0F4FBC */
    a0 = rd32(m, a6 + 0x0Cu);                   /* 0x0F4FC0 */
    d1 = rd16(m, a6 + 0x10u);                   /* 0x0F4FC4 (low word only) */
    d2 = rd16(m, a6 + 0x12u);                   /* 0x0F4FC8 (low word only) */

    d7 = divu_w(d7, 0x2710u);                   /* 0x0F4FCC divu.w #$2710,d7 */
    d5 = d7 & 0xFFFFu;                          /* 0x0F4FD0 clr.l d5 ; move.w d7,d5 */
    d7 = d7 >> 16;                              /* 0x0F4FD4 clr.w d7 ; swap d7 */
    d3 = 8u;                                    /* 0x0F4FD8 moveq #8,d3 */
    d4 = 0x03E8u;                               /* 0x0F4FDA */

lead:
    d5 = divu_w(d5, (uint16_t)d4);              /* 0x0F4FE0 divu.w d4,d5 */
    if ((uint16_t)d5 == 0u && (int16_t)d3 > 1) { /* 0x0F4FE2 bhi ; 0x0F4FE8 ble */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u); /* 0x0F4FEE subq.w */
        if ((uint16_t)d3 == 4u) {               /* 0x0F4FF0 */
            d4 = 0x03E8u;                       /* 0x0F4FF6 */
            d5 = d7;                            /* 0x0F4FFC */
        } else {
            d4 = divu_w(d4, 0x000Au) & 0xFFFFu; /* 0x0F5000 ; 0x0F5004 andi.l */
            d5 = d5 >> 16;                      /* 0x0F500A clr.w ; swap */
        }
        goto lead;
    }

    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - d3); /* 0x0F5010 sub.w d3,d2 */
    while ((int16_t)d2 > 0) {                   /* 0x0F5012 cmpi.w #0 ; ble */
        wr8(m, a0, (uint8_t)d1);                /* 0x0F5018 move.b d1,(a0)+ */
        a0 += 1u;
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - 1u); /* 0x0F501A */
    }

    for (;;) {
        d5 |= 0x0030u;                          /* 0x0F501E ori.w #$30,d5 */
        wr8(m, a0, (uint8_t)d5);                /* 0x0F5022 move.b d5,(a0)+ */
        a0 += 1u;
        if ((int16_t)d3 <= 1)                   /* 0x0F5024 cmpi.w #1 ; ble */
            break;
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u); /* 0x0F502A */
        if ((uint16_t)d3 == 4u) {               /* 0x0F502C */
            d4 = 0x03E8u;                       /* 0x0F5032 */
            d5 = d7;                            /* 0x0F5038 */
        } else {
            d4 = divu_w(d4, 0x000Au) & 0xFFFFu; /* 0x0F503C ; 0x0F5040 */
            d5 = d5 >> 16;                      /* 0x0F5046 clr.w ; swap */
        }
        d5 = divu_w(d5, (uint16_t)d4);          /* 0x0F504A divu.w d4,d5 */
    }
    wr8(m, a0, 0u);                             /* 0x0F504E move.b #0,(a0)+ */

    /* 0x0F5052 movem.l (a7)+ restores every register; 0x0F5056 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] = sp + 4u;                          /* 0x0F5058 rts */
    return 0;
}
