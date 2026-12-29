/* ROM 0x0024B2: format unsigned 32-bit integer (8(A6)) into decimal ASCII
 * string at (12(A6)), padded on the left to width (18(A6)) with pad char
 * (16(A6)), NUL-terminated. Preserves all registers. */
#include "pb_auto.h"

static uint32_t divu16(uint32_t num, uint16_t den)
{
    uint32_t q = num / den;
    uint32_t rem = num % den;
    if (q > 0xFFFFu) {
        return num;
    }
    return (rem << 16) | (q & 0xFFFFu);
}

int Pb_0024B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t d7, d5, d4;
    uint32_t a0;
    uint16_t d1, d2, d3;

    wr32(m, a6, r->a[6]);                       /* 0x0024B2 link.w a6,#0 */
    wr32(m, a6 - 28u, r->d[1]);                 /* 0x0024B6 movem.l d1-d5/d7/a0,-(a7) */
    wr32(m, a6 - 24u, r->d[2]);
    wr32(m, a6 - 20u, r->d[3]);
    wr32(m, a6 - 16u, r->d[4]);
    wr32(m, a6 - 12u, r->d[5]);
    wr32(m, a6 - 8u, r->d[7]);
    wr32(m, a6 - 4u, r->a[0]);

    d7 = rd32(m, a6 + 8u);                      /* 0x0024BA move.l 8(a6),d7 */
    a0 = rd32(m, a6 + 12u);                     /* 0x0024BE movea.l 12(a6),a0 */
    d1 = rd16(m, a6 + 16u);                     /* 0x0024C2 move.w 16(a6),d1 */
    d2 = rd16(m, a6 + 18u);                     /* 0x0024C6 move.w 18(a6),d2 */

    d7 = divu16(d7, 0x2710u);                   /* 0x0024CA divu.w #$2710,d7 */
    d5 = d7 & 0xFFFFu;                          /* 0x0024CE clr.l d5; move.w d7,d5 */
    d7 = (d7 >> 16) & 0xFFFFu;                  /* 0x0024D2 clr.w d7; swap d7 */
    d3 = 8u;                                    /* 0x0024D6 moveq #8,d3 */
    d4 = 0x03E8u;                               /* 0x0024D8 move.l #$3e8,d4 */

    for (;;) {                                  /* 0x0024DE..0x00250C skip leading zeros */
        d5 = divu16(d5, (uint16_t)d4);          /* 0x0024DE divu.w d4,d5 */
        if ((d5 & 0xFFFFu) != 0u || (int16_t)d3 <= 1) {
            break;                              /* 0x0024E4 bhi $250e / 0x0024EA ble $250e */
        }
        d3 = (uint16_t)(d3 - 1u);               /* 0x0024EC subq.w #1,d3 */
        if (d3 == 4u) {                         /* 0x0024EE cmpi.w #4,d3 */
            d4 = 0x03E8u;                       /* 0x0024F4 move.l #$3e8,d4 */
            d5 = d7;                            /* 0x0024FA move.l d7,d5 */
        } else {
            d4 = divu16(d4, 10u) & 0xFFFFu;     /* 0x0024FE divu.w #$a,d4; andi.l #$ffff,d4 */
            d5 = (d5 >> 16) & 0xFFFFu;          /* 0x002508 clr.w d5; swap d5 */
        }
    }

    d2 = (uint16_t)(d2 - d3);                   /* 0x00250E sub.w d3,d2 */
    while ((int16_t)d2 > 0) {                   /* 0x002510 cmpi.w #0,d2; ble $251c */
        wr8(m, a0++, (uint8_t)d1);              /* 0x002516 move.b d1,(a0)+ */
        d2 = (uint16_t)(d2 - 1u);               /* 0x002518 subq.w #1,d2 */
    }

    for (;;) {                                  /* 0x00251C..0x00254A emit digits */
        d5 = (d5 & 0xFFFF0000u) | ((d5 & 0xFFFFu) | 0x0030u); /* 0x00251C ori.w #$30,d5 */
        wr8(m, a0++, (uint8_t)d5);              /* 0x002520 move.b d5,(a0)+ */
        if ((int16_t)d3 <= 1) {                 /* 0x002522 cmpi.w #1,d3; ble $254c */
            break;
        }
        d3 = (uint16_t)(d3 - 1u);               /* 0x002528 subq.w #1,d3 */
        if (d3 == 4u) {                         /* 0x00252A cmpi.w #4,d3 */
            d4 = 0x03E8u;                       /* 0x002530 move.l #$3e8,d4 */
            d5 = d7;                            /* 0x002536 move.l d7,d5 */
        } else {
            d4 = divu16(d4, 10u) & 0xFFFFu;     /* 0x00253A divu.w #$a,d4; andi.l #$ffff,d4 */
            d5 = (d5 >> 16) & 0xFFFFu;          /* 0x002544 clr.w d5; swap d5 */
        }
        d5 = divu16(d5, (uint16_t)d4);          /* 0x002548 divu.w d4,d5 */
    }

    wr8(m, a0, 0u);                             /* 0x00254C move.b #0,(a0)+ */
    r->a[7] = sp + 4u;                          /* 0x002550..0x002556 movem/unlk/rts */
    return 0;
}
