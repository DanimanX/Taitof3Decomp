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
                        uint32_t *a0io, int *zset, int *nset)
{
    uint16_t d2;
    uint32_t a0 = *a0io;

    *nset = 0;
    /* 0x0BD546 movem.w d0-d1,-(a7) ; bsr $bd516 ; movem.w (a7)+,d0-d1 ;
     * 0x0BD550 bne $bd59c (D0 keeps its caller value) */
    {
        uint32_t pa = a0;

        if (h_BD516(m, d0w, d1w, &pa) != 0) {
            /* 0x0BD59C rts: 0x0BD516 left Z=0, N=1 (ext.w of 0xFF) and A0 on
             * the probed byte; movem.w sign-extends the restored D0/D1. */
            *zset = 0;
            *nset = 1;
            *a0io = pa;
            return (uint32_t)(int32_t)(int16_t)d0w;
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
static uint16_t h_BD9F2(const f3mem_t *m, uint16_t d0w, uint16_t d1w, uint32_t *a0io,
                        uint32_t sp, uint32_t ret)
{
    f3regs_t t = {0};

    t.d[0] = d0w;
    t.d[1] = d1w;
    t.a[5] = F3_A5;
    t.a[7] = sp;                                   /* its movem.l needs a stack */
    push_long(m, &t, ret);
    (void)Ea_0BD9F2(m, &t);
    *a0io = t.a[0];
    return (uint16_t)t.d[0];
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

/* ---- 0x00014F550: refresh the +0xBC edge record ------------------------ */
static void h_14F550(const f3mem_t *m, uint32_t a4, ea_regs_t *g,
                     uint32_t sp)  /* SP inside 0x14F550 */
{
    uint16_t d0w, d1w;

    /* 0x14F550 move.w $4a(a4),d1 ; move.w $46(a4),d0 ; jsr $bd9f2 */
    d1w = rd16(m, a4 + 0x4Au);
    d0w = rd16(m, a4 + 0x46u);
    d0w = h_BD9F2(m, d0w, d1w, &g->a0, sp, 0x0014F55Eu);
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
    int z, n;
    g->d0 = h_BD546(m, d0w, d1w, &g->a0, &z, &n);
    g->d1 = (uint32_t)(int32_t)(int16_t)d1w;       /* movem.w restore */
    if (!(z || n))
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

int Ea_158878(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    ea_regs_t g;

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
        int z, n;

        g.d0 = h_BD546(m, (uint16_t)g.d0, (uint16_t)g.d1, &g.a0, &z, &n);
        g.d1 = (uint32_t)(int32_t)(int16_t)g.d1;   /* movem.w restore */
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
    int z, n;

    g.d0 = h_BD546(m, (uint16_t)g.d0, (uint16_t)g.d1, &g.a0, &z, &n);
    g.d1 = (uint32_t)(int32_t)(int16_t)g.d1;       /* movem.w restore */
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
        r->d[2] = set_word(r->d[2], 0x69u);
        if ((int32_t)g.d0 <= 0xFFFF)
            r->d[2] = set_word(r->d[2], 0x6Au);
        /* 0x158932 movem.l d0-d1/a0,-(a7) ; jsr $150b26 ; bne $15897a */
        d0s = g.d0; d1s = g.d1; a0s = g.a0;
        if (h_150B26(m, a4) == 0u) {
            /* 0x158940 move.w $4a(a4),d1 ; move.w $46(a4),d0 ; jsr $bde8c */
            g.d1 = set_word(g.d1, rd16(m, a4 + 0x4Au));
            g.d0 = set_word(g.d0, rd16(m, a4 + 0x46u));
            r->d[0] = g.d0;
            r->d[1] = g.d1;
            r->a[0] = g.a0;
            r->a[7] = sp - 12u;                    /* the movem.l frame */
            push_long(m, r, 0x0015894Eu);
            if (Ea_0BDE8C(m, r) < 0)
                goto undecompiled;
            g.d0 = r->d[0];
            g.d1 = r->d[1];
            g.a0 = r->a[0];
            /* 0x15894E move.w d2,d1 ; lea $15896a(pc),a0 ;
             * 0x158956 move.w (a0,d0.w*2),d0 ; 0x15895A add.w d0,d1 */
            g.d1 = set_word(g.d1, (uint16_t)r->d[2]);
            g.d1 = set_word(g.d1, (uint16_t)((uint16_t)g.d1 +
                             rd16(m, 0x15896Au + 2u * (uint16_t)g.d0)));
            /* 0x15895C move.w d1,-(a7) ; jsr $2f3a ; lea (2,a7),a7 */
            r->d[0] = g.d0;
            r->d[1] = g.d1;
            r->a[0] = g.a0;
            r->a[1] = g.a1;
            r->a[7] = sp - 12u;                    /* the movem.l frame */
            push_word(m, r, (uint16_t)g.d1);
            push_long(m, r, 0x00158964u);
            if (Ea_002F3A(m, r) < 0)
                goto undecompiled;
            r->a[7] = sp;                          /* lea (2,a7) + movem pop */
            g.d0 = r->d[0];
            g.d1 = r->d[1];
            g.a0 = r->a[0];
            g.a1 = r->a[1];
        }
        /* 0x15897A tst.w d2 / 0x15897C movem.l (a7)+,d0-d1/a0 */
        g.d0 = d0s;
        g.d1 = d1s;
        g.a0 = a0s;
        /* 0x158980 cmp2.l bounds [-0x3001,0x4000] ; bcc $1589b8 */
        if (cmp2_l_out((int32_t)g.d0, (int32_t)0xFFFFCFFFu, (int32_t)0x00004000u)) {
            /* 0x15898A move.l $e4(a4),$68(a4) ; d0 = $e0(a4)>>2 ;
             * sub.l d0,$e0(a4) ; d0 = $e0(a4) ;
             * 0x15899E cmp2.l ; bcc $1589b8 ; 0x1589A8 move.l $e0(a4),$64(a4) */
            wr32(m, a4 + 0x68u, rd32(m, a4 + 0xE4u));
            g.d0 = (uint32_t)((int32_t)rd32(m, a4 + 0xE0u) >> 2);
            wr32(m, a4 + 0xE0u, rd32(m, a4 + 0xE0u) - g.d0);
            g.d0 = rd32(m, a4 + 0xE0u);
            if (cmp2_l_out((int32_t)g.d0, (int32_t)0xFFFFCFFFu,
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
            h_14F550(m, a4, &g, sp - 8u);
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
        d0w = h_BD9F2(m, d0w, d1w, &g.a0, sp - 4u, 0x00158B30u);
        g.d0 = set_word(g.d0, d0w);
        /* 0x158B30 move.w d0,d1 ; 0x158B32 move.w $46(a4),d0 ;
         * 0x158B36 jsr $bd546 ; 0x158B3C ble $158b50 */
        d1w = d0w;
        d0w = rd16(m, a4 + 0x46u);
        int z, n;

        g.d0 = h_BD546(m, d0w, d1w, &g.a0, &z, &n);
        g.d1 = (uint32_t)(int32_t)(int16_t)d1w;    /* movem.w restore */
        /* ble: Z/N as the callee left them */
        if (!(z || n)) {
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
    h_14F550(m, a4, &g, sp - 8u);                            /* 0x158A2A jsr $14f550 */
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
    r->d[0] = g.d0;
    r->d[1] = g.d1;
    r->a[0] = g.a0;
    r->a[1] = g.a1;
    return Ea_003AAC(m, r);                        /* 0x158A58 jmp $3aac */

undecompiled:
    r->a[7] = sp + 4u;
    return -1;
}
