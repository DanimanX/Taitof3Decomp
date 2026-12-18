/* ROM 0x09744C: enqueue sound serial command (arg0 | 0xA0), 4-digit BCD value arg1 via 0x09772C, and 0xFF terminator via 0x097786. */
#include "kk_auto.h"

/* ROM 0x097786: enqueue byte at SP+4 into A5+0x302E ring buffer (write index A5+0x30B0, read index A5+0x30B2). */
static int sKk_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x302Eu;                                    /* 0x097786 lea.l $302e(a5),a0 */
    uint16_t d0w = rd16(m, a5 + 0x30B0u);                          /* 0x09778A move.w $30b0(a5),d0 */

    wr8(m, a0 + (int16_t)d0w, rd8(m, r->a[7] + 4u));               /* 0x09778E move.b $4(a7),(a0,d0.w) */
    d0w = (uint16_t)(d0w + 1u);                                    /* 0x097794 addq.w #$1,d0 */
    if (d0w == 0x0080u) {                                          /* 0x097796..0x09779A cmpi.w #$80,d0 ; bne.b $9779e */
        d0w = 0u;                                                  /* 0x09779C moveq #$0,d0 */
    }
    if (d0w == rd16(m, a5 + 0x30B2u)) {                            /* 0x09779E..0x0977A2 cmp.w $30b2(a5),d0 ; bne.b $977a8 */
        r->d[0] = 0u;                                              /* 0x0977A4 moveq #$0,d0 */
    } else {
        wr16(m, a5 + 0x30B0u, d0w);                                /* 0x0977A8 move.w d0,$30b0(a5) */
        r->d[0] = 1u;                                              /* 0x0977AC moveq #$1,d0 */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0977AE rts */
    return 0;
}

/* ROM 0x0977B0: format unsigned 32-bit value at A6+8 into NUL-terminated ASCII decimal buffer at A6+12, padded with char A6+16 to width A6+18. */
static int sKk_0977B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6, sp;
    uint32_t d7, a0, d4, d5;
    uint16_t d1w, d2w, d3w;

    push_long(m, r, r->a[6]);                                      /* 0x0977B0 link.w a6,#$0 */
    a6 = r->a[7];
    sp = a6 - 28u;                                                 /* 0x0977B4 movem.l d1-d5/d7/a0,-(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[1]);
    wr32(m, sp + 4u, r->d[2]);
    wr32(m, sp + 8u, r->d[3]);
    wr32(m, sp + 12u, r->d[4]);
    wr32(m, sp + 16u, r->d[5]);
    wr32(m, sp + 20u, r->d[7]);
    wr32(m, sp + 24u, r->a[0]);

    d7 = rd32(m, a6 + 8u);                                         /* 0x0977B8 move.l $8(a6),d7 */
    a0 = rd32(m, a6 + 12u);                                        /* 0x0977BC movea.l $c(a6),a0 */
    d1w = rd16(m, a6 + 16u);                                       /* 0x0977C0 move.w $10(a6),d1 */
    d2w = rd16(m, a6 + 18u);                                       /* 0x0977C4 move.w $12(a6),d2 */

    d5 = (uint16_t)(d7 / 10000u);                                  /* 0x0977C8..0x0977CE divu.w #$2710,d7 ; clr.l d5 ; move.w d7,d5 */
    d7 = (uint16_t)(d7 % 10000u);                                  /* 0x0977D0..0x0977D2 clr.w d7 ; swap d7 */
    d3w = 8u;                                                      /* 0x0977D4 moveq #$8,d3 */
    d4 = 1000u;                                                    /* 0x0977D6 move.l #$3e8,d4 */

    for (;;) {
        uint16_t q = (uint16_t)(d5 / (uint16_t)d4);                /* 0x0977DC divu.w d4,d5 */
        uint16_t rem = (uint16_t)(d5 % (uint16_t)d4);
        d5 = ((uint32_t)rem << 16) | q;
        if (q > 0u || (int16_t)d3w <= 1) {                         /* 0x0977DE..0x0977E8 */
            break;
        }
        d3w = (uint16_t)(d3w - 1u);                                /* 0x0977EA subq.w #$1,d3 */
        if (d3w == 4u) {                                           /* 0x0977EC..0x0977F0 cmpi.w #$4,d3 ; bne.b $977fc */
            d4 = 1000u;                                            /* 0x0977F2 move.l #$3e8,d4 */
            d5 = d7;                                               /* 0x0977F8 move.l d7,d5 */
        } else {
            d4 = (uint16_t)(d4 / 10u);                             /* 0x0977FC..0x097800 divu.w #$a,d4 ; andi.l #$ffff,d4 */
            d5 = rem;                                              /* 0x097806..0x097808 clr.w d5 ; swap d5 */
        }
    }

    d2w = (uint16_t)(d2w - d3w);                                   /* 0x09780C sub.w d3,d2 */
    while ((int16_t)d2w > 0) {                                     /* 0x09780E..0x097812 cmpi.w #$0,d2 ; ble.b $9781a */
        wr8(m, a0, (uint8_t)d1w);                                  /* 0x097814 move.b d1,(a0)+ */
        a0 += 1u;
        d2w = (uint16_t)(d2w - 1u);                                /* 0x097816 subq.w #$1,d2 */
    }

    for (;;) {
        wr8(m, a0, (uint8_t)(d5 | 0x30u));                         /* 0x09781A..0x09781E ori.w #$30,d5 ; move.b d5,(a0)+ */
        a0 += 1u;
        if ((int16_t)d3w <= 1) {                                   /* 0x097820..0x097824 cmpi.w #$1,d3 ; ble.b $9784a */
            break;
        }
        d3w = (uint16_t)(d3w - 1u);                                /* 0x097826 subq.w #$1,d3 */
        if (d3w == 4u) {                                           /* 0x097828..0x09782C cmpi.w #$4,d3 ; bne.b $97838 */
            d4 = 1000u;                                            /* 0x09782E move.l #$3e8,d4 */
            d5 = d7;                                               /* 0x097834 move.l d7,d5 */
        } else {
            d4 = (uint16_t)(d4 / 10u);                             /* 0x097838..0x09783C divu.w #$a,d4 ; andi.l #$ffff,d4 */
            d5 >>= 16;                                             /* 0x097842..0x097844 clr.w d5 ; swap d5 */
        }
        d5 = ((uint32_t)(uint16_t)(d5 % (uint16_t)d4) << 16) | (uint16_t)(d5 / (uint16_t)d4); /* 0x097846 divu.w d4,d5 */
    }
    wr8(m, a0, 0u);                                                /* 0x09784A move.b #$0,(a0)+ */

    r->d[1] = rd32(m, sp + 0u);                                    /* 0x09784E movem.l (a7)+,d1-d5/d7/a0 */
    r->d[2] = rd32(m, sp + 4u);
    r->d[3] = rd32(m, sp + 8u);
    r->d[4] = rd32(m, sp + 12u);
    r->d[5] = rd32(m, sp + 16u);
    r->d[7] = rd32(m, sp + 20u);
    r->a[0] = rd32(m, sp + 24u);
    r->a[7] = a6;                                                  /* 0x097852 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x097854 rts */
    return 0;
}

/* ROM 0x09772C: format 32-bit value A6+8 as (A6+12)*2 ASCII digits in A5+0x30B4, pack into BCD bytes, and enqueue via 0x097786. */
static int sKk_09772C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6, a0;
    uint16_t cnt, d2w;

    push_long(m, r, r->a[6]);                                      /* 0x09772C link.w a6,#$0 */
    a6 = r->a[7];
    r->a[6] = a6;
    push_long(m, r, r->d[2]);                                      /* 0x097730 movem.l d2,-(a7) */

    cnt = rd16(m, a6 + 12u);                                       /* 0x097734 move.w $c(a6),d0 */
    push_word(m, r, (uint16_t)(cnt << 1));                         /* 0x097738..0x09773A asl.w #$1,d0 ; move.w d0,-(a7) */
    push_word(m, r, 0x0030u);                                      /* 0x09773C move.w #$30,-(a7) */
    push_long(m, r, a5 + 0x30B4u);                                 /* 0x097740 pea.l $30b4(a5) */
    push_long(m, r, rd32(m, a6 + 8u));                             /* 0x097744 move.l $8(a6),-(a7) */
    push_long(m, r, 0x0009774Cu);                                  /* 0x097748 bsr.w $977b0 */
    sKk_0977B0(m, r);
    r->a[7] += 12u;                                                /* 0x09774C lea.l $c(a7),a7 */

    a0 = a5 + 0x30B4u;                                             /* 0x097750 lea.l $30b4(a5),a0 */
    d2w = (uint16_t)(cnt - 1u);                                    /* 0x097754..0x097758 move.w $c(a6),d2 ; subq.w #$1,d2 */
    for (;;) {
        uint8_t hi = (uint8_t)((rd8(m, a0) - 0x30u) << 4);         /* 0x09775A..0x097760 */
        uint8_t lo = (uint8_t)(rd8(m, a0 + 1u) - 0x30u);           /* 0x097762..0x097764 */
        uint8_t bcd = (uint8_t)(hi | lo);                          /* 0x097768 or.b d1,d0 */
        a0 += 2u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | lo;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | bcd;
        push_long(m, r, a0);                                       /* 0x09776A movem.l a0,-(a7) */
        r->a[7] -= 2u;                                             /* 0x09776E move.b d0,-(a7) */
        wr8(m, r->a[7], bcd);
        push_long(m, r, 0x00097774u);                              /* 0x097770 bsr.w $97786 */
        sKk_097786(m, r);
        r->a[7] += 2u;                                             /* 0x097774 addq.l #$2,a7 */
        a0 = rd32(m, r->a[7]);                                     /* 0x097776 movem.l (a7)+,a0 */
        r->a[7] += 4u;
        d2w = (uint16_t)(d2w - 1u);                                /* 0x09777A dbra d2,$9775a */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7]);                                    /* 0x09777E movem.l (a7)+,d2 */
    r->a[7] += 4u;
    r->a[7] = a6;                                                  /* 0x097782 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x097784 rts */
    return 0;
}

int Kk_09744C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint8_t cmd;
    uint32_t val;

    push_long(m, r, r->a[6]);                                      /* 0x09744C link.w a6,#$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    cmd = (uint8_t)(rd8(m, a6 + 8u) | 0xA0u);                      /* 0x097450..0x097454 move.b $8(a6),d0 ; ori.b #$a0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    r->a[7] -= 2u;                                                 /* 0x097458 move.b d0,-(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x0009745Eu);                                  /* 0x09745A bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x09745E addq.l #$2,a7 */

    val = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 10u);           /* 0x097460..0x097464 move.w $a(a6),d0 ; ext.l d0 */
    push_word(m, r, 2u);                                           /* 0x097466 move.w #$2,-(a7) */
    push_long(m, r, val);                                          /* 0x09746A move.l d0,-(a7) */
    push_long(m, r, 0x00097470u);                                  /* 0x09746C bsr.w $9772c */
    sKk_09772C(m, r);
    r->a[7] += 6u;                                                 /* 0x097470 addq.l #$6,a7 */

    r->a[7] -= 2u;                                                 /* 0x097472 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0009747Au);                                  /* 0x097476 bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x09747A addq.l #$2,a7 */

    r->a[7] = a6;                                                  /* 0x09747C unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x09747E rts */
    return 0;
}
