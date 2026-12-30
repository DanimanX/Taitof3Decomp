/* ROM 0x0959CE: draw mode-select cursor (and arrows when D0.w == 0) via 0x09499C. */
#include "pb_auto.h"

static void fn_09499C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint16_t d0, d1;

    push_long(m, r, r->a[6]);                       /* 0x09499C link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    r->a[7] -= 8u;                                  /* 0x0949A0 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    d0 = (uint16_t)(rd16(m, a6 + 0x0Cu) - rd16(m, a5 + 0x3040u)); /* 0x0949A4..0x0949A8 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(rd16(m, a6 + 0x0Eu) - rd16(m, a5 + 0x3044u)); /* 0x0949AC..0x0949B0 */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, rd16(m, a6 + 0x12u));           /* 0x0949B4 move.w $12(a6), -(a7) */
    push_word(m, r, rd16(m, a6 + 0x14u));           /* 0x0949B8 move.w $14(a6), -(a7) */
    push_word(m, r, d1);                            /* 0x0949BC move.w d1, -(a7) */
    push_word(m, r, d0);                            /* 0x0949BE move.w d0, -(a7) */
    push_word(m, r, rd16(m, a6 + 0x10u));           /* 0x0949C0 move.w $10(a6), -(a7) */
    push_long(m, r, rd32(m, a6 + 8u));              /* 0x0949C4 move.l $8(a6), -(a7) */
    push_long(m, r, 0x000949CEu);                   /* 0x0949C8 jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                               /* 0x0949CE lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0949D2 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] = a6;                                   /* 0x0949D6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                  /* 0x0949D8 rts */
}

int Pb_0959CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1, d2, d3;
    uint32_t prod;

    r->a[0] = 0x00095A91u;                          /* 0x0959CE lea.l $95a91(pc), a0 */
    if (rd8(m, a5 - 0x0696u) != 0u) {               /* 0x0959D2..0x0959D6 tst.b -$696(a5) ; beq.b $959dc */
        r->a[0] = 0x00095A8Eu;                      /* 0x0959D8 lea.l $95a8e(pc), a0 */
    }

    r->a[1] = 0x00095A94u;                          /* 0x0959DC lea.l $95a94(pc), a1 */
    if (d0 != 0u) {                                 /* 0x0959E0..0x0959E2 tst.w d0 ; beq.b $959ee */
        d1 = rd16(m, a5 - 0x0622u) & 4u;            /* 0x0959E4..0x0959E8 */
        r->d[1] = set_word(r->d[1], d1);
        r->a[1] += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0959EC adda.w d1, a1 */
    }

    r->a[2] = 0x00095A9Cu;                          /* 0x0959EE lea.l $95a9c(pc), a2 */
    d1 = rd16(m, a5 - 0x0622u) & 4u;                /* 0x0959F2..0x0959F6 */
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] += (uint32_t)(int32_t)(int16_t)d1;      /* 0x0959FA adda.w d1, a2 */

    d1 = rd16(m, a5 + 0x3038u);                     /* 0x0959FC move.w $3038(a5), d1 */
    d3 = d1;                                        /* 0x095A00 move.w d1, d3 */
    r->d[3] = set_word(r->d[3], d3);
    prod = (uint32_t)d1 * (uint32_t)rd16(m, a5 + 0x3034u); /* 0x095A02 mulu.w $3034(a5), d1 */
    d1 = (uint16_t)((uint16_t)prod + rd16(m, a5 + 0x3030u)); /* 0x095A06 add.w $3030(a5), d1 */
    r->d[1] = (prod & 0xFFFF0000u) | d1;
    d2 = rd16(m, a5 + 0x3032u);                     /* 0x095A0A move.w $3032(a5), d2 */
    d1 = (uint16_t)(d1 - 4u);                       /* 0x095A0E subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], d1);
    d2 = (uint16_t)(d2 - 0x18u);                    /* 0x095A10 subi.w #$18, d2 */
    r->d[2] = set_word(r->d[2], d2);

    if (d0 == 0u || (rd8(m, a5 - 0x0621u) & 1u) == 0u) { /* 0x095A14..0x095A1E */
        push_word(m, r, 0x01A2u);                   /* 0x095A20 move.w #$1a2, -(a7) */
        push_word(m, r, 0u);                        /* 0x095A24 move.w #$0, -(a7) */
        push_word(m, r, 0u);                        /* 0x095A28 move.w #$0, -(a7) */
        push_word(m, r, d2);                        /* 0x095A2C move.w d2, -(a7) */
        push_word(m, r, d1);                        /* 0x095A2E move.w d1, -(a7) */
        push_long(m, r, rd32(m, r->a[1]));          /* 0x095A30 move.l (a1), -(a7) */
        push_long(m, r, 0x00095A36u);               /* 0x095A32 bsr.w $9499c */
        fn_09499C(m, r);
        r->a[7] += 0x0Eu;                           /* 0x095A36 lea.l $e(a7), a7 */
    }

    if (d0 == 0u) {                                 /* 0x095A3A..0x095A3C tst.w d0 ; bne.b $95a8c */
        /* 0x095A3E..0x095A88 (no capture reaches it yet, not counted) */
        d1 = (uint16_t)(d1 - 8u);
        r->d[1] = set_word(r->d[1], d1);
        d2 = (uint16_t)(d2 + 0x40u);
        r->d[2] = set_word(r->d[2], d2);

        if ((rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d3) & 2u) != 0u) {
            push_word(m, r, 0x01A2u);
            push_word(m, r, 1u);
            push_word(m, r, 0u);
            push_word(m, r, d2);
            push_word(m, r, d1);
            push_long(m, r, rd32(m, r->a[2]));
            push_long(m, r, 0x00095A62u);
            fn_09499C(m, r);
            r->a[7] += 0x0Eu;
        }

        d1 = (uint16_t)(d1 + 0x60u);
        r->d[1] = set_word(r->d[1], d1);
        if ((rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d3) & 1u) != 0u) {
            push_word(m, r, 0x01A2u);
            push_word(m, r, 0u);
            push_word(m, r, 0u);
            push_word(m, r, d2);
            push_word(m, r, d1);
            push_long(m, r, rd32(m, r->a[2]));
            push_long(m, r, 0x00095A88u);
            fn_09499C(m, r);
            r->a[7] += 0x0Eu;
        }
    }

    r->a[7] += 4u;                                  /* 0x095A8C rts */
    return 0;
}
