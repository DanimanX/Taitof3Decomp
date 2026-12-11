/* ROM 0x0685DC: for 6 child slots at A4+0x80 (stride 0x20), find nearest player via 0x03A8F0 and compute aim angle via 0x00AFA4. */
#include "gl_auto.h"

/* ROM 0x03A8F0: pick nearest active player slot (A5-0x34EC or A5-0x33EC) to (D0,D1) using 0x00B7B6. */
static int sGl_03A8F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d4b = rd8(m, a5 - 0x34EEu);            /* 0x03A8F0 move.b -$34ee(a5), d4 */

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {           /* 0x03A8F4..0x03A8FA */
        /* 0x03A92A..0x03A92E (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((d4b & 1u) == 0u) {                        /* 0x03A8FC..0x03A900 */
        /* 0x03A930..0x03A934 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, r->d[1]);                      /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);               /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                  /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]); /* 0x03A912 move.w d1, d4 */
    r->d[0] = rd32(m, r->a[7]);                    /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[2] = rd32(m, a5 - 0x33E4u);               /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                  /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;

    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {  /* 0x03A924..0x03A926 cmp.w d4, d1 ; bls $3a930 */
        /* 0x03A930..0x03A934 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]); /* 0x03A928 move.w d4, d1 */
    r->a[1] = a5 - 0x34ECu;                        /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[7] += 4u;                                 /* 0x03A92E rts */
    return 0;
}

int Gl_0685DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x0080u;               /* 0x0685DC lea.l $80(a4), a3 */
    uint16_t d7 = 5u;                              /* 0x0685E0 move.w #$5, d7 */

    for (;;) {
        uint32_t a1;
        uint16_t ang;

        wr16(m, a3 + 4u, 0u);                      /* 0x0685E4 clr.w $4(a3) */
        r->d[0] = rd32(m, a3 + 0x0Cu);             /* 0x0685E8 move.l $c(a3), d0 */
        r->d[1] = rd32(m, a3 + 0x10u);             /* 0x0685EC move.l $10(a3), d1 */
        push_long(m, r, 0x000685F6u);              /* 0x0685F0 jsr $3a8f0.l */
        if (sGl_03A8F0(m, r) < 0)
            return -1;

        a1 = r->a[1];
        wr32(m, a3 + 8u, a1);                      /* 0x0685F6 move.l a1, $8(a3) */
        r->d[0] = rd32(m, a3 + 0x0Cu);             /* 0x0685FA move.l $c(a3), d0 */
        r->d[1] = rd32(m, a3 + 0x10u);             /* 0x0685FE move.l $10(a3), d1 */
        r->d[2] = rd32(m, a1 + 8u);                /* 0x068602 move.l $8(a1), d2 */
        r->d[3] = rd32(m, a1 + 0x0Cu);             /* 0x068606 move.l $c(a1), d3 */
        push_long(m, r, 0x00068610u);              /* 0x06860A jsr $afa4.l */
        if (Gl_00AFA4(m, r) < 0)
            return -1;

        ang = (uint16_t)(r->d[0] << 8);            /* 0x068610 lsl.w #$8, d0 */
        r->d[0] = set_word(r->d[0], ang);
        wr16(m, a3 + 2u, ang);                     /* 0x068612 move.w d0, $2(a3) */
        wr16(m, a3 + 6u, ang);                     /* 0x068616 move.w d0, $6(a3) */
        a3 += 0x20u;                               /* 0x06861A adda.w #$20, a3 */
        if (d7-- == 0u) {                          /* 0x06861E dbra d7, $685e4 */
            d7 = 0xFFFFu;
            break;
        }
    }

    r->a[3] = a3;
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                                 /* 0x068622 rts */
    return 0;
}
