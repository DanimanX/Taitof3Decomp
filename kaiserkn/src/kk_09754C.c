/* ROM 0x09754C: enqueue command byte (0xC8 | arg0), 3 low bytes of words at *arg1, two 0x00 bytes, 4-digit BCD word arg2, and 0xFF terminator into A5+0x302E ring buffer. */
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

static void push_ring_byte(const f3mem_t *m, f3regs_t *r, uint8_t b, uint32_t ret_pc)
{
    r->a[7] -= 2u;                                                 /* move.b d0, -(a7) */
    wr8(m, r->a[7], b);
    push_long(m, r, ret_pc);                                       /* bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* addq.l #$2, a7 */
}

int Kk_09754C(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b;
    uint16_t w;
    uint32_t a0;
    uint32_t d0l;

    push_long(m, r, r->a[6]);                                      /* 0x09754C link.w a6, #$0 */
    r->a[6] = r->a[7];

    d0b = (uint8_t)(rd8(m, r->a[6] + 8u) | 0xC8u);                 /* 0x097550..0x097554 move.b $8(a6), d0 ; ori.b #$c8, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    push_ring_byte(m, r, d0b, 0x0009755Eu);                        /* 0x097558..0x09755E */

    a0 = rd32(m, r->a[6] + 0x0Au);                                 /* 0x097560 movea.l $a(a6), a0 */
    w = rd16(m, a0);                                               /* 0x097564 move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], w);
    push_ring_byte(m, r, (uint8_t)w, 0x0009756Cu);                 /* 0x097566..0x09756C */

    a0 = rd32(m, r->a[6] + 0x0Au);                                 /* 0x09756E movea.l $a(a6), a0 */
    w = rd16(m, a0 + 2u);                                          /* 0x097572 move.w $2(a0), d0 */
    r->d[0] = set_word(r->d[0], w);
    push_ring_byte(m, r, (uint8_t)w, 0x0009757Cu);                 /* 0x097576..0x09757C */

    a0 = rd32(m, r->a[6] + 0x0Au);                                 /* 0x09757E movea.l $a(a6), a0 */
    w = rd16(m, a0 + 4u);                                          /* 0x097582 move.w $4(a0), d0 */
    r->d[0] = set_word(r->d[0], w);
    push_ring_byte(m, r, (uint8_t)w, 0x0009758Cu);                 /* 0x097586..0x09758C */

    r->d[0] &= 0xFFFFFF00u;                                        /* 0x09758E clr.b d0 */
    push_ring_byte(m, r, 0u, 0x00097596u);                         /* 0x097590..0x097596 */

    r->d[0] &= 0xFFFFFF00u;                                        /* 0x097598 clr.b d0 */
    push_ring_byte(m, r, 0u, 0x000975A0u);                         /* 0x09759A..0x0975A0 */

    d0l = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 0x0Eu);    /* 0x0975A2..0x0975A6 move.w $e(a6), d0 ; ext.l d0 */
    r->d[0] = d0l;
    push_word(m, r, 0x0002u);                                      /* 0x0975A8 move.w #$2, -(a7) */
    push_long(m, r, d0l);                                          /* 0x0975AC move.l d0, -(a7) */
    push_long(m, r, 0x000975B2u);                                  /* 0x0975AE bsr.w $9772c */
    sKk_09772C(m, r);
    r->a[7] += 6u;                                                 /* 0x0975B2 addq.l #$6, a7 */

    push_ring_byte(m, r, 0xFFu, 0x000975BCu);                      /* 0x0975B4..0x0975BC */

    r->a[7] = r->a[6];                                             /* 0x0975BE unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x0975C0 rts */
    return 0;
}
