/* ROM 0x03BB74: negate D0/D1/D3/D4, bias D4/D5 by A5-0x2954/A5-0x2950, apply position/velocity to the child slot in A1, store A3 at A4+0x64, and loop back into the 0x03BADC debris script interpreter. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400). */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;                    /* 0x0B55EA lea.l $7122(a5), a2 */
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);                         /* 0x0B55EE..0x0B55F0 moveq #0,d0 ; move.b (a2)+, d0 */
    uint16_t d0 = (uint16_t)(cnt - 1u);                 /* 0x0B55F6 subq.w #1, d0 */

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);            /* 0x0B55F2 move.b d0, (a1, d1.w) */
    goto step;                                          /* 0x0B55F8 bra.b $b55fe */
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++)); /* 0x0B55FA move.b (a2)+, (a1, d1.w) */
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);           /* 0x0B55FE..0x0B5600 addq.w #1, d1 ; andi.w #$3ff, d1 */
        if (d0-- == 0u) {                               /* 0x0B5604 dbra d0, $b55fa */
            break;
        }
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B5608 rts */
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA. */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);                            /* 0x0B574E..0x0B5750 */
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3); /* 0x0B5752..0x0B5756 */
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u)); /* 0x0B5758 */
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off; /* 0x0B575C pea $7075(a5, d0.w) */
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);                                  /* 0x0B5762 move.b $7075(a5, d0.w), d0 */
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {                                    /* 0x0B5768 beq.b $b577e */
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;                                  /* 0x0B577E lea.l $7122(a5), a2 */
    wr16(m, a2, 0x068Du); a2 += 2u;                     /* 0x0B5782 move.w #$68d, (a2)+ */
    wr8(m, a2++, rd8(m, a0));                           /* 0x0B5786 move.b (a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 2u));                      /* 0x0B5788 move.b $2(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 3u));                      /* 0x0B578C move.b $3(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 4u));                      /* 0x0B5790 move.b $4(a0), (a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);                       /* 0x0B5794 bsr.w $b55ea */
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;                                  /* 0x0B5798 lea.l $7122(a5), a2 */
    wr16(m, a2, 0x068Eu); a2 += 2u;                     /* 0x0B579C move.w #$68e, (a2)+ */
    wr8(m, a2++, rd8(m, a0));                           /* 0x0B57A0 move.b (a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 2u));                      /* 0x0B57A2 move.b $2(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 5u));                      /* 0x0B57A6 move.b $5(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 1u));                      /* 0x0B57AA move.b $1(a0), (a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);                       /* 0x0B57AE bsr.w $b55ea */
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);                              /* 0x0B57B2 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));                        /* 0x0B57B4 move.b $5(a0), (a2) */
    r->a[7] += 4u;                                      /* 0x0B57B8 rts */
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM. */
static int Hw_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {         /* 0x0B562A tst.b -$5d1c(a5) ; bmi.b $b563e */
        if (rd8(m, a5 - 0x5D50u) == 0u ||               /* 0x0B5630 tst.b -$5d50(a5) ; beq.b $b563c */
            rd8(m, a5 - 0x5CF7u) == 0u) {               /* 0x0B5636 tst.b -$5cf7(a5) ; bne.b $b563e */
            r->a[7] += 4u;                              /* 0x0B563C rts */
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {         /* 0x0B563E tst.b -$7f5c(a5) ; bmi.b $b563c */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];                                       /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u)                    /* 0x0B5648 tst.b $70a0(a5) ; bne.b $b5688 */
        goto out;
    cmd = (int16_t)rd16(m, sp + 4u);                    /* 0x0B564E move.w $1c(a7), d0 */
    if (cmd < 0)                                        /* 0x0B5652 bmi.b $b5688 */
        goto out;
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);            /* 0x0B5654 move.w $b5eb4.l, d2 */
    if (cmd > max_cmd)                                  /* 0x0B565A cmp.w d2, d0 ; bgt.b $b5688 */
        goto out;

    a1 = 0x00C00000u;                                   /* 0x0B565E lea.l $c00000.l, a1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);         /* 0x0B5664..0x0B5668 */
    a0 = rd32(m, a5 + 0x709Cu);                         /* 0x0B566A movea.l $709c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));    /* 0x0B566E movea.l (a0, d0.w*4), a0 */
    op = rd8(m, a0++);                                  /* 0x0B5672..0x0B5674 moveq #0, d0 ; move.b (a0)+, d0 */
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u); /* 0x0B5676 */

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);                       /* 0x0B567E jsr $b568e(pc, d0.w) */
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
    } else {
        return -1;                                      /* 0x0B568E (no capture reaches it yet, not counted) */
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                           /* 0x0B5682 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1);                           /* 0x0B5684 move.w d1, $480(a1) */

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;     /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;                                  /* 0x0B568C rts */
    return 0;
}

/* 0x03A606 (no capture reaches it yet, not counted): allocate one object slot. */
static void Alloc_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    int found = 0;

    push_long(m, r, r->d[7]);                      /* 0x03A606 move.l d7,-(a7) */
    wr8(m, a5 + 0x620Du, (uint8_t)~rd8(m, a5 + 0x620Du)); /* 0x03A608 not.b $620d(a5) */

    if ((int8_t)rd8(m, a5 + 0x620Du) < 0) {        /* 0x03A60C bmi.b $3a62c */
        a1 = 0x41DE08u;                            /* 0x03A62C lea.l $41de08.l,a1 */
        d7 = 0x002Fu;                              /* 0x03A632 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x80u;                           /* 0x03A636 lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A63A tst.w (a1) ; beq */
            d7--;                                  /* 0x03A63E dbra */
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x41C608u;                            /* 0x03A60E lea.l $41c608.l,a1 */
        d7 = 0x002Fu;                              /* 0x03A614 move.w #$2f,d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A618 tst.w (a1) ; beq */
            a1 += 0x80u;                           /* 0x03A61C lea.l $80(a1),a1 */
            d7--;                                  /* 0x03A620 dbra */
            if (d7 == 0xFFFFu)
                break;
        }
    }

    if (!found) {
        r->d[7] = rd32(m, r->a[7]);                /* 0x03A624/0x03A642 move.l (a7)+,d7 */
        r->a[7] += 4u;
        r->a[1] = 0u;                              /* 0x03A626/0x03A644 suba.l a1,a1 */
        r->a[7] += 4u;                             /* 0x03A648/0x03A62A rts */
        return;
    }

    wr16(m, a1 + 0x00u, (uint16_t)r->d[3]);        /* 0x03A64A move.w d3,(a1) */
    /* 0x03A64C move.l $ee66(a16,d3.w*4),$4(a1) -- table base 0x394B4 */
    wr32(m, a1 + 0x04u, rd32(m, 0x394B4u + (r->d[3] & 0xFFu) * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                  /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                  /* 0x03A65A move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                       /* 0x03A65E clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                       /* 0x03A662 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                       /* 0x03A666 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                  /* 0x03A66A move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                  /* 0x03A670 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                                  /* 0x03A678 tst.l a1 */
    r->a[7] += 4u;                                 /* 0x03A67A rts */
}

int Gl_03BB74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t ptr, h;
    uint16_t v;
    int8_t sb;

    r->d[0] = 0u - r->d[0];                        /* 0x03BB74 neg.l d0 */
    r->d[1] = 0u - r->d[1];                        /* 0x03BB76 neg.l d1 */
    r->d[3] = 0u - r->d[3];                        /* 0x03BB78 neg.l d3 */
    r->d[4] = 0u - r->d[4];                        /* 0x03BB7A neg.l d4 */

    /* 0x03BB7C bra.b $3bb88 */
    r->d[4] -= rd32(m, a5 - 0x2954u);              /* 0x03BB88 sub.l -$2954(a5),d4 */
    r->d[5] -= rd32(m, a5 - 0x2950u);              /* 0x03BB8C sub.l -$2950(a5),d5 */

apply:
    wr32(m, r->a[1] + 0x08u, rd32(m, r->a[1] + 0x08u) + r->d[0]); /* 0x03BB90 add.l d0,$8(a1) */
    wr32(m, r->a[1] + 0x0Cu, rd32(m, r->a[1] + 0x0Cu) + r->d[1]); /* 0x03BB94 add.l d1,$c(a1) */
    wr32(m, r->a[1] + 0x10u, rd32(m, r->a[1] + 0x10u) + r->d[2]); /* 0x03BB98 add.l d2,$10(a1) */
    wr32(m, r->a[1] + 0x18u, r->d[3]);             /* 0x03BB9C movem.l d3-d5,$18(a1) */
    wr32(m, r->a[1] + 0x1Cu, r->d[4]);
    wr32(m, r->a[1] + 0x20u, r->d[5]);
    wr32(m, a4 + 0x64u, r->a[3]);                  /* 0x03BBA2 move.l a3,$64(a4) */

loop:                                              /* 0x03BBA6 bra.w $3badc */
    /* 0x03BADC move.b ([$64,a4]),$68(a4) */
    ptr = rd32(m, a4 + 0x64u);
    sb = (int8_t)rd8(m, ptr);
    wr8(m, a4 + 0x68u, (uint8_t)sb);
    if (sb == 0)                                   /* 0x03BAE4 beq.b $3bb18 */
        goto at_3BB18;
    if (rd8(m, a4 + 0x68u) != 0xFFu)               /* 0x03BAE6 cmpi.b #$ff,$68(a4) ; bne.b $3bb10 */
        goto at_3BB10;

    v = rd8(m, ptr + 1u);                          /* 0x03BAEE move.b ([$64,a4],$1),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | v;
    if (v == 0xFFu) {                              /* 0x03BAF6 cmpi.b #$ff,d0 ; beq.b $3baa2 */
        wr16(m, a4, 0u);                           /* 0x03BAA2 clr.w (a4) */
        r->a[7] += 4u;                             /* 0x03BAA4 rts */
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;         /* 0x03BAFC andi.w #$ff,d0 */
    push_word(m, r, (uint16_t)r->d[0]);            /* 0x03BB00 move.w d0,-(a7) */
    push_long(m, r, 0x03BB08u);                    /* 0x03BB02 jsr $b562a.l */
    if (Hw_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                 /* 0x03BB08 addq.l #$2,a7 */
    wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 2u); /* 0x03BB0A addq.l #$2,$64(a4) */
    goto loop;                                     /* 0x03BB0E bra.b $3badc */

at_3BB10:
    {
        uint8_t c = (uint8_t)(rd8(m, a4 + 0x68u) - 1u); /* 0x03BB10 subq.b #1,$68(a4) */
        wr8(m, a4 + 0x68u, c);
        if ((int8_t)c >= 0) {                      /* 0x03BB14 bmi.b $3bb18 */
            r->a[7] += 4u;                         /* 0x03BB16 rts */
            return 0;
        }
    }

at_3BB18:
    r->a[3] = rd32(m, a4 + 0x64u);                 /* 0x03BB18 movea.l $64(a4),a3 */
    {   /* 0x03BB1C movem.l ([$60,a4]),d0-d2 */
        uint32_t p = rd32(m, a4 + 0x60u);
        r->d[0] = rd32(m, p);
        r->d[1] = rd32(m, p + 4u);
        r->d[2] = rd32(m, p + 8u);
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[3]); /* 0x03BB24 move.w (a3)+,d3 */
    r->a[3] += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[3] & 0xFFu); /* 0x03BB26 andi.w #$ff,d3 */
    r->d[4] = rd32(m, a4 + 0x40u);                 /* 0x03BB2A move.l $40(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, r->a[3]); /* 0x03BB2E move.w (a3)+,d4 */
    r->a[3] += 2u;
    push_long(m, r, 0x03BB36u);                    /* 0x03BB30 jsr $3a606.l */
    Alloc_03A606(m, r);
    if (r->a[1] == 0u) {                           /* 0x03BB36 bne.b $3bb42 */
        r->a[3] += 0x0Cu;                          /* 0x03BB38 lea.l $c(a3),a3 */
        wr32(m, a4 + 0x64u, r->a[3]);              /* 0x03BB3C move.l a3,$64(a4) */
        goto loop;                                 /* 0x03BB40 bra.b $3badc */
    }

    /* 0x03BB42 movem.w (a3)+,d0-d5 (sign extended) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[4] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[0] = r->d[0] << 8;   /* 0x03BB46 ext.l d0 ; 0x03BB48 asl.l #8,d0 */
    r->d[1] = r->d[1] << 8;   /* 0x03BB4A ext.l d1 ; 0x03BB4C asl.l #8,d1 */
    r->d[2] = r->d[2] << 8;   /* 0x03BB4E ext.l d2 ; 0x03BB50 asl.l #8,d2 */

    /* 0x03BB58 jmp ([$6c,a4]) */
    h = rd32(m, a4 + 0x6Cu);
    if (h == 0x3BB5Eu) {                           /* neg.l d0/d1/d3/d4 */
        r->d[0] = 0u - r->d[0];
        r->d[1] = 0u - r->d[1];
        r->d[3] = 0u - r->d[3];
        r->d[4] = 0u - r->d[4];
    } else if (h == 0x3BB68u) {                    /* neg.l d0/d3 */
        r->d[0] = 0u - r->d[0];
        r->d[3] = 0u - r->d[3];
    } else if (h == 0x3BB6Eu) {                    /* neg.l d1/d4 */
        r->d[1] = 0u - r->d[1];
        r->d[4] = 0u - r->d[4];
    } else if (h == 0x3BB74u) {                    /* neg.l d0/d1/d3/d4 then bias */
        r->d[0] = 0u - r->d[0];
        r->d[1] = 0u - r->d[1];
        r->d[3] = 0u - r->d[3];
        r->d[4] = 0u - r->d[4];
        r->d[4] -= rd32(m, a5 - 0x2954u);
        r->d[5] -= rd32(m, a5 - 0x2950u);
    } else if (h == 0x3BB7Eu) {                    /* neg.l d0/d3 then bias */
        r->d[0] = 0u - r->d[0];
        r->d[3] = 0u - r->d[3];
        r->d[4] -= rd32(m, a5 - 0x2954u);
        r->d[5] -= rd32(m, a5 - 0x2950u);
    } else if (h == 0x3BB84u) {                    /* neg.l d1/d4 then bias */
        r->d[1] = 0u - r->d[1];
        r->d[4] = 0u - r->d[4];
        r->d[4] -= rd32(m, a5 - 0x2954u);
        r->d[5] -= rd32(m, a5 - 0x2950u);
    } else if (h == 0x3BB88u) {
        r->d[4] -= rd32(m, a5 - 0x2954u);
        r->d[5] -= rd32(m, a5 - 0x2950u);
    } else if (h != 0x3BB90u) {
        return -1;
    }
    goto apply;
}
