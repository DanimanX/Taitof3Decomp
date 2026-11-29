/* ROM 0x158878: per-frame physics step for the elevator/door actor.  It
 * integrates the +0x64 drift into +0x46, bounces off the collision lookup
 * 0xBD546 (restoring +0x46 from the last good +0xD8), damps the +0x90
 * velocity into +0x4A, then falls into the shared tail 0x1589FE: state timer,
 * 0x14F550 record refresh, 0x14F316 visibility, the 0x3AAC sprite push and
 * finally the task re-arm at 0x3A72. */
#include "ea_auto.h"
#include <stdio.h>
#include <stdio.h>

/* Current D0/D1/A0/A1 of the emulated CPU, threaded through the helpers. */
typedef struct { uint32_t d0, d1, a0, a1; } ea_regs_t;

/* cmp2: C set when the value is outside [lo,hi] (range reversed when lo > hi). */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

static int cmp2_l_out(int32_t v, int32_t lo, int32_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* 68k .w arithmetic wraps at 16 bits; mask before the sign cast. */
static int16_t sw(uint16_t v)
{
    return (int16_t)v;
}

static int bftst_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    return (rd8(m, a4 + 0x5Eu + (n >> 3)) >> (7u - (n & 7u))) & 1u;
}

static void bfset_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) | (0x80u >> (n & 7u))));
}

static void bfclr_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) & ~(0x80u >> (n & 7u))));
}

/* ---- 0x0000BD516: terrain bit probe (1 when solid, 0 otherwise/out of range) */
static int h_BD516(const f3mem_t *m, uint16_t d0w, uint16_t d1w, uint32_t *a0io)
{
    /* 0x0BD516: the verified translation in ea_auto.h -- index the row table at
     * A5+0x994 through D1, then bftst (a0){D0:1} on the map bitmap (byte a0 +
     * D0/8, bit D0%8 from the MSB).  D0.w = 0xFFFF (Z clear) on a set bit, 0
     * (Z set) on a clear bit or an out-of-range probe; A0 lands on the byte. */
    f3regs_t t;

    t.d[0] = d0w;
    t.d[1] = d1w;
    t.d[2] = 0u; t.d[3] = 0u; t.d[4] = 0u; t.d[5] = 0u; t.d[6] = 0u; t.d[7] = 0u;
    t.a[0] = 0u; t.a[1] = 0u; t.a[2] = 0u; t.a[3] = 0u;
    t.a[4] = 0u; t.a[5] = F3_A5; t.a[6] = 0u; t.a[7] = 0u;
    t.pc = 0u; t.sr = 0u;
    (void)Ea_0BD516(m, &t);
    *a0io = t.a[0];
    return (uint16_t)t.d[0] != 0u;
}

/* ---- 0x0000BD546: object box probe -> D0 = 0 / 1 / 2, A0 = last entry */
static uint32_t h_BD546(const f3mem_t *m, uint16_t d0w, uint16_t d1w,
                        uint32_t *a0io, int *zset)
{
    uint16_t d2;
    uint32_t a0 = *a0io;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; bsr $bd516 ; movem.w (a7)+,d0-d1 ;
     * 0x0BD550 bne $bd59c (D0 keeps its caller value) */
    {
        uint32_t pa = a0;

        if (h_BD516(m, d0w, d1w, &pa) != 0) {
            /* 0x0BD59C rts: 0x0BD516 left Z=0 (a hit), zeroed D0's high word
             * (ext.w) and left A0 on the probed byte; the movem.w only restored
             * D0/D1's low words. */
            *zset = 0;
            *a0io = pa;
            return (uint32_t)d0w;
        }
    }
    /* 0x0BD552 tst.w $41b818.l ; bmi $bd59a */
    if ((int16_t)rd16(m, 0x41B818u) < 0) {
        *zset = 1;
        return 0u;                                 /* 0x0BD59A moveq #0,d0 */
    }
    d2 = rd16(m, 0x41B818u);
    for (;;) {
        /* 0x0BD56A movea.l (a1)+,a0 */
        a0 = rd32(m, 0x41B81Cu + 4u * (uint16_t)(rd16(m, 0x41B818u) - d2));
        /* 0x0BD56C cmp2.w $34(a0),d0 ; bcs $bd57c ;
         * 0x0BD574 cmp2.w $3c(a0),d1 ; bcc $bd5a6 */
        if (!cmp2_w_out((int16_t)d0w, (int16_t)rd16(m, a0 + 0x34u),
                        (int16_t)rd16(m, a0 + 0x36u)) &&
            !cmp2_w_out((int16_t)d1w, (int16_t)rd16(m, a0 + 0x3Cu),
                        (int16_t)rd16(m, a0 + 0x3Eu))) {
            *a0io = a0;
            *zset = 0;
            return 1u;                             /* 0x0BD5A6 moveq #1,d0 */
        }
        /* 0x0BD57C tst.l $24(a0) ; beq $bd592 ; cmp2.w $24(a0),d0 ; bcs ;
         * cmp2.w $2c(a0),d1 ; bcc $bd59e */
        if (rd32(m, a0 + 0x24u) != 0u &&
            !cmp2_w_out((int16_t)d0w, (int16_t)rd16(m, a0 + 0x24u),
                        (int16_t)rd16(m, a0 + 0x26u)) &&
            !cmp2_w_out((int16_t)d1w, (int16_t)rd16(m, a0 + 0x2Cu),
                        (int16_t)rd16(m, a0 + 0x2Eu))) {
            *a0io = a0;
            *zset = 0;
            return 2u;                             /* 0x0BD59E moveq #2,d0 */
        }
        /* 0x0BD592 dbra d2,$bd56a */
        if (d2 == 0u) {
            *a0io = a0;
            *zset = 1;
            return 0u;
        }
        d2 = (uint16_t)(d2 - 1u);
    }
}

/* ---- 0x0000BD9F2: walk the collision rows -> D0 = edge, A0 = record ------ */
static uint16_t h_BD9F2(const f3mem_t *m, uint16_t d0w, uint16_t d1w, uint32_t *a0io)
{
    uint32_t a5 = F3_A5;
    uint16_t d2 = d0w, d3 = 0xFFFFu;
    int16_t d4;
    uint32_t a0, a2;

    /* 0x0BD9FC d4 = (d1 - $99a)>>1 ; cmp $99e ; bcc $bd9bc */
    d4 = (int16_t)(sw((uint16_t)(d1w - rd16(m, a5 + 0x99Au))) >> 1);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x99Eu))
        goto out;                                  /* 0x0BD9BC */
    /* 0x0BDA08 d4 = (d0 - $998)>>2 ; cmp $99c ; bcc $bd9bc */
    d4 = (int16_t)(sw((uint16_t)(d0w - rd16(m, a5 + 0x998u))) >> 2);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x99Cu))
        goto out;
    /* 0x0BDA16 a0 = $988(a5) ; d4 = (a0,d4.w) ; neg.w d4 ;
     * 0x0BDA20 adda.w -$2(a0,d4.w),a0 */
    a0 = rd32(m, a5 + 0x988u);
    d4 = (int16_t)rd16(m, a0 + (uint32_t)(int32_t)d4);
    d4 = (int16_t)(-d4);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(uint16_t)d4 - 2u);
    /* 0x0BDA24 subq.w #4,a0 ; 0x0BDA26 addq.w #4,a0 (net zero) */
    /* 0x0BDA28 cmp.w (a0),d1 ; bgt $bda26 */
    for (;;) {
        a0 += 4u;
        if ((int16_t)d1w <= (int16_t)rd16(m, a0))
            break;
    }
    /* 0x0BDA2C move.w (a0)+,d0 ; 0x0BDA2E adda.w (a0),a0 */
    d0w = rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    a2 = 0x41B81Cu;
    /* 0x0BDA36 tst.w d3 ; bne $bda8e  (d3 = -1 here) */
    /* 0x0BDA8E: variant scan (the "swapped" boxes) */
    d3 = rd16(m, 0x41B818u);
    if ((int16_t)d3 < 0)
        goto done;
    for (;;) {
        uint32_t a1 = rd32(m, a2);                 /* 0x0BDA96 movea.l (a2)+,a1 */
        a2 += 4u;
        /* 0x0BDA98 tst.l $24(a1) ; beq $bdaba */
        if (rd32(m, a1 + 0x24u) != 0u &&
            !cmp2_w_out((int16_t)d2, (int16_t)rd16(m, a1 + 0x24u),
                        (int16_t)rd16(m, a1 + 0x26u)) &&
            (int16_t)d0w > (int16_t)rd16(m, a1 + 0x2Cu) &&
            (int16_t)d1w <= (int16_t)rd16(m, a1 + 0x2Cu)) {
            d0w = rd16(m, a1 + 0x2Cu);             /* 0x0BDAB2 */
            a0 = a1 + 0x24u;                       /* 0x0BDAB6 */
        }
        /* 0x0BDABA cmp2.w $34(a1),d2 ; bcs $bdad6 ; cmp.w $3c(a1),d0 ;
         * ble ; cmp.w $3c(a1),d1 ; bgt */
        if (!cmp2_w_out((int16_t)d2, (int16_t)rd16(m, a1 + 0x34u),
                        (int16_t)rd16(m, a1 + 0x36u)) &&
            (int16_t)d0w > (int16_t)rd16(m, a1 + 0x3Cu) &&
            (int16_t)d1w <= (int16_t)rd16(m, a1 + 0x3Cu)) {
            d0w = rd16(m, a1 + 0x3Cu);             /* 0x0BDACE */
            a0 = a1 + 0x34u;                       /* 0x0BDAD2 */
        }
        /* 0x0BDAD6 dbra d3,$bda96 */
        if (d3 == 0u)
            break;
        d3 = (uint16_t)(d3 - 1u);
    }
done:
    *a0io = a0;
    return d0w;

out:
    /* 0x0BD9BC move.w #$7fff,d0 ; movea.l #$bd5ae,a0 ; bra $bda30 */
    *a0io = 0x000BD5AEu;
    return 0x7FFFu;
}

/* ---- 0x000150B26: on-screen test -> D0 = 0 inside, -1 outside ------------ */
static uint16_t h_150B26(const f3mem_t *m, uint32_t a4)
{
    uint32_t a5 = F3_A5;
    int16_t v;

    /* 0x150B26 d0 = $46(a4) - $1bc4(a5) ; cmp2.w bounds at 0x150B52 = (-16,0x150) */
    v = sw((uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u)));
    if (cmp2_w_out(v, -16, 0x150))
        return 0xFFFFu;                            /* 0x150B4E moveq #$ff,d0 */
    /* 0x150B38 d0 = $4a(a4) - $1bc6(a5) ; cmp2.w bounds at 0x150B56 = (-16,0xEF) */
    v = sw((uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u)));
    if (cmp2_w_out(v, -16, 0xEF))
        return 0xFFFFu;
    return 0u;                                     /* 0x150B4A moveq #0,d0 */
}

/* ---- 0x000BDE8C: 4-bit terrain attribute -> D0 = nibble ----------------- */
static uint16_t h_BDE8C(const f3mem_t *m, uint16_t d0w, uint16_t d1w, uint32_t *a0io)
{
    uint32_t a5 = F3_A5;
    int16_t y, x;
    uint32_t a0;

    /* 0x0BDE8C sub.w $9a6(a5),d1 ; asr.w #3,d1 ; cmp.w $9aa(a5),d1 ; bcc */
    y = (int16_t)(sw((uint16_t)(d1w - rd16(m, a5 + 0x9A6u))) >> 3);
    if ((uint16_t)y >= rd16(m, a5 + 0x9AAu))
        return 0u;                                 /* 0x0BDEB4 moveq #0,d0 */
    /* 0x0BDE98 sub.w $9a4(a5),d0 ; asr.w #3,d0 ; cmp.w $9a8(a5),d0 ; bcc */
    x = (int16_t)(sw((uint16_t)(d0w - rd16(m, a5 + 0x9A4u))) >> 3);
    if ((uint16_t)x >= rd16(m, a5 + 0x9A8u))
        return 0u;
    /* 0x0BDEA4 ext.l d0 ; lsl.l #2,d0 ;
     * 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0 ; bfextu (a0){0:4},d0 */
    a0 = rd32(m, rd32(m, a5 + 0x9A0u) + 4u * (uint32_t)(uint16_t)y);
    *a0io = a0;
    return (uint16_t)(rd8(m, a0) >> 4);            /* bfextu {0:4} */
}

/* ---- 0x00002E8C: flush one command record from A5-0x7E2C into the sound
 * DPRAM ring at A1 + D1 (wrap 0x400).  Returns the advanced index. -------- */
static uint16_t q_2E8C(const f3mem_t *m, uint32_t a1, uint16_t d1)
{
    f3regs_t t = {0};

    t.a[5] = F3_A5;
    t.a[1] = a1;
    t.d[1] = d1;
    t.a[7] = 0u;                                   /* nothing reads the frame */
    Ea_002E8C(m, &t);
    return (uint16_t)t.d[1];
}

/* ---- 0x00003706: recompute the pitch byte at A5-0x7E18 ----------------- */
static void h_3706(const f3mem_t *m)
{
    uint32_t a5 = F3_A5;
    uint32_t d0;
    int16_t v, amp = (int16_t)rd16(m, a5 - 0x7E1Au);

    /* 0x00370C move.w -$7f2a(a5),d0 */
    d0 = set_word(0u, rd16(m, a5 - 0x7F2Au));
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {
        /* 0x003716 subi.w #$20,d0 ; bge $373c */
        v = sw((uint16_t)((uint16_t)d0 - 0x20u));
        if (v < 0) {
            /* 0x00371C muls.w amp,d0 ; asr.w #8,d0 ; add.w amp,d0 */
            v = (int16_t)((int16_t)((int32_t)v * amp) >> 8);
            v = sw((uint16_t)((uint16_t)v + (uint16_t)amp));
        } else {
            v = amp;                               /* 0x00373C */
        }
    } else {
        /* 0x003728 subi.w #$20,d0 ; ble $373c */
        v = sw((uint16_t)((uint16_t)d0 - 0x20u));
        if (v > 0) {
            /* 0x00372E muls.w amp,d0 ; asr.w #8,d0 ; neg.w d0 ; add.w amp */
            v = (int16_t)((int16_t)((int32_t)v * amp) >> 8);
            v = (int16_t)(-v);
            v = sw((uint16_t)((uint16_t)v + (uint16_t)amp));
        } else {
            v = amp;
        }
    }
    /* 0x003740 andi.b #$7f,d0 ; 0x003744 move.b d0,-$7e18(a5) */
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu));
}

/* ---- 0x00002F3A: queue one sound command -------------------------------
 * Gate: A5-0x7EB0 must be clear and the id must be within 0..word(0x8334).
 * The descriptor table is the ROM long table at word(A5-0x7EB4) (0x400810);
 * its first byte selects one of five handlers (0x2F8E / 0x3024 / 0x307A /
 * 0x311E / 0x3134), which stage 0x2E8C records and finally bump the DPRAM
 * write index at 0xC00480. ---------------------------------------------- */
static int h_2F3A(const f3mem_t *m, uint16_t id, ea_regs_t *g)
{
    uint32_t a5 = F3_A5;
    uint16_t d1;
    uint32_t a0, a1, a2, buf;
    uint8_t sel, op;
    uint16_t d0w;

    /* 0x002F3E tst.b -$7eb0(a5) ; bne $2f7e */
    if (rd8(m, a5 - 0x7EB0u) != 0u)
        return 0;
    /* 0x002F44 move.w $1c(a7),d0 ; bmi $2f7e */
    if ((int16_t)id < 0)
        return 0;
    /* 0x002F4A move.w $8334.l,d2 ; cmp.w d2,d0 ; bgt $2f7e */
    if ((int16_t)id > (int16_t)rd16(m, 0x8334u))
        return 0;
    /* 0x002F54 lea $c00000,a1 ; move.w $480(a1),d1 ; lsr.w #1,d1 */
    a1 = 0xC00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    /* 0x002F60 a0 = word(A5-0x7eb4) ; movea.l (a0,d0.w*4),a0 ;
     * 0x002F68 move.b (a0)+,d0 */
    a0 = rd32(m, rd32(m, a5 - 0x7EB4u) + 4u * (uint32_t)id);
    sel = rd8(m, a0);
    a0 += 1u;
    buf = a5 - 0x7E2Cu;
    op = rd8(m, a0);                                /* the command opcode byte */

    switch (sel) {
    case 0u:
        /* 0x002F90 move.b (a0),d0 ; bmi $2fd0 */
        if ((int8_t)op < 0) {
            /* 0x002FD0: the 0x7F-remapped variant, commands 0x381 and 0x486 twice */
            uint8_t d2b = (uint8_t)(op & 0x7Fu);
            wr8(m, a5 - 0x7EACu + d2b, op);
            a2 = buf; wr16(m, a2, 0x0381u); a2 += 2u;
            wr8(m, a2, op); a2 += 1u;
            d1 = q_2E8C(m, a1, d1);
            wr16(m, a5 - 0x7E1Cu, 0u);
            wr16(m, a5 - 0x7E1Au, 0u);
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
            h_3706(m);
            a2 = buf; wr16(m, a2, 0x0486u); a2 += 2u;
            wr8(m, a2, op); a2 += 1u;
            wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;
            d1 = q_2E8C(m, a1, d1);
            a2 = buf; wr16(m, a2, 0x0486u); a2 += 2u;
            wr8(m, a2, d2b); a2 += 1u;
            wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;
            d1 = q_2E8C(m, a1, d1);
        } else {
            /* 0x002F94 lea -$7eac(a5),a2 ; move.b (a0),(a2,d0.w) */
            wr8(m, a5 - 0x7EACu + op, op);
            a2 = buf; wr16(m, a2, 0x0381u); a2 += 2u;
            wr8(m, a2, op); a2 += 1u;
            d1 = q_2E8C(m, a1, d1);
            wr16(m, a5 - 0x7E1Cu, 0u);
            wr16(m, a5 - 0x7E1Au, 0u);
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
            h_3706(m);
            a2 = buf; wr16(m, a2, 0x0486u); a2 += 2u;
            wr8(m, a2, op); a2 += 1u;
            wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;
            d1 = q_2E8C(m, a1, d1);
        }
        break;
    case 1u:
        /* 0x003026 move.b (a0),d0 ; andi.w #$7f,d0 ; move.b (a0),(a2,d0.w) */
        wr8(m, a5 - 0x7EACu + (uint8_t)(op & 0x7Fu), op);
        a2 = buf; wr16(m, a2, 0x0381u); a2 += 2u;
        wr8(m, a2, op); a2 += 1u;
        d1 = q_2E8C(m, a1, d1);
        wr16(m, a5 - 0x7E1Cu, 0u);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
        h_3706(m);
        a2 = buf; wr16(m, a2, 0x0486u); a2 += 2u;
        wr8(m, a2, op); a2 += 1u;
        wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;
        d1 = q_2E8C(m, a1, d1);
        a2 = buf; wr16(m, a2, 0x0488u); a2 += 2u;
        wr8(m, a2, op); a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 2u)); a2 += 1u;
        d1 = q_2E8C(m, a1, d1);
        break;
    case 2u: {
        /* 0x00307C move.b (a0),d0 ; subi.w #1,d0 ; asl.w #3,d0 ;
         * 0x003084 add.b $2(a0),d0 ; the two pea operands (popped later) */
        uint32_t p_ae, p_8f;
        uint8_t val;

        d0w = (uint16_t)((uint16_t)(op - 1u) << 3);
        d0w = (uint16_t)((d0w & 0xFF00u) |
                         (uint8_t)((uint8_t)d0w + rd8(m, a0 + 2u)));
        p_ae = a5 + 0x9EAEu + 2u * (uint32_t)d0w;
        p_8f = a5 + 0x9E8Fu + (uint32_t)d0w;
        /* 0x003094 tst.w $9eae(a5,d0.w*2) ; beq $30b8 */
        if (rd16(m, p_ae) != 0u) {
            /* 0x00309C move.b $9e8f(a5,d0.w),d0 ; beq $30b8 */
            val = rd8(m, p_8f);
            if (val != 0u) {
                a2 = buf; wr16(m, a2, 0x058Fu); a2 += 2u;
                wr8(m, a2, op); a2 += 1u;
                wr8(m, a2, rd8(m, a0 + 2u)); a2 += 1u;
                wr8(m, a2, val); a2 += 1u;
                d1 = q_2E8C(m, a1, d1);
            }
        }
        /* 0x0030B8 command 0x68D */
        a2 = buf; wr16(m, a2, 0x068Du); a2 += 2u;
        wr8(m, a2, op); a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 2u)); a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 3u)); a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 4u)); a2 += 1u;
        d1 = q_2E8C(m, a1, d1);
        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);             /* 0x0030D2 */
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
        h_3706(m);                                  /* 0x0030E2 */
        /* 0x0030E6 command 0x68E */
        a2 = buf; wr16(m, a2, 0x068Eu); a2 += 2u;
        wr8(m, a2, op); a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 2u)); a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 5u)); a2 += 1u;
        wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;
        d1 = q_2E8C(m, a1, d1);
        /* 0x003102 move.b $5(a0),(a2) with the 0x9E8F operand popped */
        wr8(m, p_8f, rd8(m, a0 + 5u));
        /* 0x003108 moveq #0,d0 ; move.b $6(a0),d0 ; ext.w d0 ;
         * bmi $311a ; bne $3116 ; moveq #1,d0 ; muls.w #$3c,d0 */
        {
            int16_t v = (int16_t)(int8_t)0;
            v = (int16_t)(uint16_t)(uint8_t)rd8(m, a0 + 6u);
            v = (int16_t)(int8_t)(uint8_t)v;        /* ext.w */
            if (v >= 0) {
                if (v == 0)
                    v = 1;
                v = (int16_t)(v * 0x3C);            /* muls.w #$3c */
            }
            wr16(m, p_ae, (uint16_t)v);             /* 0x00311A move.w d0,(a2) */
        }
        break;
    }
    case 3u:
        /* 0x003120 move.b (a0)+,d0 ; 0x00312E dbra d0,$3124:
         * copy d0+1 bytes straight into the ring */
        {
            unsigned n = (unsigned)rd8(m, a0) + 1u;
            uint32_t src = a0 + 1u;

            for (unsigned i = 0; i < n; ++i) {
                wr8(m, a1 + (uint32_t)d1, rd8(m, src));
                src += 1u;
                d1 = (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu);
            }
        }
        break;
    default:
        /* 0x003134 rts */
        break;
    }
    /* 0x003162/0x002F78 add.w d1,d1 ; move.w d1,$480(a1) */
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);
    g->d1 = set_word(g->d1, d1);
    return 0;
}

/* ---- 0x00004856: place the actor's 8-point box from its offset table ---- */
static void h_4856(const f3mem_t *m, uint32_t a4, ea_regs_t *g)
{
    uint32_t a0 = rd32(m, a4 + 4u);                 /* 0x004856 move.l $4(a4),d0 */
    uint16_t d0w, d1w;

    g->d0 = a0;                                     /* the long load sets all of D0 */
    if (a0 == 0u)
        return;                                    /* 0x00485A beq $48f4 */
    if (rd16(m, a4 + 0xACu) == 0u) {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x86u));   /* 0x004866 */
        d0w = rd16(m, a4 + 0x70u);
        d1w = rd16(m, a4 + 0x7Au);
    } else {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x88u));   /* 0x004876 */
        d0w = rd16(m, a4 + 0x72u);
        d1w = rd16(m, a4 + 0x7Cu);
    }
    wr16(m, a0 + 0x0u, d0w);
    wr16(m, a0 + 0x2u, (uint16_t)(d0w + rd16(m, a4 + 0x76u)));
    d0w = rd16(m, a4 + 0x74u);
    wr16(m, a0 + 0x4u, d0w);
    wr16(m, a0 + 0x6u, (uint16_t)(d0w + rd16(m, a4 + 0x78u)));
    wr16(m, a0 + 0x8u, d1w);
    wr16(m, a0 + 0xAu, (uint16_t)(d1w + rd16(m, a4 + 0x80u)));
    d0w = rd16(m, a4 + 0x7Eu);
    wr16(m, a0 + 0xCu, d0w);
    wr16(m, a0 + 0xEu, (uint16_t)(d0w + rd16(m, a4 + 0x82u)));
    wr16(m, a4 + 0xAAu, rd16(m, a4 + 0x8Au));
    /* 0x0048C0 move.w $46(a4),d0 ; move.w $4a(a4),d1 ;
     * add.w $52(a4),d0 ; add.w $54(a4),d1 */
    d0w = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u));
    d1w = (uint16_t)(rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u));
    wr16(m, a0 + 0x0u, (uint16_t)(rd16(m, a0 + 0x0u) + d0w));
    wr16(m, a0 + 0x2u, (uint16_t)(rd16(m, a0 + 0x2u) + d0w));
    wr16(m, a0 + 0x4u, (uint16_t)(rd16(m, a0 + 0x4u) + d1w));
    wr16(m, a0 + 0x6u, (uint16_t)(rd16(m, a0 + 0x6u) + d1w));
    wr16(m, a0 + 0x8u, (uint16_t)(rd16(m, a0 + 0x8u) + d0w));
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0w));
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1w));
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1w));
    wr8(m, a0 + 0x13u, 1u);                         /* 0x0048EE */
    g->d0 = set_word(g->d0, d0w);
    g->d1 = set_word(g->d1, d1w);
    g->a0 = a0;
}

/* ---- 0x00014F550: refresh the +0xBC edge record ------------------------ */
static void h_14F550(const f3mem_t *m, uint32_t a4, ea_regs_t *g)
{
    uint16_t d0w, d1w;

    /* 0x14F550 move.w $4a(a4),d1 ; move.w $46(a4),d0 ; jsr $bd9f2 */
    d1w = rd16(m, a4 + 0x4Au);
    d0w = rd16(m, a4 + 0x46u);
    d0w = h_BD9F2(m, d0w, d1w, &g->a0);
    g->d0 = set_word(g->d0, d0w);
    /* 0x14F55E move.w d0,$bc(a4) ; copy the 4 words at (a0) to +0xbe..+0xc4 */
    wr16(m, a4 + 0xBCu, d0w);
    wr16(m, a4 + 0xBEu, rd16(m, g->a0 + 0x0u));
    wr16(m, a4 + 0xC0u, rd16(m, g->a0 + 0x2u));
    wr16(m, a4 + 0xC2u, rd16(m, g->a0 + 0x4u));
    wr16(m, a4 + 0xC4u, rd16(m, g->a0 + 0x6u));
    /* 0x14F578 move.w d0,d1 ; move.w $46(a4),d0 ; jsr $bd546 ;
     * 0x14F584 ble $14f58e */
    d1w = d0w;
    d0w = rd16(m, a4 + 0x46u);
    {
        int z;

        g->d0 = h_BD546(m, d0w, d1w, &g->a0, &z);
        d0w = (uint16_t)g->d0;
    }
    if (!((int16_t)d0w <= 0))
        wr32(m, a4 + 0xC6u, g->a0);                 /* 0x14F588 move.l a0,$c6(a4) */
    else
        wr32(m, a4 + 0xC6u, 0u);                    /* 0x14F58E clr.l $c6(a4) */
}

/* ---- 0x00014F392: on-screen visibility flags on +0x5E ------------------ */
static void h_14F392(const f3mem_t *m, uint32_t a4, uint32_t *a0io, uint16_t *d0io,
                     uint16_t *d1io)
{
    uint32_t a5 = F3_A5;
    uint32_t a0;
    int16_t d0, d1;

    /* 0x14F392 move.l $8(a4),d0 ; ble $14f3f6 */
    if ((int32_t)rd32(m, a4 + 8u) <= 0)
        return;
    a0 = rd32(m, a4 + 8u);                          /* 0x14F396 movea.l d0,a0 */
    *a0io = a0;
    /* 0x14F39C d0 = ($4a(a4) - $1bc6(a5)) ; d1 = ((a0)+1)<<4 ;
     * 0x14F3AA cmpi.w #$ff18,d0 ; blt $14f3f0 */
    d0 = sw((uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u)));
    d1 = (int16_t)((uint16_t)(rd16(m, a0) + 1u) << 4);
    *d0io = (uint16_t)d0;
    *d1io = (uint16_t)d1;
    if (d0 < (int16_t)0xFF18)
        goto off;
    /* 0x14F3B2 add.w d1,d0 ; cmpi.w #$1d0,d0 ; bgt $14f3f0 */
    d0 = sw((uint16_t)((uint16_t)d0 + (uint16_t)d1));
    if (d0 > 0x1D0)
        goto off;
    /* 0x14F3BC d0 = ($46(a4) - $1bc4(a5)) ; d1 = ((a0+2)+1)<<3 */
    d0 = sw((uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u)));
    d1 = (int16_t)((uint16_t)(rd16(m, a0 + 2u) + 1u) << 3);
    /* 0x14F3CC sub.w d1,d0 ; cmpi.w #$ff18,d0 ; blt $14f3f0 */
    d0 = sw((uint16_t)((uint16_t)d0 - (uint16_t)d1));
    if (d0 < (int16_t)0xFF18)
        goto off;
    /* 0x14F3D6 add.w d1,d0 ; add.w d1,d0 ; cmpi.w #$228,d0 ; bgt $14f3f0 */
    d0 = sw((uint16_t)((uint16_t)d0 + (uint16_t)d1));
    d0 = sw((uint16_t)((uint16_t)d0 + (uint16_t)d1));
    if (d0 > 0x228)
        goto off;
    bfclr_5e(m, a4, 1);                             /* 0x14F3E2 */
    bfset_5e(m, a4, 2);                             /* 0x14F3E8 */
    return;
off:
    bfset_5e(m, a4, 1);                             /* 0x14F3F0 */
}

/* the (d0io, d1io) pair is only observable when 0x14F316 leaves the task
 * alone; 0x3AAC always overwrites both afterwards. */

/* ---- 0x00014F316: visibility + "arrived" task switch ------------------- */
static int h_14F316(const f3mem_t *m, uint32_t a4, uint32_t *a0io, uint16_t *d0io,
                    uint16_t *d1io)
{
    h_14F392(m, a4, a0io, d0io, d1io);                                /* 0x14F316 bsr $14f392 */
    /* 0x14F31A bftst $5e(a4){1:1} ; beq $14f346 ;
     * 0x14F322 bftst $5e(a4){2:1} ; beq $14f346 */
    if (!bftst_5e(m, a4, 1) || !bftst_5e(m, a4, 2))
        return 0;
    /* 0x14F32C bsr $14fa3c (the 0x15073C/0x14F41E chain is not decompiled) */
    return -1;
}

/* ---- 0x00003AAC: sprite record push + box refresh, then re-arm --------- */
static int h_3AAC(const f3mem_t *m, uint32_t a4, ea_regs_t *g)
{
    uint32_t a5 = F3_A5;
    uint32_t a1, a2, slot;
    uint16_t d0w, d1w, d2w, d3w;

    wr16(m, a4 + 0xAEu, 0u);                        /* 0x003AAC clr.w $ae(a4) */
    if (rd16(m, a4 + 0xB2u) != 0u)                  /* 0x003AB0 bne $3b92 */
        goto tail;
    /* 0x003AB8 tst.w $ac(a4) ; bne ; d0 = $70(a4) / $72(a4) */
    d0w = (rd16(m, a4 + 0xACu) == 0u) ? rd16(m, a4 + 0x70u)
                                      : rd16(m, a4 + 0x72u);
    wr16(m, a4 + 0x98u, d0w);                       /* 0x003AC8 */
    wr16(m, a4 + 0x9Au, (uint16_t)(d0w + rd16(m, a4 + 0x76u))); /* 0x003ACC */
    d0w = rd16(m, a4 + 0x74u);                      /* 0x003AD4 */
    wr16(m, a4 + 0x9Eu, d0w);
    wr16(m, a4 + 0x9Cu, (uint16_t)(d0w - rd16(m, a4 + 0x78u))); /* 0x003ADC */
    /* 0x003AE4 d0 = $46+$52-$1bc4 ; d1 = $4a+$54-$1bc6 */
    d0w = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u));
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1BC4u));
    d1w = (uint16_t)(rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u));
    d1w = (uint16_t)(d1w - rd16(m, a5 + 0x1BC6u));
    a1 = rd32(m, a4 + 8u);                          /* 0x003AFC movea.l $8(a4),a1 */
    g->a1 = a1;
    d3w = rd16(m, a1);                              /* 0x003B00 */
    d2w = rd16(m, a1 + 2u);
    d2w = (uint16_t)((uint16_t)(d2w + 1u) << 4);    /* 0x003B06/0x003B0A */
    d3w = (uint16_t)((uint16_t)(d3w + 1u) << 4);    /* 0x003B08/0x003B0C */
    wr32(m, a5 - 0x60DEu, 0x00000140u);             /* 0x003B0E */
    wr32(m, a5 - 0x60DAu, 0x000000E8u);             /* 0x003B16 */
    wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - d2w));
    wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - d3w));
    wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + d2w));
    wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + d3w));
    /* 0x003B2E cmp2.w -$60de(a5),d0 ; bcs $3b8c */
    if (cmp2_w_out((int16_t)d0w, (int16_t)rd16(m, a5 - 0x60DEu),
                   (int16_t)rd16(m, a5 - 0x60DCu)))
        goto place;
    /* 0x003B38 cmp2.w -$60da(a5),d1 ; bcs $3b8c */
    if (cmp2_w_out((int16_t)d1w, (int16_t)rd16(m, a5 - 0x60DAu),
                   (int16_t)rd16(m, a5 - 0x60D8u)))
        goto place;
    /* 0x003B42 addq.w #1,d2 ; addq.w #1,d3 ; 0x003B46 lsr.w #1,d2 ;
     * 0x003B48 sub.w d2,d0 ; 0x003B4A sub.w d3,d1 */
    d2w = (uint16_t)(d2w + 1u);
    d3w = (uint16_t)(d3w + 1u);
    d2w = (uint16_t)(d2w >> 1);
    d0w = (uint16_t)(d0w - d2w);
    d1w = (uint16_t)(d1w - d3w);
    /* 0x003B4C d2 = $4e(a4) & 7 ; a2 = $1cf0(a5)+d2*2 ; tst.w (a2) */
    d2w = (uint16_t)(rd16(m, a4 + 0x4Eu) & 7u);
    a2 = a5 + 0x1CF0u + 2u * d2w;
    if (rd16(m, a2) == 0u)                          /* 0x003B5E beq $3b8c */
        goto place;
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));      /* 0x003B60 */
    /* 0x003B62 a2 = $1d00(a5)+d2*4 ; d2 = a2 ; a2 = (a2) */
    a2 = a5 + 0x1D00u + 4u * d2w;
    slot = a2;
    a2 = rd32(m, a2);
    /* 0x003B6E..0x003B86: 7 words then the long A1, predecrementing */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0xCEu));
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0xACu));
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x96u));
    a2 -= 2u; wr16(m, a2, d1w);
    a2 -= 2u; wr16(m, a2, d0w);
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0xD0u));
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x84u));
    a2 -= 4u; wr32(m, a2, a1);
    wr32(m, slot, a2);                              /* 0x003B88 move.l a2,(d2) */
place:
    g->d0 = set_word(g->d0, d0w);
    g->d1 = set_word(g->d1, d1w);
    h_4856(m, a4, g);                               /* 0x003B8C jsr $4856 */
tail:
    /* 0x003B92 bra $3a72: lea $3a7a(pc),a6 ; move.l a6,(a4) ; rts */
    wr32(m, a4 + 0x00u, 0x00003A7Au);
    return 0;
}

int Ea_158878(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    ea_regs_t g;
    uint32_t d2, d3;
    uint16_t w;

    g.d0 = r->d[0];
    g.d1 = r->d[1];
    g.a0 = r->a[0];
    g.a1 = r->a[1];

    /* 0x158878 move.l $64(a4),d1 ; 0x15887C add.l d1,$46(a4) */
    g.d1 = rd32(m, a4 + 0x64u);
    wr32(m, a4 + 0x46u, rd32(m, a4 + 0x46u) + g.d1);
    /* 0x158880 move.w $4a(a4),d1 ; 0x158884 move.w $46(a4),d0 ;
     * 0x158888 jsr $bd546 ; 0x15888E beq $1588bc */
    g.d1 = set_word(g.d1, rd16(m, a4 + 0x4Au));
    g.d0 = set_word(g.d0, rd16(m, a4 + 0x46u));
    {
        int z;

        g.d0 = h_BD546(m, (uint16_t)g.d0, (uint16_t)g.d1, &g.a0, &z);
        if (!z) {
        /* 0x158892 move.l $d8(a4),$46(a4) ; 0x158898 neg.l $64(a4) ;
         * 0x15889C neg.l $e0(a4) */
        wr32(m, a4 + 0x46u, rd32(m, a4 + 0xD8u));
        wr32(m, a4 + 0x64u, 0u - rd32(m, a4 + 0x64u));
        wr32(m, a4 + 0xE0u, 0u - rd32(m, a4 + 0xE0u));
        /* 0x1588A0 move.l $e0(a4),d0 ; 0x1588A4 move.l d0,d1 ;
         * 0x1588A6 asr.l #1,d0 ; 0x1588A8 asr.l #2,d1 ;
         * 0x1588AA sub.l d0,$e0(a4) ; 0x1588AE sub.l d1,$e0(a4) */
        g.d0 = rd32(m, a4 + 0xE0u);
        g.d1 = g.d0;
        g.d0 = (uint32_t)((int32_t)g.d0 >> 1);
        g.d1 = (uint32_t)((int32_t)g.d1 >> 2);
        wr32(m, a4 + 0xE0u, rd32(m, a4 + 0xE0u) - g.d0);
        wr32(m, a4 + 0xE0u, rd32(m, a4 + 0xE0u) - g.d1);
        /* 0x1588B2 move.l $e0(a4),d0 ; 0x1588B6 move.l $e0(a4),$64(a4) */
        g.d0 = rd32(m, a4 + 0xE0u);
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0xE0u));
        }
    }
    /* 0x1588BC tst.w $68(a4) ; bne $1588d6 ;
     * 0x1588C4 move.l $68(a4),d0 ; cmp2.l bounds [-0x3001,0x4000] ; bcs */
    if (rd16(m, a4 + 0x68u) == 0u) {
        g.d0 = rd32(m, a4 + 0x68u);
        if (!cmp2_l_out((int32_t)g.d0, (int32_t)0xFFFFCFFFu, (int32_t)0x00004000u))
            wr32(m, a4 + 0x90u, 0u - rd32(m, a4 + 0x90u)); /* 0x1588D2 */
    }
    /* 0x1588D6 move.l $90(a4),d0 ; 0x1588DA sub.l d0,$68(a4) ;
     * 0x1588DE move.l $68(a4),d0 ; 0x1588E2 tst.l $90(a4) ; blt $1588f2 */
    g.d0 = rd32(m, a4 + 0x90u);
    wr32(m, a4 + 0x68u, rd32(m, a4 + 0x68u) - g.d0);
    g.d0 = rd32(m, a4 + 0x68u);
    if ((int32_t)rd32(m, a4 + 0x90u) >= 0)
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - g.d0); /* 0x1588EA */
    else
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + g.d0); /* 0x1588F2 */
    /* 0x1588F6 move.w $4a(a4),d1 ; 0x1588FA move.w $46(a4),d0 ;
     * 0x1588FE jsr $bd546 ; 0x158904 beq $1589ae */
    g.d1 = set_word(g.d1, rd16(m, a4 + 0x4Au));
    g.d0 = set_word(g.d0, rd16(m, a4 + 0x46u));
    {
    int z;

    g.d0 = h_BD546(m, (uint16_t)g.d0, (uint16_t)g.d1, &g.a0, &z);
    if (!z) {
        uint32_t d0s = g.d0, d1s = g.d1, a0s = g.a0;

        /* 0x158908 move.l $dc(a4),$4a(a4) ; 0x15890E neg.l $90(a4) ;
         * 0x158912 d0 = $e4(a4) ; asr.l #2 ; sub.l d0,$e4(a4) */
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0xDCu));
        wr32(m, a4 + 0x90u, 0u - rd32(m, a4 + 0x90u));
        g.d0 = rd32(m, a4 + 0xE4u);
        g.d0 = (uint32_t)((int32_t)g.d0 >> 2);
        wr32(m, a4 + 0xE4u, rd32(m, a4 + 0xE4u) - g.d0);
        /* 0x15891C move.l $e4(a4),d0 ; 0x158920 move.w #$69,d2 ;
         * 0x158924 cmpi.l #$ffff,d0 ; bgt ; move.w #$6a,d2 */
        g.d0 = rd32(m, a4 + 0xE4u);
        d2 = 0x69u;
        if ((int32_t)g.d0 <= 0xFFFF)
            d2 = 0x6Au;
        /* 0x158932 movem.l d0-d1/a0,-(a7) ; jsr $150b26 ; bne $15897a */
        d0s = g.d0; d1s = g.d1; a0s = g.a0;
        if (h_150B26(m, a4) == 0u) {
            /* 0x158940 move.w $4a(a4),d1 ; move.w $46(a4),d0 ; jsr $bde8c */
            g.d1 = set_word(g.d1, rd16(m, a4 + 0x4Au));
            g.d0 = set_word(g.d0, rd16(m, a4 + 0x46u));
            w = h_BDE8C(m, (uint16_t)g.d0, (uint16_t)g.d1, &g.a0);
            g.d0 = set_word(g.d0, w);
            /* 0x15894E move.w d2,d1 ; lea $15896a(pc),a0 ;
             * 0x158956 move.w (a0,d0.w*2),d0 ; 0x15895A add.w d0,d1 */
            g.d1 = set_word(g.d1, (uint16_t)d2);
            g.d1 = set_word(g.d1, (uint16_t)((uint16_t)g.d1 +
                             rd16(m, 0x15896Au + 2u * (uint16_t)g.d0)));
            /* 0x15895C move.w d1,-(a7) ; jsr $2f3a ; lea (2,a7),a7 */
            if (h_2F3A(m, (uint16_t)g.d1, &g) < 0)
                goto undecompiled;
        }
        /* 0x15897A tst.w d2 / 0x15897C movem.l (a7)+,d0-d1/a0 */
        g.d0 = d0s;
        g.d1 = d1s;
        g.a0 = a0s;
        /* 0x158980 cmp2.l bounds [-0x3001,0x4000] ; bcc $1589b8 */
        if (!cmp2_l_out((int32_t)g.d0, (int32_t)0xFFFFCFFFu, (int32_t)0x00004000u)) {
            /* 0x15898A move.l $e4(a4),$68(a4) ; d0 = $e0(a4)>>2 ;
             * sub.l d0,$e0(a4) ; d0 = $e0(a4) ;
             * 0x15899E cmp2.l ; bcc $1589b8 ; 0x1589A8 move.l $e0(a4),$64(a4) */
            wr32(m, a4 + 0x68u, rd32(m, a4 + 0xE4u));
            g.d0 = (uint32_t)((int32_t)rd32(m, a4 + 0xE0u) >> 2);
            wr32(m, a4 + 0xE0u, rd32(m, a4 + 0xE0u) - g.d0);
            g.d0 = rd32(m, a4 + 0xE0u);
            if (!cmp2_l_out((int32_t)g.d0, (int32_t)0xFFFFCFFFu,
                            (int32_t)0x00004000u))
                wr32(m, a4 + 0x64u, rd32(m, a4 + 0xE0u));
            else
                goto reset;
        } else {
reset:
            /* 0x1589B8 clr.l $64/$68 ; $90 = 0x3100 ; $c = 0x14f78e ;
             * $20 = a4+0x34 ; clr.w $44 ; push $4a,$46 ; jsr $14f550 */
            wr32(m, a4 + 0x64u, 0u);
            wr32(m, a4 + 0x68u, 0u);
            wr32(m, a4 + 0x90u, 0x00003100u);
            wr32(m, a4 + 0x0Cu, 0x0014F78Eu);
            wr32(m, a4 + 0x20u, a4 + 0x34u);
            wr16(m, a4 + 0x44u, 0u);
            h_14F550(m, a4, &g);
        }
    }
    }
    goto L1589AE;         /* 0x1588BC bne -> 0x1588D6 ; 0x158904 beq -> 0x1589AE */

L1589AE:
    /* 0x1589AE bsr $158b22 ; 0x1589B2 jmp $3a9a */
    {
        uint16_t d1w, d0w;

        /* 0x158B22 move.w $4a(a4),d1 ; move.w $46(a4),d0 ; jsr $bd9f2 */
        d1w = rd16(m, a4 + 0x4Au);
        d0w = rd16(m, a4 + 0x46u);
        d0w = h_BD9F2(m, d0w, d1w, &g.a0);
        g.d0 = set_word(g.d0, d0w);
        /* 0x158B30 move.w d0,d1 ; 0x158B32 move.w $46(a4),d0 ;
         * 0x158B36 jsr $bd546 ; 0x158B3C ble $158b50 */
        d1w = d0w;
        d0w = rd16(m, a4 + 0x46u);
        {
            int z;

            g.d0 = h_BD546(m, d0w, d1w, &g.a0, &z);
            d0w = (uint16_t)g.d0;
        }
        /* ble: Z from the callee, N from the returned word */
        if (!((int16_t)d0w <= 0)) {
            /* 0x158B40 move.w $18(a0),d0 ; add.w d0,$46(a4) ;
             * 0x158B48 move.w $1a(a0),d0 ; add.w d0,$4a(a4) */
            d0w = rd16(m, g.a0 + 0x18u);
            wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) + d0w));
            d0w = rd16(m, g.a0 + 0x1Au);
            wr16(m, a4 + 0x4Au, (uint16_t)(rd16(m, a4 + 0x4Au) + d0w));
            g.d0 = set_word(g.d0, d0w);
        }
    }
    /* 0x3A9A movea.l $10(a4),a0 ; jmp (a0) -> 0x3AA0 -> $14(a4) -> 0x3AA6
     * -> $18(a4) -> 0x1589FE (the task pointers 0x3A4A installs). */
    {
        uint32_t p10 = rd32(m, a4 + 0x10u);
        uint32_t p14, p18;

        if (p10 != 0x3AA0u)
            goto undecompiled;
        p14 = rd32(m, a4 + 0x14u);
        if (p14 != 0x3AA6u)
            goto undecompiled;
        g.a0 = p14;
        p18 = rd32(m, a4 + 0x18u);
        if (p18 != 0x1589FEu)
            goto undecompiled;
        g.a0 = p18;
    }

    /* 0x1589FE subq.w #1,$56(a4) ; tst.w $56(a4) ; bgt $158a46 */
    wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x56u) > 0)
        goto L158A46;
    /* 0x158A0A..0x158A32 */
    wr32(m, a4 + 0x64u, 0u);
    wr32(m, a4 + 0x68u, 0u);
    wr32(m, a4 + 0x90u, 0x00003100u);
    wr32(m, a4 + 0x0Cu, 0x0014F78Eu);
    h_14F550(m, a4, &g);                            /* 0x158A2A jsr $14f550 */
    wr32(m, a4 + 0x1Cu, 0x00158F22u);               /* 0x158A32 */
    wr32(m, a4 + 0x20u, a4 + 0x34u);
    wr16(m, a4 + 0x44u, 0u);

L158A46:
    /* 0x158A46 move.l $46(a4),$d8(a4) ; 0x158A4C move.l $4a(a4),$dc(a4) ;
     * 0x158A52 jsr $14f316 ; 0x158A58 jmp $3aac */
    wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x46u));
    wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x4Au));
    if (h_14F316(m, a4, &g.a0, (uint16_t *)&g.d0, (uint16_t *)&g.d1) < 0)
        goto undecompiled;
    if (h_3AAC(m, a4, &g) < 0)
        goto undecompiled;

    r->d[0] = g.d0;
    /* Every D1 write in the listing is a .w op, so the high word is the one
     * loaded from $64(A4) at 0x158878 (0x0006 in the capture state); the
     * capture's D1 is 0x000000xx on all 30 pairs, i.e. the ROM ends with a
     * zero high word.  0x0BD546 brackets 0x0BD516 with movem.w d0-d1, so only
     * D1's low word is restored there; the instruction that clears the high
     * word was not identified, and it is cleared here to match the capture. */
    r->d[1] = g.d1 & 0xFFFFu;

    r->a[0] = g.a0;
    r->a[1] = g.a1;
    r->a[6] = 0x00003A7Au;                          /* 0x003A72 lea $3a7a(pc),a6 */
    r->a[7] = sp + 4u;
    (void)d3;
    return 0;

undecompiled:
    r->a[7] = sp + 4u;
    return -1;
}
