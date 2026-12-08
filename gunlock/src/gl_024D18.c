/* ROM 0x024D18: render the two 0xE0-entry scanline tables of an object at A6.
 * First it walks 0xE0 pixels who/angle pairs through the ROM 0x9EF6 sine
 * table into 0x402538 (or negates the result when A5-0x5D51 is set), advances
 * the object's position/speed fields; then it fills 0x402394 from the 32-bit
 * X plus the object's Y step and the same sine table. */
#include "gl_auto.h"

int Gl_024D18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0, d1 = r->d[1], d2, d3, d4, d5, d6, d7;
    uint32_t a1, a2;
    int neg = 0;

    if (rd8(m, a5 - 0x5D51u) != 0u) {                   /* 0x024D18 tst.b -$5d51(a5) ; 0x024D1C bne */
        neg = 1;                                        /* 0x024DDC */
    }

    /* ---- first table: 0x402538 ---- */
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, a6 - 0x30u); /* 0x024D20 move.w -$30(a6),d2 */
    d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a6 - 0x2Cu); /* 0x024D24 move.w -$2c(a6),d3 */
    d4 = (r->d[4] & 0xFFFF0000u) | rd16(m, a6 - 0x28u); /* 0x024D28 move.w -$28(a6),d4 */
    d5 = (r->d[5] & 0xFFFF0000u) | rd16(m, a6 - 0x24u); /* 0x024D2C move.w -$24(a6),d5 */
    d6 = (r->d[6] & 0xFFFF0000u) | rd16(m, a6 - 0x20u); /* 0x024D30 move.w -$20(a6),d6 */
    d7 = (r->d[7] & 0xFFFF0000u) | 0x00DFu;             /* 0x024D34 move.w #$df,d7 */
    a1 = 0x00402538u;                                   /* 0x024D38 lea.l $402538.l,a1 */
    a2 = 0x00009EF6u;                                   /* 0x024D3E lea.l $9ef6.l,a2 */
    for (;;) {
        d0 = d2 & 0x00FFu;                              /* 0x024D44 moveq #0,d0 ; 0x024D46 move.b d2,d0 */
        d1 = (d1 & 0xFFFF0000u) |
             rd16(m, a2 + (uint32_t)(uint16_t)d0 * 2u); /* 0x024D48 move.w (a2,d0.w*2),d1 */
        d1 = (uint32_t)((int32_t)(int16_t)(uint16_t)d1 *
                        (int32_t)(int16_t)(uint16_t)d3); /* 0x024D4C muls.w d3,d1 */
        d0 = d4 & 0x00FFu;                              /* 0x024D4E moveq #0,d0 ; 0x024D50 move.b d4,d0 */
        d0 = (d0 & 0xFFFF0000u) |
             rd16(m, a2 + (uint32_t)(uint16_t)d0 * 2u); /* 0x024D52 move.w (a2,d0.w*2),d0 */
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                        (int32_t)(int16_t)(uint16_t)d5); /* 0x024D56 muls.w d5,d0 */
        d1 = d1 + d0;                                   /* 0x024D58 add.l d0,d1 */
        d1 = (uint32_t)((int32_t)d1 >> 8);              /* 0x024D5A asr.l #8,d1 */
        if (neg)                                        /* 0x024E18 neg.w d1 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d1);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)d1;         /* 0x024D5C move.w d1,d0 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)~(uint16_t)d1; /* 0x024D5E not.w d1 */
        d1 = (d1 & 0xFFFF0000u) | ((uint16_t)d1 & 0x003Fu); /* 0x024D60 andi.w #$3f,d1 */
        d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 & 0xFFC0u); /* 0x024D64 andi.w #$ffc0,d0 */
        d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 | (uint16_t)d1); /* 0x024D68 or.w d1,d0 */
        wr16(m, a1, (uint16_t)d0);                      /* 0x024D6A move.w d0,(a1)+ */
        a1 += 2u;
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 + 1u);  /* 0x024D6C addq.w #1,d2 */
        d0 = d6 & 0x00FFu;                              /* 0x024D6E moveq #0,d0 ; 0x024D70 move.b d6,d0 */
        d0 = (d0 & 0xFFFF0000u) |
             rd16(m, a2 + (uint32_t)(uint16_t)d0 * 2u); /* 0x024D72 move.w (a2,d0.w*2),d0 */
        d1 = 9u;                                        /* 0x024D76 moveq #9,d1 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((int16_t)(uint16_t)d0 >> 9);    /* 0x024D78 asr.w d1,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x0020u); /* 0x024D7A addi.w #$20,d0 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 + (uint16_t)d0); /* 0x024D7E add.w d0,d4 */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 + 1u);  /* 0x024D80 addq.w #1,d6 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u);  /* 0x024D82 dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

    wr32(m, a6 - 0x30u, rd32(m, a6 - 0x30u) + 0x00011000u); /* 0x024D86 addi.l #$11000 */
    wr16(m, a6 - 0x28u, (uint16_t)(rd16(m, a6 - 0x28u) + 1u)); /* 0x024D8E addq.w #1 */
    d0 = rd32(m, a5 - 0x7F0Au);                         /* 0x024D92 move.l -$7f0a(a5),d0 */
    wr32(m, a6 - 0x20u, rd32(m, a6 - 0x20u) + d0);      /* 0x024D96 add.l d0,-$20(a6) */

    /* ---- second table: 0x402394 ---- */
    d2 = rd32(m, a6 - 0x1Cu);                           /* 0x024D9A move.l -$1c(a6),d2 */
    d3 = rd32(m, a6 - 0x18u);                           /* 0x024D9E move.l -$18(a6),d3 */
    d4 = (d4 & 0xFFFF0000u) | rd16(m, a6 - 0x14u);      /* 0x024DA2 move.w -$14(a6),d4 */
    d4 = d4 << 2;                                       /* 0x024DA6 asl.l #2,d4 */
    d5 = (d5 & 0xFFFF0000u) | 0x01FFu;                  /* 0x024DAC move.w #$1ff,d5 */
    d7 = (d7 & 0xFFFF0000u) | 0x00DFu;                  /* 0x024DAA move.w #$df,d7 */
    a1 = 0x00402394u;                                   /* 0x024DB0 lea.l $402394.l,a1 */
    a2 = 0x00009EF6u;                                   /* 0x024DB6 lea.l $9ef6.l,a2 */
    for (;;) {
        d0 = 0u;                                        /* 0x024DBC moveq #0,d0 */
        d2 = (d2 >> 16) | (d2 << 16);                   /* 0x024DBE swap d2 */
        d0 |= d2 & 0x00FFu;                             /* 0x024DC0 move.b d2,d0 */
        d2 = (d2 >> 16) | (d2 << 16);                   /* 0x024DC2 swap d2 */
        d0 = (d0 & 0xFFFF0000u) |
             rd16(m, a2 + (uint32_t)(uint16_t)d0 * 2u); /* 0x024DC4 move.w (a2,d0.w*2),d0 */
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                        (int32_t)(int16_t)(uint16_t)d4); /* 0x024DC8 muls.w d4,d0 */
        d0 = (d0 >> 16) | (d0 << 16);                   /* 0x024DCA swap d0 */
        if (neg)                                        /* 0x024E8A neg.w d0 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);
        d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 & (uint16_t)d5); /* 0x024DCC and.w d5,d0 */
        wr16(m, a1, (uint16_t)d0);                      /* 0x024DCE move.w d0,(a1)+ */
        a1 += 2u;
        d2 = d2 + d3;                                   /* 0x024DD0 add.l d3,d2 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u);  /* 0x024DD2 dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    wr16(m, a6 - 0x1Cu, (uint16_t)(rd16(m, a6 - 0x1Cu) - 1u)); /* 0x024DD6 subq.w #1 */

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[1] = a1; r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x024DDA rts */
    return 0;
}
