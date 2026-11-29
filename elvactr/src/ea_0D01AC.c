/* ROM 0x0D01AC: build the five records of a "number bar" into the sprite list
 * at A5+0x1D00. w[A4+0x10] picks the entry of the 16-byte position table at
 * 0x0D0434 whose consecutive word pairs are the segment widths; the per-digit
 * tile offsets come from 0x0D03F0 and the glyph pointers from the long table
 * at 0x0D0574. D7 is a 2-bit-per-segment mask shifted left every pass:
 *
 *   0D01AC  d0 = w[a4+0x10] >> 2 ; a3 = 0x0D0434 + (d0 & 0xf)*16
 *           d5 = (w[a4+0x10] >> 6) + 2 ; a2 = 0x0D03F0 ; d6 = 4 (5 passes)
 *   0D01CA  d1 = w(a3) ; d2 = w(a3+2) - d1 ; d2 <= 0 -> next
 *   0D01D6  d2/d3 = the 0x0D03F0 pair indexed by the width ; d4 = d2 >> 5
 *   0D01E6  d0 = word at A4+0x25+d5*2, |= 0x12 -> a1 = long[0x0D0574+d0*4]
 *   0D01F4  d0 = w[a4+0xa]-8+d4-w[$1bc4] ; d1 = w[a3]+w[a4+0xc]-w[$1bc6]
 *   0D0208  D7 bit 15 -> push the 0x30 record (glyph pointer a1)
 *   0D0238  D7 bit 14 -> push the 0x0a record (pointer 0x3FE4A)
 *   0D026A  a3 += 2 ; --d5 ; d7 <<= 2 ; dbra d6
 */
#include "ea_auto.h"

/* push the 8-word + long record (0x14 bytes) onto the A5+0x1D00 list */
static uint32_t push_rec(const f3mem_t *m, uint32_t a5, uint16_t tag, uint16_t d0,
                     uint16_t d1, uint16_t d2, uint16_t d3, uint32_t tail)
{
    uint32_t a0 = rd32(m, a5 + 0x1D00u);

    a0 -= 2u;
    wr16(m, a0, 0u);                          /* 0x0D0216 / 0x0D0248 */
    a0 -= 2u;
    wr16(m, a0, 0u);                          /* 0x0D021A / 0x0D024C */
    a0 -= 2u;
    wr16(m, a0, tag);                         /* 0x0D021E / 0x0D0250 */
    a0 -= 2u;
    wr16(m, a0, d1);                          /* 0x0D0222 / 0x0D0254 */
    a0 -= 2u;
    wr16(m, a0, d0);                          /* 0x0D0224 / 0x0D0256 */
    a0 -= 2u;
    wr16(m, a0, d2);                          /* 0x0D0226 / 0x0D0258 */
    a0 -= 2u;
    wr16(m, a0, d3);                          /* 0x0D0228 / 0x0D025A */
    a0 -= 4u;
    wr32(m, a0, tail);                        /* 0x0D022A / 0x0D025C */
    wr16(m, a5 + 0x1CF0u,                     /* 0x0D022C / 0x0D0262 */
         (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);                /* 0x0D0230 / 0x0D0266 */
    return a0;
}

int Ea_0D01AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2, a3;
    int16_t s;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x10u);   /* 0x0D01AC move.w */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 >> 2);   /* 0x0D01B0 lsr.w #2 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)d0;          /* 0x0D01B2 move.w d0,d5 */
    d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 & 0x000Fu);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 4);
    a3 = 0x000D0434u + (uint32_t)(int16_t)(uint16_t)d0;   /* 0x0D01BA/0x0D01BE */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 >> 4); /* 0x0D01C0 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 + 2u); /* 0x0D01C2 */
    a2 = 0x000D03F0u;                                /* 0x0D01C4 */
    d6 = 4u;                                         /* 0x0D01C8 moveq #$4 */

    for (;;) {
        uint16_t idx;

        d2 = (d2 & 0xFFFF0000u) | rd16(m, a3 + 2u);  /* 0x0D01CA */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a3);       /* 0x0D01CE */
        s = (int16_t)(uint16_t)((uint16_t)d2 - (uint16_t)d1); /* 0x0D01D0 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)s;
        if (s <= 0)                                  /* 0x0D01D2 ble.w */
            goto next;

        idx = (uint16_t)((uint32_t)(int16_t)s * 4u);  /* d2.w index, scale 1 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a2 + idx + 2u);  /* 0x0D01D6 */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a2 + idx);       /* 0x0D01DA */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)(d2 >> 5);     /* 0x0D01DE lsr.w */
        d5 = (d5 & 0xFFFF0000u) | ((uint16_t)d5 & 0x0007u);/* 0x0D01E2 */

        /* 0x0D01E6 move.w (0x25,a4,d5.l*2),d0 ; 0x0D01EA ori.b #$12,d0 */
        d0 = (d0 & 0xFFFF0000u) |
             rd16(m, a4 + 0x25u + d5 * 2u);
        d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) | 0x12u);
        /* 0x0D01EC movea.l (0x386,PC,D0.w*4),a1 -> base 0x0D01EE + 0x386 */
        a1 = rd32(m, 0x000D0574u + (uint32_t)(int16_t)(uint16_t)d0 * 4u);

        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Au);     /* 0x0D01F4 */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0Cu)); /* 0x0D01F8 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u); /* 0x0D01FC */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d4);
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u));  /* 0x0D0200 */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u));  /* 0x0D0204 */

        /* 0x0D0208 tst.w d7 ; bpl ; 0x0D020C tst.w $1cf0(a5) ; beq */
        if ((int16_t)(uint16_t)d7 < 0 && rd16(m, a5 + 0x1CF0u) != 0u)
            a0 = push_rec(m, a5, 0x0030u, (uint16_t)d0, (uint16_t)d1,
                          (uint16_t)d2, (uint16_t)d3, a1);

        /* 0x0D0234 subq.w #8,d0 ; add.w d4,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d4);

        /* 0x0D0238 btst.b #$e,d7 ; beq ; 0x0D023E tst.w $1cf0(a5) ; beq */
        if (((uint16_t)d7 & 0x4000u) != 0u && rd16(m, a5 + 0x1CF0u) != 0u)
            a0 = push_rec(m, a5, 0x000Au, (uint16_t)d0, (uint16_t)d1,
                          (uint16_t)d2, (uint16_t)d3, 0x0003FE4Au);

next:
        a3 += 2u;                                        /* 0x0D026A addq.w */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - 1u);
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 << 2); /* 0x0D026E */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 - 1u);
        if ((uint16_t)d6 == 0xFFFFu)                     /* 0x0D0270 dbra d6 */
            break;
    }

    r->d[0] = d0;                                        /* 0x0D0274 rts */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}
