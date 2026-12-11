/* ROM 0x05B48A: count down the spinner timer and update its motion or advance its state. */
#include "gl_auto.h"

/* ROM 0x04B6DE: move D0.w by +/-(D1.w) but stay inside [0, D2.w<<8]. */
static int sGl_04B6DE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2, d3;

    (void)m;
    d2 = (uint16_t)((uint16_t)r->d[2] << 8);               /* 0x04B6DE lsl.w #$8,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d3 = (uint16_t)(d2 - (uint16_t)r->d[0]);               /* 0x04B6E0/0x04B6E2 */
    if ((d3 & 0x8000u) != 0u)                              /* 0x04B6E4 bpl.b $4b6f0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(0u - (uint16_t)r->d[1]); /* 0x04B6E6 neg.w d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    if (((uint16_t)r->d[1] & 0x8000u) == 0u) {             /* 0x04B6F0 tst.w d1 ; 0x04B6F2 bmi */
        if (d3 <= (uint16_t)r->d[1])                       /* 0x04B6F4 ; 0x04B6F6 bls.b $4b708 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d2;        /* 0x04B708 move.w d2,d0 */
        else
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]); /* 0x04B6F8 */
    } else {
        uint16_t n1 = (uint16_t)(0u - (uint16_t)r->d[1]);  /* 0x04B6FC neg.w d1 */
        uint16_t n3 = (uint16_t)(0u - d3);                 /* 0x04B6FE neg.w d3 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | n1;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | n3;
        if (n3 <= n1)                                      /* 0x04B700 ; 0x04B702 bls.b $4b708 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d2;
        else
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)((uint16_t)r->d[0] - n1); /* 0x04B704 sub.w d1,d0 */
    }
    r->a[7] += 4u;                                         /* 0x04B706/0x04B70A rts */
    return 0;
}

/* ROM 0x05B712: shared tail - rotate the speed vector, integrate the position
 * with the physics velocities, then dispatch on $62(a4). */
static int sGl_5B712(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x05B712 move.b $68(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x70u); /* 0x05B716 move.w $70(a4),d1 */
    push_long(m, r, 0x05B720u);                            /* 0x05B71A jsr $4b638.l */
    if (Gl_04B638(m, r) < 0) return -1;
    r->d[1] = (uint32_t)(-(int32_t)r->d[1]);               /* 0x05B720 neg.l d1 */
    wr32(m, a4 + 0x88u, r->d[1]);                          /* 0x05B722 move.l d1,$88(a4) */
    r->d[1] = r->d[0];                                     /* 0x05B726 move.l d0,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au); /* 0x05B728 move.b $6a(a4),d0 */
    push_long(m, r, 0x05B732u);                            /* 0x05B72C jsr $4b638.l */
    if (Gl_04B638(m, r) < 0) return -1;
    wr32(m, a4 + 0x80u, r->d[0]);                          /* 0x05B732 movem.l d0-d1,$80(a4) */
    wr32(m, a4 + 0x84u, r->d[1]);

    r->d[0] = rd32(m, a4 + 0x8Cu);                         /* 0x05B738 move.l $8c(a4),d0 */
    if (r->d[0] == 0u) goto L_5B75C;                       /* 0x05B73C beq.w $5b75c */
    w = (uint16_t)(rd16(m, a4 + 0x76u) - 1u);              /* 0x05B740 subq.w #$1,$76(a4) */
    wr16(m, a4 + 0x76u, w);
    if ((w & 0x8000u) == 0u) goto L_5B75C;                 /* 0x05B744 bpl.w $5b75c */
    wr16(m, a4 + 0x76u, 2u);                               /* 0x05B748 move.w #$2,$76(a4) */
    r->a[1] = r->d[0];                                     /* 0x05B74E movea.l d0,a1 */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05B750 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x05B75Cu);                            /* 0x05B756 jsr $5c260.l */
    if (Gl_05C260(m, r) < 0) return -1;

  L_5B75C:
    r->d[0] = rd32(m, a4 + 0x80u);                         /* 0x05B75C movem.l $80(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[2] = rd32(m, a4 + 0x88u);
    r->d[0] = r->d[0] - rd32(m, a4 + 0x18u);               /* 0x05B762 sub.l $18(a4),d0 */
    r->d[1] = r->d[1] - rd32(m, a4 + 0x1Cu);               /* 0x05B766 sub.l $1c(a4),d1 */
    r->d[2] = r->d[2] - rd32(m, a4 + 0x20u);               /* 0x05B76A sub.l $20(a4),d2 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);           /* 0x05B76E asr.l #$3,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 3);           /* 0x05B770 asr.l #$3,d1 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 3);           /* 0x05B772 asr.l #$3,d2 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);    /* 0x05B774 add.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);    /* 0x05B778 add.l d1,$1c(a4) */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[2]);    /* 0x05B77C add.l d2,$20(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                         /* 0x05B780 movem.l $18(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[2] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);    /* 0x05B786 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);    /* 0x05B78A add.l d1,$c(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[2]);    /* 0x05B78E add.l d2,$10(a4) */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0) goto L_5BC3C;   /* 0x05B792 ; 0x05B796 bpl.w $5bc3c */
    wr32(m, a4 + 0x10u, 0u);                               /* 0x05B79A clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                               /* 0x05B79E clr.l $20(a4) */

  L_5BC3C:
    if (rd8(m, a4 + 0x64u) != 0u) goto L_5BC88;            /* 0x05BC3C ; 0x05BC40 bne.w $5bc88 */
    if (rd32(m, a4 + 0x10u) != 0u) goto L_5BC6C;           /* 0x05BC44 ; 0x05BC48 bne.b $5bc6c */
    push_long(m, r, 0x05BC50u);                            /* 0x05BC4A jsr $25632.l */
    if (Gl_025632(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x05BC50 move.w d1,d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_5BC6C;             /* 0x05BC52 beq.b $5bc6c */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[0] & 0x3FFFu);     /* 0x05BC54 andi.w #$3fff,d0 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]); /* 0x05BC58 sub.w d0,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) != 0u) return -1;                    /* 0x05BC5C bmi.w $5bece (death: no capture reaches it yet, not counted) */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) goto L_5BC6C; /* 0x05BC60 bpl.b $5bc6c */
    wr16(m, a4 + 0x3Au, 1u);                               /* 0x05BC66 move.w #$1,$3a(a4) */

  L_5BC6C:
    push_long(m, r, 0x05BC72u);                            /* 0x05BC6C jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] == 0u) goto L_5BC88;             /* 0x05BC72 beq.b $5bc88 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]); /* 0x05BC74 sub.w d1,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) != 0u) return -1;                    /* 0x05BC78 bmi.w $5beb2 (death: no capture reaches it yet, not counted) */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) goto L_5BC88; /* 0x05BC7C bpl.b $5bc88 */
    wr16(m, a4 + 0x3Au, 1u);                               /* 0x05BC82 move.w #$1,$3a(a4) */

  L_5BC88:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05BC88 move.w $46(a4),d3 */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) goto L_5BC9A; /* 0x05BC8C ; 0x05BC90 bmi.b $5bc9a */
    w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);              /* 0x05BC92 subq.w #$1,$3a(a4) */
    wr16(m, a4 + 0x3Au, w);
    if ((w & 0x8000u) != 0u) goto L_5BC9A;                 /* 0x05BC96 bmi.b $5bc9a */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;                /* 0x05BC98 moveq #$2,d3 */

  L_5BC9A:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x62u); /* 0x05BC9A move.w $62(a4),d0 */
    switch ((uint16_t)r->d[0]) {                           /* 0x05BC9E jmp ([$5bca4,pc,d0.w*4]) */
    case 0: return Gl_05BCB4(m, r);                    /* 0x05BCB4 */
    case 1: return Gl_05BCFA(m, r);                    /* 0x05BCFA */
    case 2: return Gl_05BD78(m, r);                                     /* 0x05BD78 */
    case 3: return Gl_05BDD4(m, r);                                     /* 0x05BDD4 */
    default: return -1;
    }
}

int Gl_05B48A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint16_t timer = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);

    wr16(m, a4 + 0x60u, timer);                         /* 0x05B48A subq.w #1,$60(a4) */
    if ((timer & 0x8000u) == 0u)                        /* 0x05B48E bpl.w $5b712 */
        return sGl_5B712(m, r);
    wr32(m, a4 + 4u, 0x05B4A0u);                        /* 0x05B492 move.l #$5b4a0,$4(a4) */
    wr16(m, a4 + 0x60u, 0x3Cu);                         /* 0x05B49A move.w #$3c,$60(a4) */
    wr16(m, a4 + 0x60u, 0x3Bu);                         /* 0x05B4A0, 0x05B4A4 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x6Au));   /* 0x05B4A6 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x6Cu));   /* 0x05B4AA */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u); /* 0x05B4AE */
    push_long(m, r, 0x05B4B8u);                         /* 0x05B4B2 */
    sGl_04B6DE(m, r);
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);              /* 0x05B4B8 */
    return sGl_5B712(m, r);                              /* 0x05B4BC */
}
