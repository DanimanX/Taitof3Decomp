/* ROM 0x04CDBC: swap the colors of the stage with their dark copy at 0x41AD50 while A5+0x5797 is set, a task body */
#include "kk_auto.h"

/* Local exact version of ROM 0x0027FA (src/kk_0027FA.c does not preserve the Z flag or 0x002C92 stack push). */
static void kk_002956_local(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0] & 0x1FFF1FFFu;                           /* 0x002956 andi.l #$1fff1fff,d0 */
    uint16_t lo = (uint16_t)(d0 & 0xFFFFu);                        /* 0x00295C move.w d0,d1 */
    uint16_t hi = (uint16_t)(d0 >> 16);                            /* 0x00295E swap d0 */
    (void)m;
    r->d[0] = ((uint32_t)lo << 16) | hi;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(lo + hi);       /* 0x002960 add.w d0,d1 */
    r->a[7] += 4u;                                                 /* 0x002962 rts */
}

static void kk_002938_local(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, cnt;
    uint32_t a0;

    push_long(m, r, r->a[0]);                                      /* 0x002938 movem.l d0-d1/a0,-(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x0000293Eu);                                  /* 0x00293C bsr.b $2956 */
    kk_002956_local(m, r);
    d0w = (uint16_t)((r->d[0] & 0xFFFFu) >> 4);                    /* 0x00293E lsr.w #$4,d0 */
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) >> 4);                    /* 0x002940 lsr.w #$4,d1 */
    cnt = (uint16_t)(d1w - d0w);                                   /* 0x002942 sub.w d0,d1 */
    a0 = a5 - 0x048Cu + (uint32_t)(int32_t)(int16_t)d0w;           /* 0x002944 lea.l $fb74(a5,d0.w),a0 */
    do {
        wr8(m, a0, 0xFFu);                                         /* 0x00294A st.b (a0)+ */
        a0 += 1u;
    } while (cnt-- != 0u);                                         /* 0x00294C dbra d1,$294a */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002950 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002954 rts */
}

static int sKk_0027FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, a0, ret;
    uint16_t cnt, seq;
    int found = 0;

    push_long(m, r, r->a[0]);                                      /* 0x0027FA movem.l d0/a0,-(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00002800u);                                  /* 0x0027FE bsr.b $27d8 */
    push_long(m, r, 0x000027DCu);                                  /* 0x0027D8 jsr $2938(pc) */
    kk_002938_local(m, r);
    d0 = r->d[0] & 0x1FFF1FFFu;                                    /* 0x0027DC andi.l #$1fff1fff,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d0 & 0xFFFFu);            /* 0x0027E2 move.w d0,d1 */
    r->d[0] = (d0 << 16) | (d0 >> 16);                             /* 0x0027E4 swap d0 */
    r->a[7] += 4u;                                                 /* 0x0027E6 rts */

    push_long(m, r, 0x00002802u);                                  /* 0x002800 bsr.b $27e8 */
    r->a[1] = 0x00440000u + (uint32_t)((int32_t)(int16_t)r->d[0] * 4); /* 0x0027E8 lea.l $440000(d0.w*4),a1 */
    r->d[0] = r->d[1] & 0xFFFFu;                                   /* 0x0027F0..0x0027F2 */
    push_long(m, r, 0x000027F8u);                                  /* 0x0027F4 jsr $2d7a.w */

    /* 0x002D7A -> 0x002C92 */
    push_long(m, r, 0x00002D7Eu);                                  /* 0x002D7A jsr $2c92(pc) */
    ret = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x002C92 move.l (a7)+,d1 */
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, ret);                                          /* 0x002C98 move.l d1,-(a7) */
    a0 = a5 - 0x028Cu;                                             /* 0x002C9A lea.l -$28c(a5),a0 */
    cnt = 15u;                                                     /* 0x002C9E moveq #$f,d1 */
    do {
        if (rd32(m, a0) == 0u) { found = 1; break; }               /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
    } while (cnt-- != 0u);                                         /* 0x002CA8 dbra d1,$2ca0 */
    r->a[0] = a0;
    r->d[1] = cnt;                                                 /* moveq cleared the high word */
    r->a[7] += 4u;                                                 /* 0x002CAC rts */

    if (!found) {                                                  /* 0x002D7E bne.w $2c8c */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                 /* 0x002C8C movem.l (a7)+,a0-a1 */
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[7] += 8u;                                             /* 0x002C90, 0x0027F8 rts */
        r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                 /* 0x00280C movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[7] += 4u;                                             /* 0x002810 rts */
        return 1;                                                  /* Z = 0 */
    }
    r->a[1] = 0x00002E84u;                                         /* 0x002D82 lea.l $2e84(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0xAu, rd32(m, r->a[7]));                     /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, r->a[0] + 0xEu, rd32(m, r->a[7] + 4u));                /* 0x002C78 move.l $4(a7),$e(a0) */
    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    seq = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);                  /* 0x002CB0..0x002CB4 */
    if (seq == 0u) seq = 1u;                                       /* 0x002CB6..0x002CB8 */
    r->d[1] = seq;
    wr16(m, a5 - 0x016Cu, seq);                                    /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, r->a[0], seq);                                         /* 0x002CBE move.w d1,(a0) */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[7] += 4u;                                                 /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 8u;                                                 /* 0x002C8A, 0x0027F8 rts */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002804 movem.l (a7)+,d0 */
    r->a[7] += 4u;                                                 /* 0x002808 addq.l #$4,a7 */
    r->a[7] += 4u;                                                 /* 0x00280A rts */
    return 0;                                                      /* Z = 1 */
}

/* ROM 0x04D024: wait for the two uploads; Kk_04D024 stops before its rts (0x04D044) */
static int sKk_04D024(const f3mem_t *m, f3regs_t *r)
{
    if (Kk_04D024(m, r) < 0) return -1;
    if (r->pc == 0x0004D044u) { r->pc = rd32(m, r->a[7]); r->a[7] += 4u; } /* 0x04D044 rts */
    return 0;
}

/* ROM 0x04CF92: write the 4 palettes darker (D6 = step); Kk_04CF92 stops where it goes on at 0x04D024 */
static int sKk_04CF92(const f3mem_t *m, f3regs_t *r)
{
    if (Kk_04CF92(m, r) < 0) return -1;
    return r->pc == 0x0004D024u ? sKk_04D024(m, r) : 0;
}


int Kk_04CDBC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    /* a frame wait inside a callee has ended: finish the callee, then go on at its return address */
    if (r->pc == 0x0004CFB8u || r->pc == 0x0004CFE4u) { if (sKk_04CF92(m, r) < 0) return -1; }
    else if (r->pc == 0x0004D032u) { if (sKk_04D024(m, r) < 0) return -1; }
    else if (r->pc == 0x0004D05Au) { if (Kk_04D046(m, r) < 0) return -1; }
    if (r->pc == 0x00000A86u) return 0;

    switch (r->pc) {
    case 0x0004CDBCu: goto L_04CDBC;
    case 0x0004CDCCu: goto L_04CDCC;
    case 0x0004CDFAu: goto L_04CDFA;
    case 0x0004CE12u: goto L_04CE12;
    case 0x0004CE2Cu: goto L_04CE2C;
    case 0x0004CE3Cu: goto L_04CE3C;
    case 0x0004CE4Au: goto L_04CE4A;
    case 0x0004CE6Cu: goto L_04CE6C;
    case 0x0004CE92u: goto L_04CE92;
    case 0x0004CEE0u: goto L_04CEE0;
    case 0x0004CF12u: goto L_04CF12;
    case 0x0004CF38u: goto L_04CF38;
    case 0x0004CEF2u: goto L_04CEF2;
    case 0x0004CF74u: goto L_04CF74;
    case 0x0004CE30u: goto L_04CE30;
    case 0x0004CE60u: goto L_04CE60;
    case 0x0004CE86u: goto L_04CE86;
    case 0x0004CEACu: goto L_04CEAC;
    case 0x0004CEC4u: goto L_04CEC4;
    case 0x0004CECAu: goto L_04CECA;
    case 0x0004CED0u: goto L_04CED0;
    case 0x0004CEEEu: goto L_04CEEE;
    case 0x0004CF06u: goto L_04CF06;
    case 0x0004CF2Cu: goto L_04CF2C;
    case 0x0004CF52u: goto L_04CF52;
    case 0x0004CF6Au: goto L_04CF6A;
    case 0x0004CF70u: goto L_04CF70;
    default: return -1;
    }

L_04CDBC:
    wr8(m, a5 + 0x5796u, 0u);                                          /* 0x04CDBC sf.b $5796(a5) */
    wr8(m, a5 + 0x5797u, 0u);                                          /* 0x04CDC0 sf.b $5797(a5) */
L_04CDC4:
    push_word(m, r, 0x0001u);                                          /* 0x04CDC4 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CDCCu);                                      /* 0x04CDC8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CDCC:
    r->a[7] += 2u;                                                     /* 0x04CDCC addq.l #$2, a7 */
    if (rd8(m, a5 + 0x5797u) == 0u) goto L_04CDC4;                     /* 0x04CDCE..0x04CDD2 tst.b $5797(a5) ; beq.b $4cdc4 */
    wr8(m, a5 + 0x5796u, 0xFFu);                                       /* 0x04CDD4 st.b $5796(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x45ACu));                /* 0x04CDD8 move.w $45ac(a5), d0 */
    if ((uint16_t)r->d[0] == 0x0009u) goto L_04CDE8;                   /* 0x04CDDC..0x04CDE0 cmpi.w #$9, d0 ; beq.b $4cde8 */
    if ((uint16_t)r->d[0] != 0x000Bu) goto L_04CDF2;                   /* 0x04CDE2..0x04CDE6 cmpi.w #$b, d0 ; bne.b $4cdf2 */
L_04CDE8:
    push_word(m, r, 0x0009u);                                          /* 0x04CDE8 move.w #$9, -(a7) */
    push_long(m, r, 0x0004CDF0u);                                      /* 0x04CDEC jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x04CDF0 addq.l #$2, a7 */
L_04CDF2:
    push_word(m, r, 0x0001u);                                          /* 0x04CDF2 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CDFAu);                                      /* 0x04CDF6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CDFA:
    r->a[7] += 2u;                                                     /* 0x04CDFA addq.l #$2, a7 */
    if (rd16(m, a5 + 0x45ACu) != 0x0009u) goto L_04CE4C;               /* 0x04CDFC..0x04CE02 cmpi.w #$9, $45ac(a5) ; bne.b $4ce4c */
    push_long(m, r, 0x0004CE0Au);                                      /* 0x04CE04 jsr $276a.l */
    if (Kk_00276A(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x04CE0A move.w #$1, -(a7) */
    push_long(m, r, 0x0004CE12u);                                      /* 0x04CE0E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CE12:
    r->a[7] += 2u;                                                     /* 0x04CE12 addq.l #$2, a7 */
    r->d[0] = 0x0E60001Fu;                                             /* 0x04CE14 move.l #$e60001f, d0 */
    r->a[0] = 0x0004BBBCu;                                             /* 0x04CE1A lea.l $4bbbc(pc), a0 */
L_04CE1E:
    push_long(m, r, 0x0004CE22u);                                      /* 0x04CE1E..0x04CE22 jsr $27fa.w ; beq.b $4ce30 */
    if (sKk_0027FA(m, r) == 0) goto L_04CE30; /* 0 = queued (Z) */
    push_word(m, r, 0x0001u);                                          /* 0x04CE24 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CE2Cu);                                      /* 0x04CE28 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CE2C:
    r->a[7] += 2u;                                                     /* 0x04CE2C addq.l #$2, a7 */
    goto L_04CE1E;                                                     /* 0x04CE2E bra.b $4ce1e */
L_04CE30:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04CE30..0x04CE32 move.w (a0), d0 ; beq.b $4ce42 */
    if ((uint16_t)r->d[0] == 0u) goto L_04CE42;
L_04CE34:
    push_word(m, r, 0x0001u);                                          /* 0x04CE34 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CE3Cu);                                      /* 0x04CE38 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CE3C:
    r->a[7] += 2u;                                                     /* 0x04CE3C addq.l #$2, a7 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[0])) goto L_04CE34;          /* 0x04CE3E..0x04CE40 cmp.w (a0), d0 ; beq.b $4ce34 */
L_04CE42:
    push_word(m, r, 0x0001u);                                          /* 0x04CE42 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CE4Au);                                      /* 0x04CE46 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CE4A:
    r->a[7] += 2u;                                                     /* 0x04CE4A addq.l #$2, a7 */
L_04CE4C:
    r->a[0] = 0x00443800u;                                             /* 0x04CE4C lea.l $443800.l, a0 */
    r->a[1] = 0x0041AD50u;                                             /* 0x04CE52 lea.l $41ad50.l, a1 */
    r->d[0] = set_word(r->d[0], 0x01FFu);                              /* 0x04CE58 move.w #$1ff, d0 */
    push_long(m, r, 0x0004CE60u);                                      /* 0x04CE5C jsr $4d046(pc) */
    r->pc = 0x0004D046u;
    if (Kk_04D046(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CE60:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04CE60..0x04CE62 move.w (a0), d0 ; beq.b $4ce72 */
    if ((uint16_t)r->d[0] == 0u) goto L_04CE72;
L_04CE64:
    push_word(m, r, 0x0001u);                                          /* 0x04CE64 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CE6Cu);                                      /* 0x04CE68 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CE6C:
    r->a[7] += 2u;                                                     /* 0x04CE6C addq.l #$2, a7 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[0])) goto L_04CE64;          /* 0x04CE6E..0x04CE70 cmp.w (a0), d0 ; beq.b $4ce64 */
L_04CE72:
    r->a[0] = 0x00444800u;                                             /* 0x04CE72 lea.l $444800.l, a0 */
    r->a[1] = 0x0041B550u;                                             /* 0x04CE78 lea.l $41b550.l, a1 */
    r->d[0] = set_word(r->d[0], 0x017Fu);                              /* 0x04CE7E move.w #$17f, d0 */
    push_long(m, r, 0x0004CE86u);                                      /* 0x04CE82 jsr $4d046(pc) */
    r->pc = 0x0004D046u;
    if (Kk_04D046(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CE86:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04CE86..0x04CE88 move.w (a0), d0 ; beq.b $4ce98 */
    if ((uint16_t)r->d[0] == 0u) goto L_04CE98;
L_04CE8A:
    push_word(m, r, 0x0001u);                                          /* 0x04CE8A move.w #$1, -(a7) */
    push_long(m, r, 0x0004CE92u);                                      /* 0x04CE8E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CE92:
    r->a[7] += 2u;                                                     /* 0x04CE92 addq.l #$2, a7 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[0])) goto L_04CE8A;          /* 0x04CE94..0x04CE96 cmp.w (a0), d0 ; beq.b $4ce8a */
L_04CE98:
    r->a[0] = 0x00446C00u;                                             /* 0x04CE98 lea.l $446c00.l, a0 */
    r->a[1] = 0x0041BD50u;                                             /* 0x04CE9E lea.l $41bd50.l, a1 */
    r->d[0] = set_word(r->d[0], 0x00FFu);                              /* 0x04CEA4 move.w #$ff, d0 */
    push_long(m, r, 0x0004CEACu);                                      /* 0x04CEA8 jsr $4d046(pc) */
    r->pc = 0x0004D046u;
    if (Kk_04D046(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CEAC:
    r->a[4] = r->a[0];                                                 /* 0x04CEAC lea.l (a0), a4 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4]));                     /* 0x04CEAE move.w (a4), d7 */
    r->a[0] = 0x00447C00u;                                             /* 0x04CEB0 lea.l $447c00.l, a0 */
    r->a[1] = 0x0041C150u;                                             /* 0x04CEB6 lea.l $41c150.l, a1 */
    r->d[0] = set_word(r->d[0], 0x00FFu);                              /* 0x04CEBC move.w #$ff, d0 */
    push_long(m, r, 0x0004CEC4u);                                      /* 0x04CEC0 jsr $4d046(pc) */
    r->pc = 0x0004D046u;
    if (Kk_04D046(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CEC4:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04CEC4 move.w (a0), d0 */
    push_long(m, r, 0x0004CECAu);                                      /* 0x04CEC6 jsr $4d024(pc) */
    r->pc = 0x0004D024u;
    if (sKk_04D024(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CECA:
    r->d[6] = 0u;                                                      /* 0x04CECA moveq #$0, d6 */
L_04CECC:
    push_long(m, r, 0x0004CED0u);                                      /* 0x04CECC jsr $4cf92(pc) */
    r->pc = 0x0004CF92u;
    if (sKk_04CF92(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CED0:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x04CED0 addq.w #$1, d6 */
    if ((uint16_t)r->d[6] <= 0x0005u) goto L_04CECC;                   /* 0x04CED2..0x04CED6 cmpi.w #$5, d6 ; bls.b $4cecc */
L_04CED8:
    push_word(m, r, 0x0001u);                                          /* 0x04CED8 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CEE0u);                                      /* 0x04CEDC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CEE0:
    r->a[7] += 2u;                                                     /* 0x04CEE0 addq.l #$2, a7 */
    if (rd8(m, a5 + 0x5797u) != 0u) goto L_04CED8;                     /* 0x04CEE2..0x04CEE6 tst.b $5797(a5) ; bne.b $4ced8 */
    r->d[6] = 4u;                                                      /* 0x04CEE8 moveq #$4, d6 */
L_04CEEA:
    push_long(m, r, 0x0004CEEEu);                                      /* 0x04CEEA jsr $4cf92(pc) */
    r->pc = 0x0004CF92u;
    if (sKk_04CF92(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CEEE:
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));             /* 0x04CEEE dbra d6, $4ceea */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_04CEEA;
L_04CEF2:
    r->a[1] = 0x00443800u;                                             /* 0x04CEF2 lea.l $443800.l, a1 */
    r->a[0] = 0x0041AD50u;                                             /* 0x04CEF8 lea.l $41ad50.l, a0 */
    r->d[0] = set_word(r->d[0], 0x01FFu);                              /* 0x04CEFE move.w #$1ff, d0 */
    push_long(m, r, 0x0004CF06u);                                      /* 0x04CF02 jsr $4d046(pc) */
    r->pc = 0x0004D046u;
    if (Kk_04D046(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CF06:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04CF06..0x04CF08 move.w (a0), d0 ; beq.b $4cf18 */
    if ((uint16_t)r->d[0] == 0u) goto L_04CF18;
L_04CF0A:
    push_word(m, r, 0x0001u);                                          /* 0x04CF0A move.w #$1, -(a7) */
    push_long(m, r, 0x0004CF12u);                                      /* 0x04CF0E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CF12:
    r->a[7] += 2u;                                                     /* 0x04CF12 addq.l #$2, a7 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[0])) goto L_04CF0A;          /* 0x04CF14..0x04CF16 cmp.w (a0), d0 ; beq.b $4cf0a */
L_04CF18:
    r->a[1] = 0x00444800u;                                             /* 0x04CF18 lea.l $444800.l, a1 */
    r->a[0] = 0x0041B550u;                                             /* 0x04CF1E lea.l $41b550.l, a0 */
    r->d[0] = set_word(r->d[0], 0x017Fu);                              /* 0x04CF24 move.w #$17f, d0 */
    push_long(m, r, 0x0004CF2Cu);                                      /* 0x04CF28 jsr $4d046(pc) */
    r->pc = 0x0004D046u;
    if (Kk_04D046(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CF2C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04CF2C..0x04CF2E move.w (a0), d0 ; beq.b $4cf3e */
    if ((uint16_t)r->d[0] == 0u) goto L_04CF3E;
L_04CF30:
    push_word(m, r, 0x0001u);                                          /* 0x04CF30 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CF38u);                                      /* 0x04CF34 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04CF38:
    r->a[7] += 2u;                                                     /* 0x04CF38 addq.l #$2, a7 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[0])) goto L_04CF30;          /* 0x04CF3A..0x04CF3C cmp.w (a0), d0 ; beq.b $4cf30 */
L_04CF3E:
    r->a[1] = 0x00446C00u;                                             /* 0x04CF3E lea.l $446c00.l, a1 */
    r->a[0] = 0x0041BD50u;                                             /* 0x04CF44 lea.l $41bd50.l, a0 */
    r->d[0] = set_word(r->d[0], 0x00FFu);                              /* 0x04CF4A move.w #$ff, d0 */
    push_long(m, r, 0x0004CF52u);                                      /* 0x04CF4E jsr $4d046(pc) */
    r->pc = 0x0004D046u;
    if (Kk_04D046(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CF52:
    r->a[4] = r->a[0];                                                 /* 0x04CF52 lea.l (a0), a4 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4]));                     /* 0x04CF54 move.w (a4), d7 */
    r->a[1] = 0x00447C00u;                                             /* 0x04CF56 lea.l $447c00.l, a1 */
    r->a[0] = 0x0041C150u;                                             /* 0x04CF5C lea.l $41c150.l, a0 */
    r->d[0] = set_word(r->d[0], 0x00FFu);                              /* 0x04CF62 move.w #$ff, d0 */
    push_long(m, r, 0x0004CF6Au);                                      /* 0x04CF66 jsr $4d046(pc) */
    r->pc = 0x0004D046u;
    if (Kk_04D046(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CF6A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04CF6A move.w (a0), d0 */
    push_long(m, r, 0x0004CF70u);                                      /* 0x04CF6C jsr $4d024(pc) */
    r->pc = 0x0004D024u;
    if (sKk_04D024(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_04CF70:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x45ACu));                /* 0x04CF70 move.w $45ac(a5), d0 */
L_04CF74:
    if ((uint16_t)r->d[0] == 0x0009u) goto L_04CF80;                   /* 0x04CF74..0x04CF78 cmpi.w #$9, d0 ; beq.b $4cf80 */
    if ((uint16_t)r->d[0] != 0x000Bu) goto L_04CF8A;                   /* 0x04CF7A..0x04CF7E cmpi.w #$b, d0 ; bne.b $4cf8a */
L_04CF80:
    push_word(m, r, 0x0009u);                                          /* 0x04CF80 move.w #$9, -(a7) */
    push_long(m, r, 0x0004CF88u);                                      /* 0x04CF84 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x04CF88 addq.l #$2, a7 */
L_04CF8A:
    wr8(m, a5 + 0x5796u, 0u);                                          /* 0x04CF8A sf.b $5796(a5) */
    goto L_04CDC4;                                                     /* 0x04CF8E bra.w $4cdc4 */
}
