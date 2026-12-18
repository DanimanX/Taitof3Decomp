/* ROM 0x09754C: enqueue command byte (0xC8 | arg0), 3 low bytes of words at *arg1, two 0x00 bytes, 4-digit BCD word arg2, and 0xFF terminator into A5+0x302E ring buffer. */
#include "kk_auto.h"

/* ROM 0x097786: push one byte from SP+4 into the 128-byte ring buffer at A5+0x302E; return 1 in D0 or 0 if full. */
static void sKk_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 + 0x30B0u);                          /* 0x09778A move.w $30b0(a5), d0 */

    r->a[0] = a5 + 0x302Eu;                                        /* 0x097786 lea.l $302e(a5), a0 */
    wr8(m, r->a[0] + (int32_t)(int16_t)d0w, rd8(m, r->a[7] + 4u)); /* 0x09778E move.b $4(a7), (a0, d0.w) */
    d0w = (uint16_t)(d0w + 1u);                                    /* 0x097794 addq.w #$1, d0 */
    if (d0w == 0x0080u) {                                          /* 0x097796..0x09779A cmpi.w #$80, d0 ; bne.b $9779e */
        r->d[0] = 0u;                                              /* 0x09779C moveq #$0, d0 */
        d0w = 0u;
    } else {
        r->d[0] = set_word(r->d[0], d0w);
    }
    if (d0w == rd16(m, a5 + 0x30B2u)) {                            /* 0x09779E..0x0977A2 cmp.w $30b2(a5), d0 ; bne.b $977a8 */
        r->d[0] = 0u;                                              /* 0x0977A4 moveq #$0, d0 */
    } else {
        wr16(m, a5 + 0x30B0u, d0w);                                /* 0x0977A8 move.w d0, $30b0(a5) */
        r->d[0] = 1u;                                              /* 0x0977AC moveq #$1, d0 */
    }
    r->a[7] += 4u;                                                 /* 0x0977AE rts */
}

/* ROM 0x0977B0: format 32-bit unsigned value at 8(a6) as zero/char-padded ASCII into C(a6), pad 10(a6), width 12(a6). */
static void sKk_0977B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1, d2, d3, d4, d5, d7, a0;

    push_long(m, r, r->a[6]);                                      /* 0x0977B0 link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 28u;                                                /* 0x0977B4 movem.l d1-d5/d7/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->d[5]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    d7 = rd32(m, r->a[6] + 8u);                                    /* 0x0977B8 move.l $8(a6), d7 */
    a0 = rd32(m, r->a[6] + 0x0Cu);                                 /* 0x0977BC movea.l $c(a6), a0 */
    d1 = set_word(r->d[1], rd16(m, r->a[6] + 0x10u));              /* 0x0977C0 move.w $10(a6), d1 */
    d2 = set_word(r->d[2], rd16(m, r->a[6] + 0x12u));              /* 0x0977C4 move.w $12(a6), d2 */
    {
        uint32_t q = d7 / 0x2710u;                                 /* 0x0977C8 divu.w #$2710, d7 */
        uint32_t rem = d7 % 0x2710u;
        if (q <= 0xFFFFu) {
            d7 = (rem << 16) | q;
        }
    }
    d5 = (uint16_t)d7;                                             /* 0x0977CC..0x0977CE clr.l d5 ; move.w d7, d5 */
    d7 = (d7 >> 16);                                               /* 0x0977D0..0x0977D2 clr.w d7 ; swap d7 */
    d3 = 8u;                                                       /* 0x0977D4 moveq #$8, d3 */
    d4 = 0x000003E8u;                                              /* 0x0977D6 move.l #$3e8, d4 */

    for (;;) {
        uint16_t div4 = (uint16_t)d4;                              /* 0x0977DC divu.w d4, d5 */
        uint32_t q = d5 / div4;
        uint32_t rem = d5 % div4;
        if (q <= 0xFFFFu) {
            d5 = (rem << 16) | q;
        }
        if ((uint16_t)d5 > 0u || (int16_t)(uint16_t)d3 <= 1) {     /* 0x0977DE..0x0977E8 */
            break;
        }
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));          /* 0x0977EA subq.w #$1, d3 */
        if ((uint16_t)d3 == 4u) {                                  /* 0x0977EC..0x0977F0 */
            d4 = 0x000003E8u;                                      /* 0x0977F2 move.l #$3e8, d4 */
            d5 = d7;                                               /* 0x0977F8 move.l d7, d5 */
        } else {
            uint32_t q4 = d4 / 10u;                                /* 0x0977FC divu.w #$a, d4 */
            uint32_t rem4 = d4 % 10u;
            if (q4 <= 0xFFFFu) {
                d4 = (rem4 << 16) | q4;
            }
            d4 &= 0x0000FFFFu;                                     /* 0x097800 andi.l #$ffff, d4 */
            d5 = (d5 >> 16);                                       /* 0x097806..0x097808 clr.w d5 ; swap d5 */
        }
    }

    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d3));    /* 0x09780C sub.w d3, d2 */
    while ((int16_t)(uint16_t)d2 > 0) {                            /* 0x09780E..0x097812 */
        wr8(m, a0++, (uint8_t)d1);                                 /* 0x097814 move.b d1, (a0)+ */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));          /* 0x097816 subq.w #$1, d2 */
    }

    for (;;) {
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 | 0x0030u));     /* 0x09781A ori.w #$30, d5 */
        wr8(m, a0++, (uint8_t)d5);                                 /* 0x09781E move.b d5, (a0)+ */
        if ((int16_t)(uint16_t)d3 <= 1) {                          /* 0x097820..0x097824 */
            break;
        }
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));          /* 0x097826 subq.w #$1, d3 */
        if ((uint16_t)d3 == 4u) {                                  /* 0x097828..0x09782C */
            d4 = 0x000003E8u;                                      /* 0x09782E move.l #$3e8, d4 */
            d5 = d7;                                               /* 0x097834 move.l d7, d5 */
        } else {
            uint32_t q4 = d4 / 10u;                                /* 0x097838 divu.w #$a, d4 */
            uint32_t rem4 = d4 % 10u;
            if (q4 <= 0xFFFFu) {
                d4 = (rem4 << 16) | q4;
            }
            d4 &= 0x0000FFFFu;                                     /* 0x09783C andi.l #$ffff, d4 */
            d5 = (d5 >> 16);                                       /* 0x097842..0x097844 clr.w d5 ; swap d5 */
        }
        {
            uint16_t div4 = (uint16_t)d4;                          /* 0x097846 divu.w d4, d5 */
            uint32_t q = d5 / div4;
            uint32_t rem = d5 % div4;
            if (q <= 0xFFFFu) {
                d5 = (rem << 16) | q;
            }
        }
    }

    wr8(m, a0++, 0u);                                              /* 0x09784A move.b #$0, (a0)+ */
    r->d[1] = rd32(m, r->a[7] + 0u);                               /* 0x09784E movem.l (a7)+, d1-d5/d7/a0 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->d[5] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] = r->a[6];                                             /* 0x097852 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x097854 rts */
}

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
    sKk_0977B0(m, r);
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
        sKk_097786(m, r);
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
    sKk_097786(m, r);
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
