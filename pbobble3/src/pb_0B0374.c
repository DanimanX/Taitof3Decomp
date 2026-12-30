/* ROM 0x0B0374: Scan active grid for bubbles below row 12; pop matching bubbles or count obstacles. */
#include "pb_auto.h"

/* 0x0B206C (no capture reaches it yet, not counted) */
static int pb_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;

    push_long(m, r, r->d[4]);                       /* 0x0B206C movem.l d4, -(a7) */
    a2 = rd32(m, 0x0041F768u);                      /* 0x0B2070 movea.l $41f768.l, a2 */
    wr32(m, a2 + 0u, rd32(m, a1 + 0u));             /* 0x0B2076 move.l (a1), (a2) */
    wr32(m, a2 + 4u, rd32(m, a1 + 4u));             /* 0x0B2078 move.l $4(a1), $4(a2) */
    wr32(m, a2 + 8u, rd32(m, a1 + 8u));             /* 0x0B207E move.l $8(a1), $8(a2) */
    wr32(m, a2 + 12u, rd32(m, a1 + 12u));           /* 0x0B2084 move.l $c(a1), $c(a2) */
    wr8(m, a2 + 6u, 0u);                            /* 0x0B208A clr.b $6(a2) */
    wr8(m, a2 + 7u, 0u);                            /* 0x0B208E clr.b $7(a2) */
    wr8(m, a2 + 4u, 0u);                            /* 0x0B2092 clr.b $4(a2) */
    wr8(m, a2 + 5u, 0u);                            /* 0x0B2096 clr.b $5(a2) */

    if ((rd8(m, a1) & 0x10u) != 0u) {               /* 0x0B209A btst.b #$4, (a1) */
        if (rd8(m, a1 + 2u) < 9u) {                 /* 0x0B20A0 cmpi.b #$9, $2(a1) ; bcc $b20b2 */
            wr8(m, a2 + 4u, rd8(m, a2 + 8u));       /* 0x0B20A8 move.b $8(a2), $4(a2) */
            wr8(m, a2 + 8u, 0u);                    /* 0x0B20AE clr.b $8(a2) */
        }
        if (rd8(m, a1 + 2u) == 0x20u) {             /* 0x0B20B2 cmpi.b #$20, $2(a1) */
            uint8_t row = rd8(m, a1 + 5u);
            uint8_t col = rd8(m, a1 + 4u);
            uint8_t maxc = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
            int edge = 0;
            if (row == 0u) {                        /* 0x0B20BA tst.b $5(a1) */
                edge = 1;
            } else {
                int odd_row = ((row & 1u) != 0u);
                int flipped = ((rd8(m, 0x0041F838u) & 2u) != 0u);
                if (!flipped ? odd_row : !odd_row) { /* 0x0B20C0..0x0B20DA */
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | maxc; /* 0x0B20F4..0x0B20FA */
                    if (col == 0u || col == maxc) { /* 0x0B20EE..0x0B2102 */
                        edge = 1;
                    }
                } else {
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | maxc; /* 0x0B20DC..0x0B20E2 */
                    if (col == maxc) {              /* 0x0B20E6 cmp.b $4(a1), d4 */
                        edge = 1;
                    }
                }
            }
            if (edge) {
                wr8(m, a1 + 2u, 0xFFu);             /* 0x0B2104 move.b #$ff, $2(a1) */
            } else {
                wr8(m, a1 + 2u, 0u);                /* 0x0B210C move.b #$0, $2(a1) */
            }
        } else {
            wr8(m, a1 + 2u, 0u);                    /* 0x0B210C move.b #$0, $2(a1) */
        }
    } else {
        wr8(m, a1 + 2u, 0u);                        /* 0x0B210C move.b #$0, $2(a1) */
    }

    if ((rd8(m, a1) & 0x10u) != 0u) {               /* 0x0B2112 btst.b #$4, (a1) */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x01u)); /* 0x0B2118 */
    } else if ((rd8(m, a1) & 0x20u) != 0u) {        /* 0x0B2124 btst.b #$5, (a1) */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x02u)); /* 0x0B212A */
    } else if ((rd8(m, a1) & 0x08u) != 0u) {        /* 0x0B2136 btst.b #$3, (a1) */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x04u)); /* 0x0B213C */
    }

    wr8(m, a1 + 0u, 0u);                            /* 0x0B2144 clr.b (a1) */
    wr8(m, a1 + 1u, 0u);                            /* 0x0B2146 clr.b $1(a1) */
    wr8(m, a1 + 2u, 0u);                            /* 0x0B214A clr.b $2(a1) */

    r->d[4] = rd32(m, r->a[7]);                     /* 0x0B214E movem.l (a7)+, d4 */
    r->a[7] += 4u;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 addi.w #$1, $41f7b2.l */
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u); /* 0x0B215A addi.l #$10, $41f768.l */
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B2164 rts */
    return 0;
}

int Pb_0B0374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];                          /* 0x0B0380 movea.l a4, a2 */
    uint16_t d0 = rd16(m, 0x0041F788u);             /* 0x0B0382 move.w $41f788.l, d0 */
    uint16_t d1 = (uint16_t)(d0 << 4);              /* 0x0B0388..0x0B038A */

    wr16(m, 0x0041F7CAu, 0u);                       /* 0x0B0374 clr.w $41f7ca.l */
    wr16(m, 0x0041F7CCu, 0u);                       /* 0x0B037A clr.w $41f7cc.l */
    a2 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x0B038C adda.w d1, a2 */
    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = set_word(r->d[0], d0);
    r->a[2] = a2;

    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {           /* 0x0B038E btst.b #$7, (a2) */
            if (rd8(m, a2 + 5u) < 0x0Cu) {          /* 0x0B0394 cmpi.b #$c, $5(a2) ; bcs $b03ec */
                break;
            }
            uint8_t t = rd8(m, a2 + 2u);
            if (t != 0x20u) {                       /* 0x0B039E cmpi.b #$20, $2(a2) */
                if (t == 0x23u || (t >= 0x25u && t < 0x30u)) { /* 0x0B03A6..0x0B03BC */
                    r->a[7] -= 12u;                 /* 0x0B03BE movem.l d0/a1-a2, -(a7) */
                    wr32(m, r->a[7] + 0u, r->d[0]);
                    wr32(m, r->a[7] + 4u, r->a[1]);
                    wr32(m, r->a[7] + 8u, a2);
                    r->a[1] = a2;                   /* 0x0B03C2 movea.l a2, a1 */
                    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x10u)); /* 0x0B03C4 bset.b #$4, (a1) */
                    push_long(m, r, 0x000B03CCu);   /* 0x0B03C8 bsr.w $b206c */
                    if (pb_0B206C(m, r) < 0) return -1;
                    wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B03CC */
                    r->d[0] = rd32(m, r->a[7] + 0u); /* 0x0B03D4 movem.l (a7)+, d0/a1-a2 */
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    a2 = rd32(m, r->a[7] + 8u);
                    r->a[7] += 12u;
                } else {
                    wr16(m, 0x0041F7CCu, (uint16_t)(rd16(m, 0x0041F7CCu) + 1u)); /* 0x0B03DA */
                }
            }
        }
        a2 -= 0x10u;                                /* 0x0B03E2 suba.l #$10, a2 */
        r->a[2] = a2;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B03E8 dbra d0, $b038e */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x0B03EC rts */
    return 0;
}
