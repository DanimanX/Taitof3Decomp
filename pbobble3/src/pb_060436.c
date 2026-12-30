/* ROM 0x060436: enqueue a 0xA0|arg0 command byte, 4-digit BCD arg1.w, and 0xFF terminator into the A5-0x8000 ring buffer. */
#include "pb_auto.h"

/* ROM 0x06077C: push byte at SP+4 into 128-byte ring buffer at A5-0x8000 (head A5-0x7F80, tail A5-0x7F7E); return 1 in D0 or 0 if full. */
static int sub_06077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;                     /* 0x06077C lea.l -$8000(a5), a0 */
    uint16_t d0w = rd16(m, a5 - 0x7F80u);           /* 0x060780 move.w -$7f80(a5), d0 */

    wr8(m, (uint32_t)((int32_t)a0 + (int32_t)(int16_t)d0w), rd8(m, r->a[7] + 4u)); /* 0x060784 move.b $4(a7), (a0, d0.w) */
    d0w = (uint16_t)(d0w + 1u);                     /* 0x06078A addq.w #$1, d0 */
    if (d0w == 0x0080u) {                           /* 0x06078C..0x060790 cmpi.w #$80, d0 ; bne.b $60794 */
        d0w = 0u;                                   /* 0x060792 moveq #$0, d0 */
    }
    if (d0w == rd16(m, a5 - 0x7F7Eu)) {             /* 0x060794..0x060798 cmp.w -$7f7e(a5), d0 ; bne.b $6079e */
        r->d[0] = 0u;                               /* 0x06079A moveq #$0, d0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0w);                 /* 0x06079E move.w d0, -$7f80(a5) */
        r->d[0] = 1u;                               /* 0x0607A2 moveq #$1, d0 */
    }
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0607A4 rts */
    return 0;
}

/* ROM 0x0607A6: format unsigned 32-bit 8(A6) into ASCII decimal at C(A6), padded to 12(A6) width with byte 10(A6). */
static int sub_0607A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 28u;
    uint32_t d7, a0, d4, d5;
    uint16_t d1w, d2w, d3w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x0607A6 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x0607AA movem.l d1-d5/d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->d[5]);
    wr32(m, save_sp + 20u, r->d[7]);
    wr32(m, save_sp + 24u, r->a[0]);

    d7 = rd32(m, a6_frame + 8u);                    /* 0x0607AE move.l $8(a6), d7 */
    a0 = rd32(m, a6_frame + 12u);                   /* 0x0607B2 movea.l $c(a6), a0 */
    d1w = rd16(m, a6_frame + 16u);                  /* 0x0607B6 move.w $10(a6), d1 */
    d2w = rd16(m, a6_frame + 18u);                  /* 0x0607BA move.w $12(a6), d2 */

    {
        uint32_t q = d7 / 10000u;                   /* 0x0607BE divu.w #$2710, d7 */
        uint32_t rem = d7 % 10000u;
        if (q < 0x10000u) {
            d7 = (rem << 16) | q;
        }
    }
    d5 = (uint16_t)d7;                              /* 0x0607C2..0x0607C4 clr.l d5 ; move.w d7, d5 */
    d7 = (d7 >> 16) & 0xFFFFu;                      /* 0x0607C6..0x0607C8 clr.w d7 ; swap d7 */
    d3w = 8u;                                       /* 0x0607CA moveq #$8, d3 */
    d4 = 1000u;                                     /* 0x0607CC move.l #$3e8, d4 */

    for (;;) {
        uint16_t divw = (uint16_t)d4;
        if (divw != 0u) {                           /* 0x0607D2 divu.w d4, d5 */
            uint32_t q = d5 / divw;
            uint32_t rem = d5 % divw;
            if (q < 0x10000u) {
                d5 = (rem << 16) | q;
            }
        }
        if ((uint16_t)d5 > 0u || (int16_t)d3w <= 1) { /* 0x0607D4..0x0607DE */
            break;
        }
        d3w = (uint16_t)(d3w - 1u);                 /* 0x0607E0 subq.w #$1, d3 */
        if (d3w == 4u) {                            /* 0x0607E2..0x0607E6 cmpi.w #$4, d3 ; bne.b $607f2 */
            d4 = 1000u;                             /* 0x0607E8 move.l #$3e8, d4 */
            d5 = d7;                                /* 0x0607EE move.l d7, d5 */
        } else {
            d4 = (d4 % 10u) << 16 | (d4 / 10u);     /* 0x0607F2 divu.w #$a, d4 */
            d4 &= 0xFFFFu;                          /* 0x0607F6 andi.l #$ffff, d4 */
            d5 = (d5 >> 16) & 0xFFFFu;              /* 0x0607FC..0x0607FE clr.w d5 ; swap d5 */
        }
    }

    d2w = (uint16_t)(d2w - d3w);                    /* 0x060802 sub.w d3, d2 */
    while ((int16_t)d2w > 0) {                      /* 0x060804..0x06080E */
        wr8(m, a0++, (uint8_t)d1w);                 /* 0x06080A move.b d1, (a0)+ */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x06080C subq.w #$1, d2 */
    }

    for (;;) {
        wr8(m, a0++, (uint8_t)((uint16_t)d5 | 0x0030u)); /* 0x060810..0x060814 ori.w #$30, d5 ; move.b d5, (a0)+ */
        if ((int16_t)d3w <= 1) {                    /* 0x060816..0x06081A */
            break;
        }
        d3w = (uint16_t)(d3w - 1u);                 /* 0x06081C subq.w #$1, d3 */
        if (d3w == 4u) {                            /* 0x06081E..0x060822 */
            d4 = 1000u;                             /* 0x060824 move.l #$3e8, d4 */
            d5 = d7;                                /* 0x06082A move.l d7, d5 */
        } else {
            d4 = (d4 % 10u) << 16 | (d4 / 10u);     /* 0x06082E divu.w #$a, d4 */
            d4 &= 0xFFFFu;                          /* 0x060832 andi.l #$ffff, d4 */
            d5 = (d5 >> 16) & 0xFFFFu;              /* 0x060838..0x06083A clr.w d5 ; swap d5 */
        }
        {
            uint16_t divw = (uint16_t)d4;
            if (divw != 0u) {                       /* 0x06083C divu.w d4, d5 */
                uint32_t q = d5 / divw;
                uint32_t rem = d5 % divw;
                if (q < 0x10000u) {
                    d5 = (rem << 16) | q;
                }
            }
        }
    }

    wr8(m, a0++, 0u);                               /* 0x060840 move.b #$0, (a0)+ */

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x060844 movem.l (a7)+, d1-d5/d7/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->d[5] = rd32(m, save_sp + 16u);
    r->d[7] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x060848 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x06084A rts */
    return 0;
}

/* ROM 0x060722: convert long 8(A6) to 2*C(A6) decimal digits and enqueue C(A6) packed BCD bytes via sub_06077C. */
static int sub_060722(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 4u;
    uint16_t cnt;
    uint16_t d2w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);                     /* 0x060722 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x060726 movem.l d2, -(a7) */
    wr32(m, save_sp, r->d[2]);

    cnt = rd16(m, a6_frame + 12u);                  /* 0x06072A move.w $c(a6), d0 */
    push_word(m, r, (uint16_t)(cnt << 1));          /* 0x06072E..0x060730 asl.w #$1, d0 ; move.w d0, -(a7) */
    push_word(m, r, 0x0030u);                       /* 0x060732 move.w #$30, -(a7) */
    push_long(m, r, a5 - 0x7F7Cu);                  /* 0x060736 pea.l -$7f7c(a5) */
    push_long(m, r, rd32(m, a6_frame + 8u));        /* 0x06073A move.l $8(a6), -(a7) */
    push_long(m, r, 0x00060742u);                   /* 0x06073E bsr.w $607a6 */
    sub_0607A6(m, r);
    r->a[7] += 12u;                                 /* 0x060742 lea.l $c(a7), a7 */

    a0 = a5 - 0x7F7Cu;                              /* 0x060746 lea.l -$7f7c(a5), a0 */
    d2w = (uint16_t)(cnt - 1u);                     /* 0x06074A..0x06074E move.w $c(a6), d2 ; subq.w #$1, d2 */
    do {
        uint8_t hi = (uint8_t)((uint8_t)(rd8(m, a0++) - 0x30u) << 4); /* 0x060750..0x060756 */
        uint8_t lo = (uint8_t)(rd8(m, a0++) - 0x30u); /* 0x060758..0x06075A */
        uint8_t bcd = hi | lo;                      /* 0x06075E or.b d1, d0 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | lo;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | bcd;
        push_long(m, r, a0);                        /* 0x060760 movem.l a0, -(a7) */
        r->a[7] -= 2u;                              /* 0x060764 move.b d0, -(a7) */
        wr8(m, r->a[7], bcd);
        push_long(m, r, 0x0006076Au);               /* 0x060766 bsr.w $6077c */
        sub_06077C(m, r);
        r->a[7] += 2u;                              /* 0x06076A addq.l #$2, a7 */
        a0 = rd32(m, r->a[7]);                      /* 0x06076C movem.l (a7)+, a0 */
        r->a[7] += 4u;
    } while (d2w-- != 0u);                          /* 0x060770 dbra d2, $60750 */

    r->a[0] = a0;
    r->d[2] = rd32(m, save_sp);                     /* 0x060774 movem.l (a7)+, d2 */
    r->a[6] = rd32(m, a6_frame);                    /* 0x060778 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x06077A rts */
    return 0;
}

int Pb_060436(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint8_t cmd;
    int32_t val;

    wr32(m, a6_frame, r->a[6]);                     /* 0x060436 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = a6_frame;

    cmd = rd8(m, a6_frame + 8u) | 0xA0u;            /* 0x06043A..0x06043E move.b $8(a6), d0 ; ori.b #$a0, d0 */
    r->a[7] -= 2u;                                  /* 0x060442 move.b d0, -(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x00060448u);                   /* 0x060444 bsr.w $6077c */
    sub_06077C(m, r);
    r->a[7] += 2u;                                  /* 0x060448 addq.l #$2, a7 */

    val = (int32_t)(int16_t)rd16(m, a6_frame + 10u); /* 0x06044A..0x06044E move.w $a(a6), d0 ; ext.l d0 */
    push_word(m, r, 2u);                            /* 0x060450 move.w #$2, -(a7) */
    push_long(m, r, (uint32_t)val);                 /* 0x060454 move.l d0, -(a7) */
    push_long(m, r, 0x0006045Au);                   /* 0x060456 bsr.w $60722 */
    sub_060722(m, r);
    r->a[7] += 6u;                                  /* 0x06045A addq.l #$6, a7 */

    r->a[7] -= 2u;                                  /* 0x06045C move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00060464u);                   /* 0x060460 bsr.w $6077c */
    sub_06077C(m, r);
    r->a[7] += 2u;                                  /* 0x060464 addq.l #$2, a7 */

    r->a[6] = rd32(m, a6_frame);                    /* 0x060466 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x060468 rts */
    return 0;
}
