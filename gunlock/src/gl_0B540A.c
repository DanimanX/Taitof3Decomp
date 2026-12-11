/* ROM 0x0B540A: reset serial ring cursors at A5-0x7E80/-0x7E7E, pulse control
 * bits on 0x4A0013 via Gl_0B5160, and queue startup packet 0xE0 + ROM[0xFFFFE]. */
#include "gl_auto.h"

/* 0x0B54F2: push a byte onto the 0x80-byte serial ring buffer at A5-0x7F02. */
static void sub_B54F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t idx;

    r->a[0] = a5 - 0x7F02u;                            /* 0x0B54F2 lea.l -$7f02(a5), a0 */
    idx = rd16(m, a5 - 0x7E80u);                       /* 0x0B54F6 move.w -$7e80(a5), d0 */
    r->d[0] = set_word(r->d[0], idx);
    wr8(m, r->a[0] + (int16_t)idx, rd8(m, sp + 4u));   /* 0x0B54FA move.b $4(a7), (a0, d0.w) */
    idx = (uint16_t)(idx + 1u);                        /* 0x0B5500 addq.w #$1, d0 */
    if (idx == 0x0080u)                                /* 0x0B5502 cmpi.w #$80, d0 */
        idx = 0u;                                      /* 0x0B5508 moveq #$0, d0 */
    if (idx == rd16(m, a5 - 0x7E7Eu)) {                /* 0x0B550A cmp.w -$7e7e(a5), d0 */
        r->d[0] = 0u;                                  /* 0x0B5510 moveq #$0, d0 */
    } else {
        wr16(m, a5 - 0x7E80u, idx);                    /* 0x0B5514 move.w d0, -$7e80(a5) */
        r->d[0] = 1u;                                  /* 0x0B5518 moveq #$1, d0 */
    }
    r->a[7] = sp + 4u;                                 /* 0x0B551A rts */
}

/* 0x0B551C: format a 32-bit unsigned value into decimal ASCII at out. */
static void sub_B551C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t saved_sp;
    uint32_t d7, a0, d5, d4;
    uint16_t d1w, d2w, d3w;

    push_long(m, r, r->a[6]);                          /* 0x0B551C link.w a6, #$0 */
    r->a[6] = r->a[7];
    push_movem(m, r, 0x01BEu);                         /* 0x0B5520 movem.l d1-d5/d7/a0, -(a7) */
    saved_sp = r->a[7];

    d7 = rd32(m, r->a[6] + 8u);                        /* 0x0B5524 move.l $8(a6), d7 */
    a0 = rd32(m, r->a[6] + 12u);                       /* 0x0B5528 movea.l $c(a6), a0 */
    d1w = rd16(m, r->a[6] + 16u);                      /* 0x0B552C move.w $10(a6), d1 */
    d2w = rd16(m, r->a[6] + 18u);                      /* 0x0B5530 move.w $12(a6), d2 */

    /* 0x0B5534 divu.w #$2710, d7 */
    {
        uint32_t q = d7 / 10000u;
        uint32_t rem = d7 % 10000u;
        if (q <= 0xFFFFu)
            d7 = (rem << 16) | q;
    }
    d5 = (uint16_t)d7;                                 /* 0x0B5538 clr.l d5 ; move.w d7, d5 */
    d7 >>= 16;                                         /* 0x0B553C clr.w d7 ; swap d7 */
    d3w = 8u;                                          /* 0x0B5540 moveq #$8, d3 */
    d4 = 0x3E8u;                                       /* 0x0B5542 move.l #$3e8, d4 */

    for (;;) {
        uint16_t div = (uint16_t)d4;                   /* 0x0B5548 divu.w d4, d5 */
        uint32_t q = d5 / div;
        uint32_t rem = d5 % div;
        if (q <= 0xFFFFu)
            d5 = (rem << 16) | q;
        if ((uint16_t)d5 > 0u || (int16_t)d3w <= 1)    /* 0x0B554A..0x0B5554 */
            break;
        d3w = (uint16_t)(d3w - 1u);                    /* 0x0B5556 subq.w #$1, d3 */
        if (d3w == 4u) {                               /* 0x0B5558 cmpi.w #$4, d3 */
            d4 = 0x3E8u;                               /* 0x0B555E */
            d5 = d7;                                   /* 0x0B5564 */
        } else {
            uint32_t dq = d4 / 10u;                    /* 0x0B5568 divu.w #$a, d4 */
            d4 = dq & 0xFFFFu;                         /* 0x0B556C andi.l #$ffff, d4 */
            d5 >>= 16;                                 /* 0x0B5572 clr.w d5 ; swap d5 */
        }
    }

    d2w = (uint16_t)(d2w - d3w);                       /* 0x0B5578 sub.w d3, d2 */
    while ((int16_t)d2w > 0) {                         /* 0x0B557A..0x0B5584 */
        wr8(m, a0++, (uint8_t)d1w);
        d2w = (uint16_t)(d2w - 1u);
    }

    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | ((uint16_t)d5 | 0x30u); /* 0x0B5586 ori.w #$30, d5 */
        wr8(m, a0++, (uint8_t)d5);                     /* 0x0B558A move.b d5, (a0)+ */
        if ((int16_t)d3w <= 1)                         /* 0x0B558C..0x0B5590 */
            break;
        d3w = (uint16_t)(d3w - 1u);                    /* 0x0B5592 subq.w #$1, d3 */
        if (d3w == 4u) {                               /* 0x0B5594 cmpi.w #$4, d3 */
            d4 = 0x3E8u;                               /* 0x0B559A */
            d5 = d7;                                   /* 0x0B55A0 */
        } else {
            uint32_t dq = d4 / 10u;                    /* 0x0B55A4 divu.w #$a, d4 */
            d4 = dq & 0xFFFFu;                         /* 0x0B55A8 andi.l #$ffff, d4 */
            d5 >>= 16;                                 /* 0x0B55AE clr.w d5 ; swap d5 */
        }
        {
            uint16_t div = (uint16_t)d4;               /* 0x0B55B2 divu.w d4, d5 */
            uint32_t q = d5 / div;
            uint32_t rem = d5 % div;
            if (q <= 0xFFFFu)
                d5 = (rem << 16) | q;
        }
    }

    wr8(m, a0++, 0u);                                  /* 0x0B55B6 move.b #$0, (a0)+ */

    /* 0x0B55BA movem.l (a7)+, d1-d5/d7/a0 */
    r->d[1] = rd32(m, saved_sp + 0u);
    r->d[2] = rd32(m, saved_sp + 4u);
    r->d[3] = rd32(m, saved_sp + 8u);
    r->d[4] = rd32(m, saved_sp + 12u);
    r->d[5] = rd32(m, saved_sp + 16u);
    r->d[7] = rd32(m, saved_sp + 20u);
    r->a[0] = rd32(m, saved_sp + 24u);
    r->a[7] = r->a[6];                                 /* 0x0B55BE unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x0B55C0 rts */
}

/* 0x0B5498: format value into 2*count BCD-digit bytes and queue packed BCD pairs. */
static void sub_B5498(const f3mem_t *m, f3regs_t *r)
{
    uint16_t count, d2w;
    uint32_t buf;

    push_long(m, r, r->a[6]);                          /* 0x0B5498 link.w a6, #$0 */
    r->a[6] = r->a[7];
    push_long(m, r, r->d[2]);                          /* 0x0B549C movem.l d2, -(a7) */

    count = rd16(m, r->a[6] + 12u);                    /* 0x0B54A0 move.w $c(a6), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(count << 1)); /* 0x0B54A4 asl.w #$1, d0 */
    push_word(m, r, (uint16_t)r->d[0]);                /* 0x0B54A6 move.w d0, -(a7) */
    push_word(m, r, 0x0030u);                          /* 0x0B54A8 move.w #$30, -(a7) */
    buf = r->a[5] - 0x7E7Cu;
    push_long(m, r, buf);                              /* 0x0B54AC pea.l -$7e7c(a5) */
    push_long(m, r, rd32(m, r->a[6] + 8u));            /* 0x0B54B0 move.l $8(a6), -(a7) */
    push_long(m, r, 0x000B54B8u);                      /* 0x0B54B4 bsr.w $b551c */
    sub_B551C(m, r);
    r->a[7] += 12u;                                    /* 0x0B54B8 lea.l $c(a7), a7 */

    r->a[0] = buf;                                     /* 0x0B54BC lea.l -$7e7c(a5), a0 */
    d2w = (uint16_t)(count - 1u);                      /* 0x0B54C0..0x0B54C4 */
    r->d[2] = set_word(r->d[2], d2w);

    for (;;) {
        uint8_t hi = (uint8_t)(rd8(m, r->a[0]++) - 0x30u); /* 0x0B54C6..0x0B54C8 */
        uint8_t lo = (uint8_t)(rd8(m, r->a[0]++) - 0x30u); /* 0x0B54CE..0x0B54D0 */
        uint8_t packed = (uint8_t)((hi << 4) | lo);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | packed;    /* 0x0B54CC..0x0B54D4 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | lo;
        push_long(m, r, r->a[0]);                      /* 0x0B54D6 movem.l a0, -(a7) */
        r->a[7] -= 2u;                                 /* 0x0B54DA move.b d0, -(a7) */
        wr8(m, r->a[7], packed);
        push_long(m, r, 0x000B54E0u);                  /* 0x0B54DC bsr.w $b54f2 */
        sub_B54F2(m, r);
        r->a[7] += 2u;                                 /* 0x0B54E0 addq.l #$2, a7 */
        r->a[0] = rd32(m, r->a[7]);                    /* 0x0B54E2 movem.l (a7)+, a0 */
        r->a[7] += 4u;
        if (d2w == 0u) {                               /* 0x0B54E6 dbra d2, $b54c6 */
            d2w = 0xFFFFu;
            r->d[2] = set_word(r->d[2], d2w);
            break;
        }
        d2w = (uint16_t)(d2w - 1u);
        r->d[2] = set_word(r->d[2], d2w);
    }

    r->d[2] = rd32(m, r->a[7]);                        /* 0x0B54EA movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] = r->a[6];                                 /* 0x0B54EE unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x0B54F0 rts */
}

int Gl_0B540A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    r->d[0] = 0u;                                      /* 0x0B540A moveq #$0, d0 */
    wr16(m, a5 - 0x7E80u, 0u);                         /* 0x0B540C move.w d0, -$7e80(a5) */
    wr16(m, a5 - 0x7E7Eu, 0u);                         /* 0x0B5410 move.w d0, -$7e7e(a5) */
    wr8(m, a5 - 0x7E82u, (uint8_t)(rd8(m, a5 - 0x7E82u) | 0x01u)); /* 0x0B5414 bset #0 */
    wr8(m, a5 - 0x7E82u, (uint8_t)(rd8(m, a5 - 0x7E82u) | 0x02u)); /* 0x0B541A bset #1 */

    push_word(m, r, 0x03FFu);                          /* 0x0B5420 move.w #$3ff, -(a7) */
    push_long(m, r, 0x000B5428u);                      /* 0x0B5424 bsr.w $b5160 */
    if (Gl_0B5160(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x0B5428 addq.l #$2, a7 */

    push_word(m, r, 0x03FEu);                          /* 0x0B542A move.w #$3fe, -(a7) */
    push_long(m, r, 0x000B5432u);                      /* 0x0B542E bsr.w $b5160 */
    if (Gl_0B5160(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x0B5432 addq.l #$2, a7 */

    r->a[7] -= 2u;                                     /* 0x0B5434 move.b #$e0, -(a7) */
    wr8(m, r->a[7], 0xE0u);
    push_long(m, r, 0x000B543Cu);                      /* 0x0B5438 bsr.w $b54f2 */
    sub_B54F2(m, r);
    r->a[7] += 2u;                                     /* 0x0B543C addq.l #$2, a7 */

    /* 0x0B543E move.w $ffffe.l, d0 ; 0x0B5444 ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x000FFFFEu);
    push_word(m, r, 1u);                               /* 0x0B5446 move.w #$1, -(a7) */
    push_long(m, r, r->d[0]);                          /* 0x0B544A move.l d0, -(a7) */
    push_long(m, r, 0x000B5450u);                      /* 0x0B544C bsr.w $b5498 */
    sub_B5498(m, r);
    r->a[7] += 6u;                                     /* 0x0B5450 addq.l #$6, a7 */

    r->a[7] -= 2u;                                     /* 0x0B5452 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000B545Au);                      /* 0x0B5456 bsr.w $b54f2 */
    sub_B54F2(m, r);
    r->a[7] += 2u;                                     /* 0x0B545A addq.l #$2, a7 */

    r->a[7] = sp + 4u;                                 /* 0x0B545C rts */
    return 0;
}
