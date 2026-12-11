/* ROM 0x0269E4: bump / arm the effect-slot count word at A5-0x34EC+0x82 and
 * jump into one of the two tails of 0x00269AE, which push a sound id (9 or 8)
 * and call the sound command dispatcher 0x0B562A. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy a message buffer at A5+0x7122 (byte 0 = length: that many
 * bytes follow it) to the sound DPRAM at A1 + D1.w, wrapping D1.w at 0x400. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r, uint32_t a1, uint16_t *d1w)
{
    uint32_t a2 = r->a[5] + 0x7122u;                /* 0x0B55EA lea $7122(a5),a2 */
    uint16_t d1 = *d1w;
    uint16_t d0w = rd8(m, a2);                      /* 0x0B55EE moveq #0,d0 ; 0x0B55F0 move.b (a2)+,d0 */
    a2 += 1u;

    wr8(m, a1 + d1, (uint8_t)d0w);                  /* 0x0B55F2 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                     /* 0x0B55F6 subq.w #$1,d0 */
    d1 = (uint16_t)(d1 + 1u) & 0x03FFu;             /* 0x0B55FE addq.w #$1,d1 ; 0x0B5600 andi.w #$3ff,d1 */
    d0w = (uint16_t)(d0w - 1u);                     /* 0x0B5604 dbra d0,$b55fa */
    while (d0w != 0xFFFFu) {
        wr8(m, a1 + d1, rd8(m, a2));                /* 0x0B55FA move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
        d1 = (uint16_t)(d1 + 1u) & 0x03FFu;         /* 0x0B55FE..0x0B5600 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0B5604 dbra */
    }
    *d1w = d1;
    r->a[7] += 4u;                                  /* 0x0B5608 rts */
}

/* ROM 0x0B562A: sound command dispatcher. Only the opcode-2 handler reached by
 * the captured calls is modelled; other opcodes return -1. */
static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, a2, a0, d0;
    uint16_t d1, arg;

    /* 0x0B562A tst.b -$5d1c(a5) ; 0x0B562E bmi.b $b563e */
    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {
        /* 0x0B5630 tst.b -$5d50(a5) ; 0x0B5634 beq.b $b563c ;
         * 0x0B5636 tst.b -$5cf7(a5) ; 0x0B563A bne.b $b563e */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;                          /* 0x0B563C rts */
            return 0;
        }
    }
    /* 0x0B563E tst.b -$7f5c(a5) ; 0x0B5642 bmi.b $b563c */
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;                              /* 0x0B563C rts */
        return 0;
    }

    /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x0B5648 tst.b $70a0(a5) ; 0x0B564C bne.b $b5688 */
    arg = rd16(m, r->a[7] + 0x1Cu);                 /* 0x0B564E move.w $1c(a7),d0 (stack word arg) */
    if (rd8(m, a5 + 0x70A0u) != 0u || (int16_t)arg < 0) {
        goto L5688;                                 /* 0x0B5652 bmi.b $b5688 */
    }
    /* 0x0B5654 move.w $b5eb4.l,d2 ; 0x0B565A cmp.w d2,d0 ; 0x0B565C bgt.b $b5688 */
    if ((int16_t)arg > (int16_t)rd16(m, 0x00B5EB4u)) {
        goto L5688;
    }

    a1 = 0x00C00000u;                               /* 0x0B565E lea $c00000.l,a1 */
    d1 = rd16(m, a1 + 0x480u);                      /* 0x0B5664 move.w $480(a1),d1 */
    d1 = (uint16_t)(d1 >> 1);                       /* 0x0B5668 lsr.w #$1,d1 */
    a0 = rd32(m, a5 + 0x709Cu);                     /* 0x0B566A movea.l $709c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)arg * 4u);          /* 0x0B566E movea.l (a0,d0.w*4),a0 */
    d0 = rd8(m, a0);                                /* 0x0B5672 moveq #0,d0 ; 0x0B5674 move.b (a0)+,d0 */
    a0 += 1u;
    d0 = (uint16_t)rd16(m, 0x00B568Eu + (uint32_t)(uint16_t)d0 * 2u); /* 0x0B5676 move.w $b568e(pc,d0.w*2),d0 */

    if ((uint16_t)d0 != 0x00C0u) {                  /* 0x0B567E jsr $b568e(pc,d0.w) */
        /* other sound opcodes (no capture reaches them yet, not counted) */
        return -1;
    }

    /* 0x0B567E jsr $b568e(pc,d0.w) */
    push_long(m, r, 0x0B5682u);

    /* handler 0x0B574E (opcode 2) */
    d0 = (uint16_t)(rd8(m, a0) - 1u);               /* 0x0B574E moveq #0,d0 ; 0x0B5750 move.b (a0),d0 ; 0x0B5752 subi.w #$1,d0 */
    d0 = (uint16_t)(d0 << 3);                       /* 0x0B5756 asl.w #$3,d0 */
    d0 = (uint16_t)((d0 + rd8(m, a0 + 2u)) & 0x00FFu); /* 0x0B5758 add.b $2(a0),d0 */
    push_long(m, r, a5 + 0x7075u + d0);             /* 0x0B575C pea.l $7075(a5,d0.w) */
    {
        uint8_t v = rd8(m, a5 + 0x7075u + d0);      /* 0x0B5762 move.b $7075(a5,d0.w),d0 */
        if (v != 0u) {                              /* 0x0B5768 beq.b $b577e */
            a2 = a5 + 0x7122u;                      /* 0x0B576A lea $7122(a5),a2 */
            wr16(m, a2, 0x058Fu);                   /* 0x0B576E move.w #$58f,(a2)+ */
            wr8(m, a2 + 2u, rd8(m, a0));            /* 0x0B5772 move.b (a0),(a2)+ */
            wr8(m, a2 + 3u, rd8(m, a0 + 2u));       /* 0x0B5774 move.b $2(a0),(a2)+ */
            wr8(m, a2 + 4u, v);                     /* 0x0B5778 move.b d0,(a2)+ */
            push_long(m, r, 0x0B5798u);             /* 0x0B577A bsr.w $b55ea */
            s0B55EA(m, r, a1, &d1);
        }
    }

    a2 = a5 + 0x7122u;                              /* 0x0B577E lea $7122(a5),a2 */
    wr16(m, a2, 0x068Du);                           /* 0x0B5782 move.w #$68d,(a2)+ */
    wr8(m, a2 + 2u, rd8(m, a0));                    /* 0x0B5786 move.b (a0),(a2)+ */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));               /* 0x0B5788 move.b $2(a0),(a2)+ */
    wr8(m, a2 + 4u, rd8(m, a0 + 3u));               /* 0x0B578C move.b $3(a0),(a2)+ */
    wr8(m, a2 + 5u, rd8(m, a0 + 4u));               /* 0x0B5790 move.b $4(a0),(a2)+ */
    push_long(m, r, 0x0B5798u);                     /* 0x0B5794 bsr.w $b55ea */
    s0B55EA(m, r, a1, &d1);

    a2 = a5 + 0x7122u;                              /* 0x0B5798 lea $7122(a5),a2 */
    wr16(m, a2, 0x068Eu);                           /* 0x0B579C move.w #$68e,(a2)+ */
    wr8(m, a2 + 2u, rd8(m, a0));                    /* 0x0B57A0 move.b (a0),(a2)+ */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));               /* 0x0B57A2 move.b $2(a0),(a2)+ */
    wr8(m, a2 + 4u, rd8(m, a0 + 5u));               /* 0x0B57A6 move.b $5(a0),(a2)+ */
    wr8(m, a2 + 5u, rd8(m, a0 + 1u));               /* 0x0B57AA move.b $1(a0),(a2)+ */
    push_long(m, r, 0x0B57B2u);                     /* 0x0B57AE bsr.w $b55ea */
    s0B55EA(m, r, a1, &d1);

    a2 = rd32(m, r->a[7]);                          /* 0x0B57B2 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, a2, rd8(m, a0 + 5u));                    /* 0x0B57B4 move.b $5(a0),(a2) */
    r->a[7] += 4u;                                  /* 0x0B57B8 rts (pops the dispatch jsr) */

    /* 0x0B5682 add.w d1,d1 ; 0x0B5684 move.w d1,$480(a1) */
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

L5688:
    /* 0x0B5688 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                  /* 0x0B568C rts */
    return 0;
}

int Gl_0269E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4;

    push_long(m, r, r->a[4]);                       /* 0x0269E4 move.l a4,-(a7) */
    r->a[4] = r->a[5] - 0x34ECu;                    /* 0x0269E6 lea -$34ec(a5),a4 */
    a4 = r->a[4];

    if (rd16(m, a4 + 0x82u) >= 0x0500u) {           /* 0x0269EA cmpi.w #$500,$82(a4) ; 0x0269F0 bcc.b $269ce */
        wr16(m, a4 + 0x82u, 0x0500u);               /* 0x0269CE move.w #$500,$82(a4) */
        r->a[4] = rd32(m, r->a[7]);                 /* 0x0269D4 movea.l (a7)+,a4 */
        r->a[7] += 4u;
        push_word(m, r, 8u);                        /* 0x0269D6 move.w #$8,-(a7) */
        push_long(m, r, 0x0269E0u);                 /* 0x0269DA jsr $b562a.l */
        if (s0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                              /* 0x0269E0 addq.l #$2,a7 */
    } else {
        uint8_t b = (uint8_t)(rd8(m, a4 + 0x82u) + 1u); /* 0x0269AE addq.b #$1,$82(a4) */
        wr8(m, a4 + 0x82u, b);
        wr8(m, a4 + 0x83u, 0u);                     /* 0x0269B2 clr.b $83(a4) */
        wr32(m, a4 + 0xC0u, 0x000266E8u);           /* 0x0269B6 move.l #$266e8,$c0(a4) */
        r->a[4] = rd32(m, r->a[7]);                 /* 0x0269BE movea.l (a7)+,a4 */
        r->a[7] += 4u;
        push_word(m, r, 9u);                        /* 0x0269C0 move.w #$9,-(a7) */
        push_long(m, r, 0x0269CAu);                 /* 0x0269C4 jsr $b562a.l */
        if (s0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                              /* 0x0269CA addq.l #$2,a7 */
    }
    r->a[7] += 4u;                                  /* 0x0269CC / 0x0269E2 rts */
    return 0;
}
