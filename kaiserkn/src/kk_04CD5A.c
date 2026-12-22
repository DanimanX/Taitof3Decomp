/* ROM 0x04CD5A: send the palette stretch D0 (start, count) at A0 in pieces: at most D2 more colours in this frame, then 160 per frame */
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

static int kk_0027fa_local(const f3mem_t *m, f3regs_t *r)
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
    r->d[1] = found ? cnt : ((r->d[1] & 0xFFFF0000u) | cnt);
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



/* The code itself: 1 = left at a wait (jsr $a86), 0 = left with an rts. */
static int run(const f3mem_t *m, f3regs_t *r)
{
    int ovf;

    switch (r->pc) {
    case 0x0004CD5Au: goto L_04CD5A;
    case 0x0004CD5Cu: goto L_04CD5C;
    case 0x0004CDB4u: goto L_04CDB4;
    case 0x0004CD76u: goto L_04CD76;
    case 0x0004CD86u: goto L_04CD86;
    case 0x0004CD68u: goto L_04CD68;
    case 0x0004CD8Eu: goto L_04CD8E;
    case 0x0004CDB0u: goto L_04CDB0;
    default: return -1;
    }
L_04CD5A:
    push_long(m, r, r->d[0]);                                           /* 0x04CD5A move.l d0,-(a7) */
L_04CD5C:
    if ((int16_t)(uint16_t)r->d[2] >= 0) goto L_04CD6E;                 /* 0x04CD5C tst.w d2; 0x04CD5E bpl $4cd6e */
    push_word(m, r, 0x0001u);                                           /* 0x04CD60 move.w #$1,-(a7) */
    push_long(m, r, 0x0004CD68u); r->pc = 0x00000A86u; return 1;        /* 0x04CD64 jsr $a86.w */
L_04CD68:
    r->a[7] += 2u;                                                      /* 0x04CD68 addq.l #2,a7 */
    r->d[2] = set_word(r->d[2], 0x009Fu);                               /* 0x04CD6A move.w #$9f,d2 */
L_04CD6E:
    ovf = (int16_t)(uint16_t)r->d[2] < (int16_t)(uint16_t)r->d[0];      /* the condition of the blt, before the subtraction */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0])); /* 0x04CD6E sub.w d0,d2 */
    if (ovf != 0) goto L_04CD7C;                                        /* 0x04CD70 blt $4cd7c */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0001u)); /* 0x04CD72 subq.w #1,d2 */
    push_long(m, r, 0x0004CD76u); goto L_04CDB4;   /* 0x04CD74 bsr $4cdb4 */
L_04CD76:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04CD76 move.l (a7)+,d0 */
    r->d[1] = 0u;                                                       /* 0x04CD78 moveq #$0,d1 */
    r->a[7] += 4u; return 0;                                            /* 0x04CD7A rts */
L_04CD7C:
    push_long(m, r, r->d[0]);                                           /* 0x04CD7C move.l d0,-(a7) */
    push_long(m, r, r->a[0]);                                           /* 0x04CD7E move.l a0,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x04CD80 add.w d2,d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x04CD82 move.w d0,-(a7) */
    push_long(m, r, 0x0004CD86u); goto L_04CDB4;   /* 0x04CD84 bsr $4cdb4 */
L_04CD86:
    push_word(m, r, 0x0001u);                                           /* 0x04CD86 move.w #$1,-(a7) */
    push_long(m, r, 0x0004CD8Eu); r->pc = 0x00000A86u; return 1;        /* 0x04CD8A jsr $a86.w */
L_04CD8E:
    r->a[7] += 2u;                                                      /* 0x04CD8E addq.l #2,a7 */
    r->d[2] = 0xFFFFFFFFu;                                              /* 0x04CD90 moveq #$ff,d2 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x04CD92 move.w (a7)+,d1 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04CD94 movea.l (a7)+,a0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04CD96 move.l (a7)+,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x04CD98 addq.w #1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[1])); /* 0x04CD9A sub.w d1,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x04CD9C swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04CD9E add.w d1,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x04CDA0 swap d0 */
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u;       /* 0x04CDA2 lea $0(a0,d1.w*2),a0 */
    goto L_04CD5C;                                                      /* 0x04CDA6 bra $4cd5c */
L_04CDA8:
    push_word(m, r, 0x0001u);                                           /* 0x04CDA8 move.w #$1,-(a7) */
    push_long(m, r, 0x0004CDB0u); r->pc = 0x00000A86u; return 1;        /* 0x04CDAC jsr $a86.w */
L_04CDB0:
    r->a[7] += 2u;                                                      /* 0x04CDB0 addq.l #2,a7 */
    r->d[2] = 0xFFFFFFFFu;                                              /* 0x04CDB2 moveq #$ff,d2 */
L_04CDB4:
    push_long(m, r, 0x0004CDB8u);                                       /* 0x04CDB4 jsr $27fa.w */
    if (kk_0027fa_local(m, r) != 0) goto L_04CDA8;                      /* 0x04CDB8 bne $4cda8 */
    r->a[7] += 4u; return 0;                                            /* 0x04CDBA rts */
}

int Kk_04CD5A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    for (;;) {
        rc = run(m, r);
        if (rc < 0) return -1;
        if (rc == 1) return 0;
        r->pc = rd32(m, r->a[7] - 4u);      /* where the rts went */
        if (r->pc != 0x0004CD76u && r->pc != 0x0004CD86u) return 0;
    }
}
