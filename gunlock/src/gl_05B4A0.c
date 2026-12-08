/* ROM 0x05B4A0: per-frame update of a spinning object: decrement the state
 * timer at $60(a4); while it still runs, step the angle $6a(a4) by $6c(a4)
 * with 0x4B6DE and jump to the shared tail 0x5B712. When the timer expires,
 * install the continuation 0x5B4D4 in $4(a4), set state 1 and speed $500.
 * The tail 0x5B712 rotates the speed vector, applies the physics velocities
 * at $18/$1c/$20 to the position at $8/$c/$10, runs the collision/state
 * dispatch at 0x5BC3C (state 0 = 0x5BCB4) and the common epilogue 0x5BE3A
 * that jumps to 0x03058A. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = sign-extended sine table entry 0x9EF6[D0.b], A0 = table. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009EF6u;                                   /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu); /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009EF6u
                + (uint32_t)((uint16_t)r->d[0] * 2u));     /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                         /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: D0 = sign-extended cosine table entry 0x9F76[D0.b], A0 = table. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u;                                   /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009F76u
                + (uint32_t)((uint16_t)r->d[0] * 2u));     /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                         /* 0x009E6C rts */
    return 0;
}

/* ROM 0x04B638: rotate D0.b/D1.w: D0 = cos(a)*v>>14, D1 = sin(a)*v>>14
 * (the 16.16 products are scaled by 4 then swapped, i.e. >>14). */
static int sGl_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2, d3;

    d2 = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);      /* 0x04B638 move.b d0,d2 */
    d3 = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);    /* 0x04B63A move.w d1,d3 */

    push_long(m, r, 0x04B642u);                            /* 0x04B63C jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x04B642 muls.w d0,d1 */
    r->d[1] = r->d[1] << 2;                                /* 0x04B644 asl.l #$2,d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);           /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B648 ext.l d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d2 & 0xFFu);      /* 0x04B64A move.b d2,d0 */
    push_long(m, r, 0x04B652u);                            /* 0x04B64C jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(d3 & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x04B652 muls.w d3,d0 */
    r->d[0] = r->d[0] << 2;                                /* 0x04B654 asl.l #$2,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x04B658 ext.l d0 */
    r->a[7] += 4u;                                         /* 0x04B65A rts */
    return 0;
}

/* ROM 0x04B6DE: clamp D0.w +/- D1.w inside [0, D2.w<<8]. */
static int sGl_04B6DE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2, d3;

    (void)m;
    d2 = (uint16_t)((uint16_t)r->d[2] << 8);               /* 0x04B6DE lsl.w #$8,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d3 = (uint16_t)(d2 - (uint16_t)r->d[0]);               /* 0x04B6E0 move.w d2,d3 ; 0x04B6E2 sub.w d0,d3 */
    if ((d3 & 0x8000u) != 0u) {                            /* 0x04B6E4 bpl.b $4b6f0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(0u - (uint16_t)r->d[1]); /* 0x04B6E6 neg.w d1 */
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    if (((uint16_t)r->d[1] & 0x8000u) == 0u) {             /* 0x04B6F0 tst.w d1 ; 0x04B6F2 bmi.b $4b6fc */
        if (d3 <= (uint16_t)r->d[1]) {                     /* 0x04B6F4 cmp.w d1,d3 ; 0x04B6F6 bls.b $4b708 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d2;        /* 0x04B708 move.w d2,d0 */
        } else {
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]); /* 0x04B6F8 add.w d1,d0 */
        }
    } else {
        uint16_t n1 = (uint16_t)(0u - (uint16_t)r->d[1]);  /* 0x04B6FC neg.w d1 */
        uint16_t n3 = (uint16_t)(0u - d3);                 /* 0x04B6FE neg.w d3 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | n1;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | n3;
        if (n3 <= n1) {                                    /* 0x04B700 cmp.w d1,d3 ; 0x04B702 bls.b $4b708 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d2;
        } else {
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)((uint16_t)r->d[0] - n1); /* 0x04B704 sub.w d1,d0 */
        }
    }
    r->a[7] += 4u;                                         /* 0x04B706/0x04B70A rts */
    return 0;
}

int Gl_05B4A0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);              /* 0x05B4A0 subq.w #$1,$60(a4) */
    wr16(m, a4 + 0x60u, w);
    if ((w & 0x8000u) != 0u) goto L_5B4C0;                 /* 0x05B4A4 bmi.b $5b4c0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Au); /* 0x05B4A6 move.w $6a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x05B4AA move.w $6c(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);  /* 0x05B4AE move.b $42(a4),d2 */
    push_long(m, r, 0x05B4B8u);                            /* 0x05B4B2 jsr $4b6de.l */
    sGl_04B6DE(m, r);
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                /* 0x05B4B8 move.w d0,$6a(a4) */
    goto L_5B712;                                          /* 0x05B4BC bra.w $5b712 */

L_5B4C0:
    wr32(m, a4 + 4u, 0x05B4D4u);                           /* 0x05B4C0 move.l #$5b4d4,$4(a4) */
    wr16(m, a4 + 0x62u, 1u);                               /* 0x05B4C8 move.w #$1,$62(a4) */
    wr16(m, a4 + 0x70u, 0x0500u);                          /* 0x05B4CE move.w #$500,$70(a4) */

    if ((int32_t)rd32(m, a4 + 0x10u) <= 0x14000) goto L_5B520; /* 0x05B4D4 cmpi.l #$14000,$10(a4) ; 0x05B4DC ble */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x68u); /* 0x05B4DE move.w $68(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0120u;           /* 0x05B4E2 move.w #$120,d1 */
    r->d[2] = 0x00000040u;                                 /* 0x05B4E6 moveq #$40,d2 */
    return -1;                                             /* 0x05B4E8.. (not reached by captures yet) */
  L_5B520:
    wr32(m, a4 + 4u, 0x05B528u);                           /* 0x05B520 move.l #$5b528,$4(a4) */

    if ((int32_t)rd32(m, a4 + 0x10u) <= 0xA000) goto L_5B574; /* 0x05B528 cmpi.l #$a000,$10(a4) ; 0x05B530 ble */
    return -1;                                             /* not reached by captures yet */
  L_5B574:
    wr32(m, a4 + 4u, 0x05B57Cu);                           /* 0x05B574 move.l #$5b57c,$4(a4) */

    /* 0x05B57C move.w #$a0,d1 ; 0x05B580 moveq #$70,d2 ; cmp.b $68(a4),d2 ; beq $5b5dc */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00A0u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x70u;
    if (rd8(m, a4 + 0x68u) == 0x70u) goto L_5B5DC;
    return -1;                                             /* 0x05B588.. (not reached by captures yet) */

  L_5B5DC:
    wr32(m, a4 + 4u, 0x05B5E4u);                           /* 0x05B5DC move.l #$5b5e4,$4(a4) */
    if (rd32(m, a4 + 0x10u) != 0u) goto L_5B634;           /* 0x05B5E4 tst.l $10(a4) ; 0x05B5E8 bne.b $5b634 */
    return -1;                                             /* 0x05B5EA.. (not reached by captures yet) */

  L_5B634:
    w = (uint16_t)(rd16(m, a4 + 0x70u) - 0x10u);           /* 0x05B634 subi.w #$10,$70(a4) */
    wr16(m, a4 + 0x70u, w);
    if ((int16_t)w >= 0x300) goto L_5B712;                 /* 0x05B63A cmpi.w #$300,$70(a4) ; 0x05B640 bge.w */
    wr16(m, a4 + 0x70u, 0x0300u);                          /* 0x05B644 move.w #$300,$70(a4) */
    /* 0x05B64A bra.w $5b712 */

  L_5B712:
    /* 0x05B712 move.b $68(a4),d0 ; 0x05B716 move.w $70(a4),d1 ; jsr $4b638.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x70u);
    push_long(m, r, 0x05B720u);
    sGl_04B638(m, r);
    r->d[1] = (uint32_t)(-(int32_t)r->d[1]);               /* 0x05B720 neg.l d1 */
    wr32(m, a4 + 0x88u, r->d[1]);                          /* 0x05B722 move.l d1,$88(a4) */
    r->d[1] = r->d[0];                                     /* 0x05B726 move.l d0,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au); /* 0x05B728 move.b $6a(a4),d0 */
    push_long(m, r, 0x05B732u);                            /* 0x05B72C jsr $4b638.l */
    sGl_04B638(m, r);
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
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0) goto L_5BC3C;   /* 0x05B792 tst.l $10(a4) ; 0x05B796 bpl.w $5bc3c */
    wr32(m, a4 + 0x10u, 0u);                               /* 0x05B79A clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                               /* 0x05B79E clr.l $20(a4) */
    /* 0x05B7A2 bra.w $5bc3c */

  L_5BC3C:
    if (rd8(m, a4 + 0x64u) != 0u) goto L_5BC88;            /* 0x05BC3C tst.b $64(a4) ; 0x05BC40 bne.w $5bc88 */
    if (rd32(m, a4 + 0x10u) != 0u) goto L_5BC6C;           /* 0x05BC44 tst.l $10(a4) ; 0x05BC48 bne.b $5bc6c */
    return -1;                                             /* 0x05BC4A.. (not reached by captures yet) */
  L_5BC6C:
    push_long(m, r, 0x05BC72u);                            /* 0x05BC6C jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] == 0u) goto L_5BC88;             /* 0x05BC72 beq.b $5bc88 (tst.w d1 of the callee) */
    return -1;                                             /* 0x05BC74.. (not reached by captures yet) */

  L_5BC88:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05BC88 move.w $46(a4),d3 */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) goto L_5BC9A; /* 0x05BC8C tst.w $3a(a4) ; 0x05BC90 bmi.b $5bc9a */
    w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);              /* 0x05BC92 subq.w #$1,$3a(a4) */
    wr16(m, a4 + 0x3Au, w);
    if ((w & 0x8000u) != 0u) goto L_5BC9A;                 /* 0x05BC96 bmi.b $5bc9a */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;                /* 0x05BC98 moveq #$2,d3 */
  L_5BC9A:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x62u); /* 0x05BC9A move.w $62(a4),d0 */
    switch ((uint16_t)r->d[0]) {                           /* 0x05BC9E jmp ([$5bca4,pc,d0.w*4]) */
    case 0: goto L_5BCB4;                                  /* 0x05BCB4 */
    case 1: return -1;                                     /* 0x05BCFA (not reached by 05B4A0 captures) */
    case 2: return -1;                                     /* 0x05BD78 (not reached by 05B4A0 captures) */
    case 3: return -1;                                     /* 0x05BDD4 (not reached by 05B4A0 captures) */
    default: return -1;
    }

  L_5BCB4:
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x05BCB4 moveq #$0,d5 ; 0x05BCB6 move.b $38(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(uint8_t)
            ((((uint16_t)r->d[5] & 0xFFu) + 8u) & 0xFFu);  /* 0x05BCBA addi.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(uint8_t)
            (((uint16_t)r->d[5] & 0xFFu) >> 4);            /* 0x05BCBE lsr.b #$4,d5 */
    r->a[0] = 0x000C27E2u;                                 /* 0x05BCC0 lea.l $c27e2.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05BCC6 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);                         /* 0x05BCCC move.l $10(a4),d2 */
    if (r->d[2] != 0u) goto L_5BCE6;                       /* 0x05BCD0 bne.b $5bce6 */
    return -1;                                             /* 0x05BCD2.. (not reached by captures yet) */
  L_5BCE6:
    push_long(m, r, 0x05BCECu);                            /* 0x05BCE6 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                /* 0x05BCEC movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                  /* 0x05BCF2 move.b d4,$44(a4) */
    goto L_5BE3A;                                          /* 0x05BCF6 bra.w $5be3a */

  L_5BE3A:
    if (rd8(m, a4 + 0x41u) == 1u) goto L_5BE6E;            /* 0x05BE3A cmpi.b #$1,$41(a4) ; 0x05BE40 beq.b $5be6e */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0x4000) goto L_5BE90; /* 0x05BE42 cmpi.l #$4000,$10(a4) ; 0x05BE4A bge.b $5be90 */
    return -1;                                             /* 0x05BE4C.. (not reached by captures yet) */
  L_5BE6E:
    return -1;                                             /* not reached by captures yet */
  L_5BE90:
    if (rd8(m, a4 + 0x64u) != 0u) {                        /* 0x05BE90 tst.b $64(a4) ; 0x05BE94 bne.b $5beb0 */
        r->a[7] += 4u;                                     /* 0x05BEB0 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u) {                       /* 0x05BE96 tst.l $10(a4) ; 0x05BE9A bne.b $5bea2 */
        return Gl_030738(m, r);                            /* 0x05BE9C jmp $30738.l */
    }
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x05BEA2 move.b $44(a4),d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;                /* 0x05BEA6 move.w #$4,d2 */
    return Gl_03058A(m, r);                                /* 0x05BEAA jmp $3058a.l */
}
