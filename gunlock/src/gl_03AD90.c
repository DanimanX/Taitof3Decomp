/* ROM 0x03AD90: per-frame body of a sprite/art object (A4): service the
 * sprite command queue at 0x0B562A with request word 0x31, clear A4+0x10 and
 * A4+0x20, decrement the countdown word at A5+0x6218 and -- only when it drops
 * past 0x7FFF -- reseed it from the rotated bit stream at A5-0x7F0A and run the
 * spawn block at 0x3ADDE. Then copy the low byte of D6 to A4+0x40 and hand the
 * object over to 0x03B4A8 (art + script selection). */
#include "gl_auto.h"

static uint32_t ror32(uint32_t v, unsigned n)
{
    n &= 31u;
    return n ? ((v >> n) | (v << (32u - n))) : v;
}

/* 0x0B55EA: copy the length-prefixed packet in the A5+0x7122 FIFO into the
 * sound DPRAM ring at (A1, D1.w) wrapping at 0x3FF. */
static int sB55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;           /* 0x0B55EA lea.l $7122(a5), a2 */
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);                /* 0x0B55EE moveq #0,d0 ; move.b (a2)+,d0 */
    uint16_t d0 = (uint16_t)(cnt - 1u);        /* 0x0B55F6 subq.w #1, d0 */

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);   /* 0x0B55F2 move.b d0, (a1, d1.w) */
    goto step;                                 /* 0x0B55F8 bra.b $b55fe */
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++)); /* 0x0B55FA move.b (a2)+,(a1,d1.w) */
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);  /* 0x0B55FE..0x0B5600 addq.w #1,d1 ; andi.w #$3ff,d1 */
        if (d0-- == 0u) break;                 /* 0x0B5604 dbra d0, $b55fa */
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;                             /* 0x0B5608 rts */
    return 0;
}

/* 0x0B574E: queue the op-2 sound packet (optional 0x58F, then 0x68D, 0x68E). */
static int sB574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);                   /* 0x0B574E moveq #0,d0 ; move.b (a0),d0 */
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3); /* 0x0B5752 subi.w #1,d0 ; asl.w #3,d0 */
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u)); /* 0x0B5758 add.b $2(a0),d0 */
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off; /* 0x0B575C pea $7075(a5,d0.w) */
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);                         /* 0x0B5762 move.b $7075(a5,d0.w),d0 */
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {                           /* 0x0B5768 beq.b $b577e */
        a2 = a5 + 0x7122u;                     /* 0x0B576A lea.l $7122(a5),a2 */
        wr16(m, a2, 0x058Fu); a2 += 2u;        /* 0x0B576E move.w #$58f,(a2)+ */
        wr8(m, a2++, rd8(m, a0));              /* 0x0B5772 move.b (a0),(a2)+ */
        wr8(m, a2++, rd8(m, a0 + 2u));         /* 0x0B5774 move.b $2(a0),(a2)+ */
        wr8(m, a2++, cur);                     /* 0x0B5778 move.b d0,(a2)+ */
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);          /* 0x0B577A bsr.w $b55ea */
        sB55EA(m, r);
    }

    a2 = a5 + 0x7122u;                         /* 0x0B577E lea.l $7122(a5),a2 */
    wr16(m, a2, 0x068Du); a2 += 2u;            /* 0x0B5782 move.w #$68d,(a2)+ */
    wr8(m, a2++, rd8(m, a0));                  /* 0x0B5786 move.b (a0),(a2)+ */
    wr8(m, a2++, rd8(m, a0 + 2u));             /* 0x0B5788 move.b $2(a0),(a2)+ */
    wr8(m, a2++, rd8(m, a0 + 3u));             /* 0x0B578C move.b $3(a0),(a2)+ */
    wr8(m, a2++, rd8(m, a0 + 4u));             /* 0x0B5790 move.b $4(a0),(a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);              /* 0x0B5794 bsr.w $b55ea */
    sB55EA(m, r);

    a2 = a5 + 0x7122u;                         /* 0x0B5798 lea.l $7122(a5),a2 */
    wr16(m, a2, 0x068Eu); a2 += 2u;            /* 0x0B579C move.w #$68e,(a2)+ */
    wr8(m, a2++, rd8(m, a0));                  /* 0x0B57A0 move.b (a0),(a2)+ */
    wr8(m, a2++, rd8(m, a0 + 2u));             /* 0x0B57A2 move.b $2(a0),(a2)+ */
    wr8(m, a2++, rd8(m, a0 + 5u));             /* 0x0B57A6 move.b $5(a0),(a2)+ */
    wr8(m, a2++, rd8(m, a0 + 1u));             /* 0x0B57AA move.b $1(a0),(a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);              /* 0x0B57AE bsr.w $b55ea */
    sB55EA(m, r);

    a2 = rd32(m, r->a[7]);                     /* 0x0B57B2 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));               /* 0x0B57B4 move.b $5(a0),(a2) */
    r->a[7] += 4u;                             /* 0x0B57B8 rts */
    return 0;
}

/* 0x0B562A: queue service. Three byte flags can short-circuit it; otherwise it
 * runs the dispatcher at 0x0B563E with the word argument at A7+4, which picks a
 * handler out of the ROM word table at 0x0B568E for the queue byte at
 * *(*(A5+0x709C) + arg*4). */
static int h0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) { /* 0x0B562A tst.b -$5d1c(a5) ; bmi 0x0B563E
                                                 * (the two flags below are never
                                                 * tested by the captures: this byte
                                                 * is 0xFF in all 7) */
        if (rd8(m, a5 - 0x5D50u) == 0u) {       /* 0x0B5630 tst.b -$5d50(a5) ; beq 0x0B563C */
            r->a[7] += 4u;                      /* 0x0B563C rts */
            return 0;
        }
        if (rd8(m, a5 - 0x5CF7u) == 0u) {       /* 0x0B5636 tst.b -$5cf7(a5) ; bne 0x0B563E */
            r->a[7] += 4u;                      /* 0x0B563C rts */
            return 0;
        }
    }

    /* 0x0B563E: dispatcher (the A7+4 word is 0x31 from 0x03AD90) */
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) { /* 0x0B563E..0x0B5642 bmi 0x0B563C */
        r->a[7] += 4u;                          /* 0x0B563C rts */
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;                         /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */

    if (rd8(m, a5 + 0x70A0u) != 0u) goto out;   /* 0x0B5648..0x0B564C bne 0x0B5688 */
    cmd = (int16_t)rd16(m, sp + 4u);            /* 0x0B564E move.w $1c(a7),d0 */
    if (cmd < 0) goto out;                      /* 0x0B5652 bmi 0x0B5688 */
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);    /* 0x0B5654 move.w $b5eb4.l,d2 */
    if (cmd > max_cmd) goto out;                /* 0x0B565A..0x0B565C bgt 0x0B5688 */

    a1 = 0x00C00000u;                           /* 0x0B565E lea.l $c00000.l,a1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0B5664..0x0B5668 move.w $480(a1),d1 ; lsr.w #1,d1 */
    a0 = rd32(m, a5 + 0x709Cu);                 /* 0x0B566A movea.l $709c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4)); /* 0x0B566E movea.l (a0,d0.w*4),a0 */
    op = rd8(m, a0++);                          /* 0x0B5672..0x0B5674 moveq #0,d0 ; move.b (a0)+,d0 */
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u); /* 0x0B5676 move.w $b568e(pc,d0.w),d0 */

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);               /* 0x0B567E jsr $b568e(pc,d0.w) */
    if ((uint32_t)(0x000B568Eu + (int32_t)off) != 0x000B574Eu) {
        return -1;                              /* 0x0B5698/0x0B57BA/0x0B57D0 handlers not modelled */
    }
    sB574E(m, r);

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                   /* 0x0B5682 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                   /* 0x0B5684 move.w d1,$480(a1) */

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2; /* 0x0B5688 movem.l (a7)+,d0-d2/a0-a2 */
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;                          /* 0x0B568C rts */
    return 0;
}

/* 0x3A3B8: allocate a 0x180-byte slot (first free of the 48 at 0x414208 going
 * up, or of those at 0x418A08 going down, chosen by the toggle byte at
 * A5+0x6209), seed it from D3 and the ROM pointer table at 0x3904C + D3.w*4.
 * Returns 1 (Z=0) if a slot was found, 0 otherwise; D7 is restored. */
static int h3A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = r->d[3], d7 = r->d[7];
    uint32_t a1, a5 = r->a[5];
    uint8_t t;
    int i, found = 0;

    push_long(m, r, d7);                              /* 0x03A3B8 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x6209u);               /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, t);
    if ((t & 0x80u) != 0u) {                          /* 0x03A3BE bmi 0x3A3DE */
        a1 = 0x418A08u;                               /* 0x03A3DE lea $418a08.l,a1 */
        d7 = 0x2Fu;                                   /* 0x03A3E4 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {
            a1 -= 0x180u;                             /* 0x03A3E8 lea -$180(a1),a1 */
            if (rd16(m, a1) == 0u) {                  /* 0x03A3EC tst.w (a1) ; beq */
                found = 1;
                break;
            }
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;     /* 0x03A3F0 dbra */
        }
    } else {
        a1 = 0x414208u;                               /* 0x03A3C0 lea $414208.l,a1 */
        d7 = 0x2Fu;                                   /* 0x03A3C6 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {
            if (rd16(m, a1) == 0u) {                  /* 0x03A3CA tst.w (a1) ; beq */
                found = 1;
                break;
            }
            a1 += 0x180u;                             /* 0x03A3CE lea $180(a1),a1 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;     /* 0x03A3D2 dbra */
        }
    }
    if (found) {
        wr16(m, a1, d3 & 0xFFFFu);                    /* 0x03A3FC move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu) * 4u));
                                                      /* 0x03A3FE move.l tbl(pc,d3.w*4),$4(a1) */
        wr32(m, a1 + 8u, r->d[0]);                    /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                 /* 0x03A40C */
        wr32(m, a1 + 0x3Cu, 0u);                      /* 0x03A410 */
        wr16(m, a1 + 0x34u, 0u);                      /* 0x03A414 */
        wr16(m, a1 + 0x3Au, 0u);                      /* 0x03A418 */
        wr16(m, a1 + 0x24u, 0x07FFu);                 /* 0x03A41C */
        wr16(m, a1 + 0x26u, 0x07FFu);                 /* 0x03A422 */
    }
    d7 = rd32(m, r->a[7]);                            /* 0x03A428 move.l (a7)+,d7 */
    r->d[7] = d7;
    r->a[7] = sp + 4u;                                /* rts pops the jsr return address */
    if (!found) {
        r->a[1] = 0u;                                 /* 0x03A3D8/0x03A3F6 suba.l a1,a1 */
        return 0;                                     /* tst.l a1 -> Z=1 */
    }
    r->a[1] = a1;
    return 1;                                         /* tst.l a1 -> Z=0 */
}

/* 0x3ADDE: spawn block. D7 bit 5 selects the pass that also reads a second
 * byte out of the bit stream; either way the two low bits of D7 byte 2 pick
 * one of the four handler pointers at 0x3AE70, a record is allocated with
 * D3 = 10, A4+0x18..0x20 is copied into it, and the tail at 0x3AE34 runs
 * (that tail is the separate entry Gl_03AE34 in gl_auto.h). Entered with the
 * jsr return address on the stack: this helper pops it or leaves it for
 * Gl_03AE34, exactly as the ROM's own rts does. */
static int h3ADDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, a4 = r->a[4];
    uint32_t d4 = r->d[4], d5 = r->d[5], d7 = r->d[7];

    if ((d7 & 0x0020u) == 0u) {                       /* 0x03ADDE btst.b #$5,d7 ; beq */
        return Gl_03AE34(m, r);                       /* 0x03AE34 */
    }
    r->d[0] = rd32(m, a4 + 8u);                       /* 0x03ADE4 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 12u);
    r->d[2] = rd32(m, a4 + 16u);
    r->d[3] = 0x0Cu;                                  /* 0x03ADEA moveq #$c,d3 */
    push_long(m, r, d4);                              /* 0x03ADEC move.l d4,-(a7) */
    d4 = 0u;                                          /* 0x03ADEE moveq #$0,d4 */
    d4 = (d4 & 0xFFFFFF00u) | rd8(m, a4 + 0x47u);     /* 0x03ADF0 move.b $47(a4),d4 */
    d7 = ror32(d7, 8u);                               /* 0x03ADF4 ror.l #$8,d7 */
    r->d[7] = d7;
    d4 = (d4 & 0xFFFFFF00u) | (d7 & 0xFFu);           /* 0x03ADF6 move.b d7,d4 */
    d4 = (d4 & 0xFFFFFF00u) | (d4 & 0x3Fu);           /* 0x03ADF8 andi.b #$3f,d4 */
    d5 = (d5 & 0xFFFFFF00u) | (d4 & 0xFFu);           /* 0x03ADFC move.b d4,d5 */
    d5 = (d5 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((int8_t)(d5 & 0xFFu) >> 1);
                                                      /* 0x03ADFE asr.b #$1,d5 */
    d4 = (d4 & 0xFFFFFF00u) | ((d4 + d5) & 0xFFu);    /* 0x03AE00 add.b d5,d4 */
    d4 = (d4 & 0xFFFFFF00u) | ((d4 - 0x2Fu) & 0xFFu); /* 0x03AE02 subi.b #$2f,d4 */
    if ((d7 & 0x80000000u) != 0u) {                   /* 0x03AE06 tst.l d7 ; bpl 0x3AE0E skips the add */
        d4 = (d4 & 0xFFFFFF00u) | ((d4 + 0x80u) & 0xFFu); /* 0x03AE0A addi.b #$80,d4 */
    }
    d4 = (d4 & 0xFFFF0000u) | ((d4 << 8) & 0xFFFFu);  /* 0x03AE0E lsl.w #$8,d4 */
    d7 = ror32(d7, 8u);                               /* 0x03AE10 ror.l #$8,d7 */
    r->d[7] = d7;
    d4 = (d4 & 0xFFFFFF00u) | (d7 & 0xFFu);           /* 0x03AE12 move.b d7,d4 */
    d4 = (d4 & 0xFFFFFF00u) | (d4 & 0x1Fu);           /* 0x03AE14 andi.b #$1f,d4 */
    d4 = (d4 & 0xFFFFFF00u) | ((d4 - 0x10u) & 0xFFu); /* 0x03AE18 subi.b #$10,d4 */
    r->d[4] = d4;
    r->d[5] = d5;
    push_long(m, r, 0x03AE22u);                       /* 0x03AE1C jsr $3a3b8.l */
    h3A3B8(m, r);
    d4 = rd32(m, r->a[7]);                            /* 0x03AE22 move.l (a7)+,d4 */
    r->a[7] += 4u;
    r->d[4] = d4;
    a1 = r->a[1];
    if (a1 == 0u) {                                   /* 0x03AE24 tst.l a1 ; beq 0x3AE6E */
        r->a[7] += 4u;                                /* 0x03AE6E rts */
        return 0;
    }
    r->d[0] = rd32(m, a4 + 0x18u);                    /* 0x03AE28 movem.l $18(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[2] = rd32(m, a4 + 0x20u);
    wr32(m, a1 + 0x18u, r->d[0]);                     /* 0x03AE2E movem.l d0-d2,$18(a1) */
    wr32(m, a1 + 0x1Cu, r->d[1]);
    wr32(m, a1 + 0x20u, r->d[2]);
    return Gl_03AE34(m, r);                           /* 0x03AE34 falls through */
}

int Gl_03AD90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d4, d6, d7;
    uint16_t w;
    int rc;

    r->a[7] -= 2u;                                    /* 0x03AD90 move.w #$31,-(a7) */
    wr16(m, r->a[7], 0x0031u);
    push_long(m, r, 0x03AD9Au);                       /* 0x03AD94 jsr $b562a.l */
    rc = h0B562A(m, r);
    if (rc < 0) return -1;                            /* dispatcher handler not modelled */
    r->a[7] += 2u;                                    /* 0x03AD9A addq.l #$2,a7 */
    wr32(m, a4 + 0x10u, 0u);                          /* 0x03AD9C clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                          /* 0x03ADA0 clr.l $20(a4) */
    r->a[7] -= 2u;                                    /* 0x03ADA4 move.w d6,-(a7) */
    wr16(m, r->a[7], r->d[6] & 0xFFFFu);
    w = (uint16_t)(rd16(m, a5 + 0x6218u) - 1u);       /* 0x03ADA6 subq.w #$1,$6218(a5) */
    wr16(m, a5 + 0x6218u, w);
    if ((w & 0x8000u) != 0u) {                        /* 0x03ADAA bpl.w $3add4 */
        /* countdown underflowed into 0x8000-0xFFFF: reseed it and spawn */
        d6 = (r->d[6] & 0xFFFF0000u) | (rd16(m, a4 + 2u) & 0x001Fu);
                                                      /* 0x03ADAE move.w $2(a4),d6 */
        r->d[6] = d6;                                 /* 0x03ADB2 andi.w #$1f,d6 */
        d7 = rd32(m, a5 - 0x7F0Au);                   /* 0x03ADB6 move.l -$7f0a(a5),d7 */
        d7 = ror32(d7, d6 & 0x3Fu);                   /* 0x03ADBA ror.l d6,d7 */
        r->d[7] = d7;
        d0 = (r->d[0] & 0xFFFF0000u) | (d7 & 0xFFFFu);/* 0x03ADBC move.w d7,d0 */
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x0007u);     /* 0x03ADBE andi.w #$7,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + 4u);
                                                      /* 0x03ADC2 addq.w #$4,d0 */
        r->d[0] = d0;
        wr16(m, a5 + 0x6218u, d0 & 0xFFFFu);          /* 0x03ADC4 move.w d0,$6218(a5) */
        d4 = ror32(r->d[4], 8u);                      /* 0x03ADC8 ror.l #$8,d4 */
        d4 &= 0xFF000000u;                            /* 0x03ADCA andi.l #$ff000000,d4 */
        r->d[4] = d4;
        push_long(m, r, 0x03ADD4u);                   /* 0x03ADD0 jsr $3adde(pc) */
        rc = h3ADDE(m, r);
        if (rc < 0) return -1;
    }
    /* 0x03ADD4 move.w (a7)+,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr8(m, a4 + 0x40u, r->d[6] & 0xFFu);              /* 0x03ADD6 move.b d6,$40(a4) */
    return Gl_03B4A8(m, r);                           /* 0x03ADDA bra.w $3b4a8 */
}
