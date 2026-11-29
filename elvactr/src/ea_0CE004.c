/* ROM 0x0CE004: push the object word at +4, run the 0x0CD892 draw-queue/cull
 * update (with that word as scratch on the stack), pop it back into +0x4A and
 * re-arm the object handler to 0x0CE018.
 *
 *   0CE004  move.w $4(a4),-(A7)
 *   0CE008  bsr.w  $0CD892
 *   0CE00C  move.w (A7)+,$4A(a4)
 *   0CE010  move.l #$0CE018,(A4)
 *   0CE016  rts
 *
 * Stack picture (entry SP = S): the scratch word lands at S-2, the 0CE008 bsr
 * return address at S-4..S-1, and 0x0CD892's own bsr return address at
 * S-8..S-5; both rts pop theirs, so only a7 = S+4 differs at exit. */
#include "ea_auto.h"

/* 0x0CD73A: called first by 0x0CD892.  Its body is not part of the supplied
 * disassembly, so only the call frame is reproduced here (the bsr.w pushes the
 * return address 0x0CD896 and its rts pops it again).  Register/RAM side
 * effects of the real routine are NOT modelled. */
static void ea_0cd73a(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                 /* 0x0CD73A rts */
}

/* BLE condition right after an `add.w` of x and y: Z | (N ^ V). */
static int ea_ble_add_w(uint16_t x, uint16_t y)
{
    uint16_t res = (uint16_t)(x + y);
    int n = (res >> 15) & 1;
    int z = (res == 0u);
    int v = ((x ^ res) & (y ^ res)) >> 15;

    return z || (n ^ v);
}

/* 0x0CD892: cull object A4 against the 0x140 x 0xE8 playfield using the scroll
 * words at A5+0x1BC4/+0x1BC6, then push up to two entries into the staging
 * rings whose write pointers/counts live at A5+0x1D14/+0x1CFA and
 * A5+0x1D04/+0x1CF2. */
static void ea_0cd892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t p;
    uint16_t w0, w1, w2;

    /* 0x0CD892 bsr.w $0CD73A */
    push_long(m, r, 0x0CD896u);
    ea_0cd73a(m, r);

    /* 0x0CD896 move.w $c(a4),d0 ; 0x0CD89A move.w $10(a4),d1 */
    w0 = rd16(m, a4 + 0x0Cu);
    w1 = rd16(m, a4 + 0x10u);

    /* 0x0CD89E sub.w $1bc4(a5),d0 ; 0x0CD8A2 sub.w $1bc6(a5),d1 */
    w0 = (uint16_t)(w0 - rd16(m, a5 + 0x1BC4u));
    w1 = (uint16_t)(w1 - rd16(m, a5 + 0x1BC6u));
    d0 = (d0 & 0xFFFF0000u) | w0;
    d1 = (d1 & 0xFFFF0000u) | w1;

    /* 0x0CD8A6 cmpi.w #$140,d0 ; 0x0CD8AA bge.w $0CD952 */
    if ((int16_t)w0 >= 0x140) goto done;

    /* 0x0CD8AE cmpi.w #$e8,d1 ; 0x0CD8B2 bge.w $0CD952 */
    if ((int16_t)w1 >= 0xE8) goto done;

    /* 0x0CD8B6 movea.l ([$44,a4],$4),a1 */
    a1 = rd32(m, rd32(m, a4 + 0x44u) + 4u);

    /* 0x0CD8BE..0x0CD8C8: d2.w = ((word[a1+2] + 1) << 4) + d0 ; ble $0CD952 */
    w2 = (uint16_t)((uint16_t)(rd16(m, a1 + 2u) + 1u) << 4);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(w2 + w0);
    if (ea_ble_add_w(w2, w0)) goto done;

    /* 0x0CD8CC..0x0CD8D4: d2.w = ((word[a1] + 1) << 4) + d1 ; ble $0CD952 */
    w2 = (uint16_t)((uint16_t)(rd16(m, a1) + 1u) << 4);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(w2 + w1);
    if (ea_ble_add_w(w2, w1)) goto done;

    /* 0x0CD8D6 tst.w $1cfa(a5) ; 0x0CD8DA beq.b $0CD902 */
    if (rd16(m, a5 + 0x1CFAu) != 0u) {
        /* 0x0CD8DC..0x0CD8FE: push one 20-byte entry */
        a0 = rd32(m, a5 + 0x1D14u);
        a0 -= 2u; wr16(m, a0, 0u);                          /* 0x0CD8E0 */
        a0 -= 2u; wr16(m, a0, 0u);                          /* 0x0CD8E4 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x4Cu));         /* 0x0CD8E8 */
        a0 -= 2u; wr16(m, a0, w1);                          /* 0x0CD8EC */
        a0 -= 2u; wr16(m, a0, w0);                          /* 0x0CD8EE */
        a0 -= 2u; wr16(m, a0, 0u);                          /* 0x0CD8F0 */
        a0 -= 2u; wr16(m, a0, 0u);                          /* 0x0CD8F4 */
        a0 -= 4u; wr32(m, a0, a1);                          /* 0x0CD8F8 */
        /* 0x0CD8FA subq.w #$1,$1cfa(a5) */
        wr16(m, a5 + 0x1CFAu,
             (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);                          /* 0x0CD8FE */
    }

    /* 0x0CD902 move.l ([$44,a4],$fffc),d2 ; 0x0CD90A ble.b $0CD952 */
    p = rd32(m, a4 + 0x44u);
    d2 = rd32(m, p - 4u);
    if ((int32_t)d2 <= 0) goto done;

    /* 0x0CD90C add.w ([$44,a4],$fff8),d0 */
    w0 = (uint16_t)(w0 + rd16(m, rd32(m, a4 + 0x44u) - 8u));
    d0 = (d0 & 0xFFFF0000u) | w0;

    /* 0x0CD914 add.w ([$44,a4],$fffa),d1 */
    w1 = (uint16_t)(w1 + rd16(m, rd32(m, a4 + 0x44u) - 6u));
    d1 = (d1 & 0xFFFF0000u) | w1;

    /* 0x0CD91C move.w -$6104(a5),d3 */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a5 - 0x6104u);

    /* 0x0CD920 move.w $0CD954(pc,d3.w*2),d3 (0x0CD924/0x0CD926 nop) */
    d3 = (d3 & 0xFFFF0000u) |
         rd16(m, 0x0CD954u + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 2));

    /* 0x0CD928 tst.w $1cf2(a5) ; 0x0CD92C beq.b $0CD952 */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {
        /* 0x0CD92E..0x0CD94E: push one 20-byte entry */
        a0 = rd32(m, a5 + 0x1D04u);
        a0 -= 2u; wr16(m, a0, 0u);                          /* 0x0CD932 */
        a0 -= 2u; wr16(m, a0, 0u);                          /* 0x0CD936 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);                /* 0x0CD93A */
        a0 -= 2u; wr16(m, a0, w1);                          /* 0x0CD93C */
        a0 -= 2u; wr16(m, a0, w0);                          /* 0x0CD93E */
        a0 -= 2u; wr16(m, a0, 0u);                          /* 0x0CD940 */
        a0 -= 2u; wr16(m, a0, 0u);                          /* 0x0CD944 */
        a0 -= 4u; wr32(m, a0, d2);                          /* 0x0CD948 */
        /* 0x0CD94A subq.w #$1,$1cf2(a5) */
        wr16(m, a5 + 0x1CF2u,
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                          /* 0x0CD94E */
    }

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x0CD952 rts */
}

int Ea_0CE004(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x0CE004 move.w $4(a4),-(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], rd16(m, a4 + 4u));

    /* 0x0CE008 bsr.w $0CD892 */
    push_long(m, r, 0x0CE00Cu);
    ea_0cd892(m, r);

    /* 0x0CE00C move.w (a7)+,$4a(a4) */
    w = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, a4 + 0x4Au, w);

    /* 0x0CE010 move.l #$0CE018,(a4) */
    wr32(m, a4, 0x0CE018u);

    /* 0x0CE016 rts */
    r->a[7] = sp + 4u;
    return 0;
}
