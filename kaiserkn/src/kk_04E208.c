/* ROM 0x04E208: spawn A0[0]+1 particle entries at (D2.w, D3.w) + camera offset (A5+0x616A/6E) into A5+0x5798 pool via 0x04D1CE. */
#include "kk_auto.h"

/* ROM 0x04D1CE: allocate free particle slot in A5+0x5798.. (48 x 0x20 bytes), initialize it, and tick remaining slots. */
static void helper_04D1CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x5798u;                               /* 0x04D1CE lea.l $5798(a5), a0 */
    uint16_t d7w = 0x002Fu;                                        /* 0x04D1D4 move.w #$2f, d7 */
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];

    push_word(m, r, (uint16_t)r->d[7]);                            /* 0x04D1D2 move.w d7, -(a7) */

    for (;;) {
        uint16_t w = (uint16_t)(rd16(m, a0) - 1u);                 /* 0x04D1D8 subq.w #$1, (a0) */
        wr16(m, a0, w);
        if ((int16_t)w < 0) {                                      /* 0x04D1DA bmi.b $4d1e8 */
            break;
        }
        a0 += 0x20u;                                               /* 0x04D1DC lea.l $20(a0), a0 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x04D1E0 dbra d7, $4d1d8 */
        if (d7w == 0xFFFFu) {
            r->a[0] = a0;
            r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));         /* 0x04D1E4 move.w (a7)+, d7 */
            r->a[7] += 2u;
            r->a[7] += 4u;                                         /* 0x04D1E6 rts */
            return;
        }
    }

    wr16(m, a0, 0x002Fu);                                          /* 0x04D1E8 move.w #$2f, (a0) */
    wr16(m, a0 + 0x1Au, 0u);                                       /* 0x04D1EC clr.w $1a(a0) */
    wr16(m, a0 + 0x02u, 0u);                                       /* 0x04D1F0 clr.w $2(a0) */
    wr16(m, a0 + 0x1Eu, 0u);                                       /* 0x04D1F4 clr.w $1e(a0) */
    wr16(m, a0 + 0x1Cu, (uint16_t)d3);                             /* 0x04D1F8 move.w d3, $1c(a0) */
    d3 = (d3 << 16) | (d3 >> 16);                                  /* 0x04D1FC swap d3 */
    wr16(m, a0 + 0x18u, (uint16_t)d3);                             /* 0x04D1FE move.w d3, $18(a0) */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d2;                        /* 0x04D202 move.w d2, d3 */
    d3 = (d3 << 16) | (d3 >> 16);                                  /* 0x04D204 swap d3 */
    d2 &= 0xFFFF0000u;                                             /* 0x04D206 clr.w d2 */
    d3 &= 0xFFFF0000u;                                             /* 0x04D208 clr.w d3 */
    wr32(m, a0 + 0x08u, r->d[0]);                                  /* 0x04D20A movem.l d0-d3, $8(a0) */
    wr32(m, a0 + 0x0Cu, r->d[1]);
    wr32(m, a0 + 0x10u, d2);
    wr32(m, a0 + 0x14u, d3);
    wr32(m, a0 + 0x04u, rd32(m, 0x0004D1B6u + (uint32_t)((int32_t)(int16_t)d4w * 4))); /* 0x04D210 move.l $4d1b6(pc, d4.w*4), $4(a0) */
    r->d[2] = d2;
    r->d[3] = d3;

    for (;;) {
        a0 += 0x20u;                                               /* 0x04D21E lea.l $20(a0), a0 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x04D222 dbra d7, $4d218 */
        if (d7w == 0xFFFFu) {
            break;
        }
        {
            uint16_t w = rd16(m, a0);                              /* 0x04D218 tst.w (a0) */
            if ((int16_t)w >= 0) {                                 /* 0x04D21A bmi.b $4d21e */
                wr16(m, a0, (uint16_t)(w - 1u));                   /* 0x04D21C subq.w #$1, (a0) */
            }
        }
    }

    r->a[0] = a0;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                 /* 0x04D226 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                 /* 0x04D228 rts */
}

int Kk_04E208(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a1 = r->a[0];                                         /* 0x04E20C movea.l a0, a1 */
    uint16_t d7w = rd16(m, a1);                                    /* 0x04E20E move.w (a1)+, d7 */
    uint16_t d5w = (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 + 0x616Au)); /* 0x04E210..0x04E214 move.w d2, d5 ; add.w $616a(a5), d5 */
    uint16_t d6w = (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 + 0x616Eu)); /* 0x04E212..0x04E218 move.w d3, d6 ; add.w $616e(a5), d6 */

    r->a[7] -= 12u;                                                /* 0x04E208 movem.l d2-d3/a1, -(a7) */
    sp = r->a[7];
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->d[3]);
    wr32(m, sp + 8u, r->a[1]);
    a1 += 2u;

    do {
        int32_t d0s = (int32_t)(int16_t)rd16(m, a1);               /* 0x04E21C..0x04E220 move.w (a1)+, d0 ; ext.l d0 ; asl.l #$8, d0 */
        int32_t d1s = (int32_t)(int16_t)rd16(m, a1 + 2u);          /* 0x04E222..0x04E226 move.w (a1)+, d1 ; ext.l d1 ; asl.l #$8, d1 */
        uint32_t d2 = rd32(m, a1 + 4u);                            /* 0x04E228 move.l (a1)+, d2 */
        uint32_t d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a6 + 0x0Au); /* 0x04E22A move.w $a(a6), d3 */
        a1 += 8u;

        if ((d3 & 0x0100u) != 0u) {                                /* 0x04E22E..0x04E232 btst #$8, d3 ; beq.b $4e23a */
            d2 = (d2 << 16) | (d2 >> 16);                          /* 0x04E234 swap d2 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)d2); /* 0x04E236 neg.w d2 */
            d2 = (d2 << 16) | (d2 >> 16);                          /* 0x04E238 swap d2 */
        }
        d3 = (d3 << 16) | (d3 >> 16);                              /* 0x04E23A swap d3 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(rd16(m, a6 + 0x06u) + rd16(m, a1)); /* 0x04E23C..0x04E240 move.w $6(a6), d3 ; add.w (a1)+, d3 */
        a1 += 2u;

        d2 = (d2 << 16) | (d2 >> 16);                              /* 0x04E246 swap d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + d5w); /* 0x04E248 add.w d5, d2 */
        d2 = (d2 << 16) | (d2 >> 16);                              /* 0x04E24A swap d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + d6w); /* 0x04E24C add.w d6, d2 */

        r->d[0] = (uint32_t)(d0s << 8);
        r->d[1] = (uint32_t)(d1s << 8);
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], 0x0001u);                      /* 0x04E242 move.w #$1, d4 */
        r->d[5] = set_word(r->d[5], d5w);
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = set_word(r->d[7], d7w);
        r->a[1] = a1;

        push_long(m, r, 0x0004E254u);                              /* 0x04E24E jsr $4d1ce.l */
        helper_04D1CE(m, r);

        d7w = (uint16_t)(d7w - 1u);                                /* 0x04E254 dbra d7, $4e21c */
    } while (d7w != 0xFFFFu);

    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->d[2] = rd32(m, sp + 0u);                                    /* 0x04E258 movem.l (a7)+, d2-d3/a1 */
    r->d[3] = rd32(m, sp + 4u);
    r->a[1] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u + 4u;                                       /* 0x04E25C rts */
    return 0;
}
