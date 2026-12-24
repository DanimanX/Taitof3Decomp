/* ROM 0x09769E: initialize serial ring buffer indices A5+0x30B0/30B2, bit-bang serial reset 0x3FF/0x3FE to 0x4A0013, and enqueue ROM version word 0x1FFFFE. */
#include "kk_auto.h"

/* ROM 0x09772C: format 8(a6) as (2*C(a6)) ASCII digits in A5+0x30B4 and push packed BCD bytes via 0x097786. */
static void sKk_09772C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w;

    push_long(m, r, r->a[6]);                                      /* 0x09772C link.w a6, #$0 */
    r->a[6] = r->a[7];
    push_long(m, r, r->d[2]);                                      /* 0x097730 movem.l d2, -(a7) */

    d0w = (uint16_t)(rd16(m, r->a[6] + 0x0Cu) << 1);               /* 0x097734..0x097738 move.w $c(a6), d0 ; asl.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);                                          /* 0x09773A move.w d0, -(a7) */
    push_word(m, r, 0x0030u);                                      /* 0x09773C move.w #$30, -(a7) */
    push_long(m, r, r->a[5] + 0x30B4u);                            /* 0x097740 pea.l $30b4(a5) */
    push_long(m, r, rd32(m, r->a[6] + 8u));                        /* 0x097744 move.l $8(a6), -(a7) */
    push_long(m, r, 0x0009774Cu);                                  /* 0x097748 bsr.w $977b0 */
    Kk_0977B0(m, r);
    r->a[7] += 12u;                                                /* 0x09774C lea.l $c(a7), a7 */

    r->a[0] = r->a[5] + 0x30B4u;                                   /* 0x097750 lea.l $30b4(a5), a0 */
    d2w = (uint16_t)(rd16(m, r->a[6] + 0x0Cu) - 1u);               /* 0x097754..0x097758 move.w $c(a6), d2 ; subq.w #$1, d2 */
    for (;;) {
        uint8_t d0b = (uint8_t)((uint8_t)(rd8(m, r->a[0]++) - 0x30u) << 4); /* 0x09775A..0x097760 */
        uint8_t d1b = (uint8_t)(rd8(m, r->a[0]++) - 0x30u);        /* 0x097762..0x097764 */
        d0b |= d1b;                                                /* 0x097768 or.b d1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        push_long(m, r, r->a[0]);                                  /* 0x09776A movem.l a0, -(a7) */
        r->a[7] -= 2u;                                             /* 0x09776E move.b d0, -(a7) */
        wr8(m, r->a[7], d0b);
        push_long(m, r, 0x00097774u);                              /* 0x097770 bsr.w $97786 */
        Kk_097786(m, r);
        r->a[7] += 2u;                                             /* 0x097774 addq.l #$2, a7 */
        r->a[0] = rd32(m, r->a[7]);                                /* 0x097776 movem.l (a7)+, a0 */
        r->a[7] += 4u;
        d2w = (uint16_t)(d2w - 1u);                                /* 0x09777A dbra d2, $9775a */
        if (d2w == 0xFFFFu) {
            r->d[2] = set_word(r->d[2], d2w);
            break;
        }
    }

    r->d[2] = rd32(m, r->a[7]);                                    /* 0x09777E movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] = r->a[6];                                             /* 0x097782 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x097784 rts */
}

int Kk_09769E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0l;

    wr16(m, a5 + 0x30B0u, 0u);                                     /* 0x09769E..0x0976A0 moveq #$0, d0 ; move.w d0, $30b0(a5) */
    wr16(m, a5 + 0x30B2u, 0u);                                     /* 0x0976A4 move.w d0, $30b2(a5) */
    wr8(m, a5 + 0x30AEu, (uint8_t)(rd8(m, a5 + 0x30AEu) | 0x03u)); /* 0x0976A8..0x0976AE bset.b #$0, $30ae(a5) ; bset.b #$1, $30ae(a5) */

    push_word(m, r, 0x03FFu);                                      /* 0x0976B4 move.w #$3ff, -(a7) */
    push_long(m, r, 0x000976BCu);                                  /* 0x0976B8 bsr.w $97418 */
    Kk_097418(m, r);
    r->a[7] += 2u;                                                 /* 0x0976BC addq.l #$2, a7 */

    push_word(m, r, 0x03FEu);                                      /* 0x0976BE move.w #$3fe, -(a7) */
    push_long(m, r, 0x000976C6u);                                  /* 0x0976C2 bsr.w $97418 */
    Kk_097418(m, r);
    r->a[7] += 2u;                                                 /* 0x0976C6 addq.l #$2, a7 */

    r->a[7] -= 2u;                                                 /* 0x0976C8 move.b #$e0, -(a7) */
    wr8(m, r->a[7], 0xE0u);
    push_long(m, r, 0x000976D0u);                                  /* 0x0976CC bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x0976D0 addq.l #$2, a7 */

    d0l = (uint32_t)(int32_t)(int16_t)rd16(m, 0x001FFFFEu);        /* 0x0976D2..0x0976D8 move.w $1ffffe.l, d0 ; ext.l d0 */
    r->d[0] = d0l;
    push_word(m, r, 0x0001u);                                      /* 0x0976DA move.w #$1, -(a7) */
    push_long(m, r, d0l);                                          /* 0x0976DE move.l d0, -(a7) */
    push_long(m, r, 0x000976E4u);                                  /* 0x0976E0 bsr.w $9772c */
    sKk_09772C(m, r);
    r->a[7] += 6u;                                                 /* 0x0976E4 addq.l #$6, a7 */

    r->a[7] -= 2u;                                                 /* 0x0976E6 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000976EEu);                                  /* 0x0976EA bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x0976EE addq.l #$2, a7 */

    r->a[7] += 4u;                                                 /* 0x0976F0 rts */
    return 0;
}
