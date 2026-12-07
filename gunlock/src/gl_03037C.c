/* ROM 0x03037C: check available player lock-on slots and acquire lock on target */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400) */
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

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA */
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
        /* 0x0B576A (no capture reaches it yet, not counted) */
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

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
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
            rd8(m, a5 - 0x5CF7u) == 0u) {               /* 0x0B5636 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;                              /* 0x0B563C rts */
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {         /* 0x0B563E (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];                                       /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {                   /* 0x0B5648 (no capture reaches it yet, not counted) */
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);                    /* 0x0B564E move.w $1c(a7), d0 */
    if (cmd < 0) {                                      /* 0x0B5652 (no capture reaches it yet, not counted) */
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);            /* 0x0B5654 move.w $b5eb4.l, d2 */
    if (cmd > max_cmd) {                                /* 0x0B565A (no capture reaches it yet, not counted) */
        goto out;
    }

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

int Gl_03037C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->d[1];
    uint16_t d1w;
    uint16_t d0w, d4w;
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint16_t popped;

    d1w = (uint16_t)d1;                                 /* 0x03037C rol.w #$8, d1 */
    d1w = (uint16_t)((d1w << 8) | (d1w >> 8));
    d1 = (d1 & 0xFFFF0000u) | d1w;

    d4w = (uint16_t)(d1 & 0x0Fu);                       /* 0x03037E..0x030380 */
    d0w = rd16(m, 0x0003041Au + (uint32_t)d4w * 2u);    /* 0x030384 move.w $94(pc, d4.w*2), d0 */

    d4w = (uint16_t)((d1 & 0xF0u) >> 4);                /* 0x03038A..0x030390 */
    d0w = (uint16_t)(d0w + rd16(m, 0x0003041Au + (uint32_t)d4w * 2u)); /* 0x030392 */

    d1 = (d1 << 8) | (d1 >> 24);                        /* 0x030398 rol.l #$8, d1 */
    r->d[1] = d1;

    d4w = (uint16_t)(d1 & 0x0Fu);                       /* 0x03039A..0x03039C */
    d0w = (uint16_t)(d0w + rd16(m, 0x0003041Au + (uint32_t)d4w * 2u)); /* 0x0303A0 */

    d4w = (uint16_t)((d1 & 0xF0u) >> 4);                /* 0x0303A6..0x0303AC */
    r->d[4] = set_word(r->d[4], d4w);
    d0w = (uint16_t)(d0w + rd16(m, 0x0003041Au + (uint32_t)d4w * 2u)); /* 0x0303AE */

    r->d[0] = (uint32_t)d0w * 0x00E0u;                  /* 0x0303B4 mulu.w #$e0, d0 */
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);           /* 0x0303B8 subq.w #$1, d0 */
    d0w = (uint16_t)(d0w - (uint16_t)r->d[2]);          /* 0x0303BA sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {                            /* 0x0303BC (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                  /* 0x0303BE rts */
        return 0;
    }

    d4w = (uint16_t)(rd16(m, a2 + 0x8Eu) - 1u);         /* 0x0303C0..0x0303C4 */
    r->d[4] = set_word(r->d[4], d4w);
    if ((int16_t)d4w < 0) {                             /* 0x0303C6 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                  /* 0x0303E2 rts */
        return 0;
    }
    if (d4w > 7u) {                                     /* 0x0303C8 cmpi.w #$7, d4 ; bls.b $303d0 */
        d4w = 7u;                                       /* 0x0303CE moveq #$7, d4 */
        r->d[4] = 7u;
    }

    push_word(m, r, d4w);                               /* 0x0303D0 move.w d4, -(a7) */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);        /* 0x0303D2 swap d4 */
    popped = rd16(m, r->a[7]);                          /* 0x0303D4 move.w (a7)+, d4 */
    r->a[7] += 2u;
    d4w = popped;
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        if (rd16(m, a1) == 0u) {                        /* 0x0303D6 tst.w (a1) ; beq.b $303e4 */
            break;
        }
        a1 += 0x1C0u;                                   /* 0x0303DA lea.l $1c0(a1), a1 */
        r->a[1] = a1;
        d4w = (uint16_t)(d4w - 1u);                     /* 0x0303DE dbra d4, $303d6 */
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w == 0xFFFFu) {
            r->a[7] += 4u;                              /* 0x0303E2 (no capture reaches it yet, not counted) */
            return 0;
        }
    }

    a1 -= 0x30u;                                        /* 0x0303E4 lea.l -$30(a1), a1 */
    r->a[1] = a1;
    d4w = (uint16_t)(-(int16_t)d4w);                    /* 0x0303E8 neg.w d4 */
    r->d[4] = set_word(r->d[4], d4w);
    push_word(m, r, d4w);                               /* 0x0303EA move.w d4, -(a7) */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);        /* 0x0303EC swap d4 */
    popped = rd16(m, r->a[7]);                          /* 0x0303EE add.w (a7)+, d4 */
    r->a[7] += 2u;
    d4w = (uint16_t)((uint16_t)r->d[4] + popped);
    r->d[4] = set_word(r->d[4], d4w);

    wr8(m, a0, (uint8_t)(rd8(m, a0) | (1u << (d4w & 7u)))); /* 0x0303F0 bset.b d4, (a0) */
    wr8(m, a0 + 1u, 6u);                                /* 0x0303F2 move.b #$6, $1(a0) */
    wr16(m, a1 + 0x30u, 0x00F0u);                       /* 0x0303F8 move.w #$f0, $30(a1) */
    wr32(m, a1 + 0x34u, a0);                            /* 0x0303FE move.l a0, $34(a1) */
    wr16(m, a1 + 0x32u, rd16(m, a2 + 0x8Cu));           /* 0x030402 move.w $8c(a2), $32(a1) */
    wr16(m, a2 + 0x8Cu, (uint16_t)(rd16(m, a2 + 0x8Cu) + 1u)); /* 0x030408 addq.w #$1, $8c(a2) */

    push_word(m, r, 0x001Bu);                           /* 0x03040C move.w #$1b, -(a7) */
    push_long(m, r, 0x00030416u);                       /* 0x030410 jsr $b562a.l */
    if (sGl_0B562A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                      /* 0x030416 addq.l #$2, a7 */
    r->a[7] += 4u;                                      /* 0x030418 rts */
    return 0;
}
