/* ROM 0x0974B4: enqueue sound/display command byte (0xB0 | arg0), 4-digit BCD word arg1, and 0xFF terminator into A5+0x302E ring buffer. */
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

int Kk_0974B4(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b;
    uint32_t d0l;

    push_long(m, r, r->a[6]);                                      /* 0x0974B4 link.w a6, #$0 */
    r->a[6] = r->a[7];

    d0b = (uint8_t)(rd8(m, r->a[6] + 8u) | 0xB0u);                 /* 0x0974B8..0x0974BC move.b $8(a6), d0 ; ori.b #$b0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] -= 2u;                                                 /* 0x0974C0 move.b d0, -(a7) */
    wr8(m, r->a[7], d0b);
    push_long(m, r, 0x000974C6u);                                  /* 0x0974C2 bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x0974C6 addq.l #$2, a7 */

    d0l = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 0x0Au);    /* 0x0974C8..0x0974CC move.w $a(a6), d0 ; ext.l d0 */
    r->d[0] = d0l;
    push_word(m, r, 0x0002u);                                      /* 0x0974CE move.w #$2, -(a7) */
    push_long(m, r, d0l);                                          /* 0x0974D2 move.l d0, -(a7) */
    push_long(m, r, 0x000974D8u);                                  /* 0x0974D4 bsr.w $9772c */
    sKk_09772C(m, r);
    r->a[7] += 6u;                                                 /* 0x0974D8 addq.l #$6, a7 */

    r->a[7] -= 2u;                                                 /* 0x0974DA move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000974E2u);                                  /* 0x0974DE bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x0974E2 addq.l #$2, a7 */

    r->a[7] = r->a[6];                                             /* 0x0974E4 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x0974E6 rts */
    return 0;
}
