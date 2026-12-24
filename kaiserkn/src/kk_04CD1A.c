/* ROM 0x04CD1A: tile-upload task helper: reads a count word from (A3)+, computes block count via 0x002964,
 * and uploads 0x40-byte chunks via 0x0027FA, yielding one frame via 0x000A86 when busy or after 5 chunks. */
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
    r->d[1] = cnt;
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

int Kk_04CD1A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    switch (r->pc) {
    case 0x04CD58u:                                                  /* 0x04CD58 rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    case 0x04CD1Au: break;
    case 0x04CD38u: goto L_04CD38;
    default: return -1;
    }

    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x04CD1A swap d0 */
    {
        uint16_t w = rd16(m, r->a[3]);
        r->a[3] += 2u;                                               /* 0x04CD1C move.w (a3)+,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if ((int16_t)w < 0) {                                        /* 0x04CD1E bmi.b $4cd58 */
            r->pc = 0x0004CD58u;
            return 0;
        }
    }
    push_long(m, r, 0x0004CD24u);                                    /* 0x04CD20 jsr $2964.w */
    if (Kk_002964(m, r) < 0) return -1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);         /* 0x04CD24 move.w d0,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 1u); /* 0x04CD26 addq.w #$1,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | ((uint16_t)r->d[2] >> 5);    /* 0x04CD28 lsr.w #$5,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - 1u); /* 0x04CD2A subq.w #$1,d2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x001Fu;                     /* 0x04CD2C move.w #$1f,d0 */

L_04CD30:
    push_word(m, r, 0x0001u);                                        /* 0x04CD30 move.w #$1,-(a7) */
    push_long(m, r, 0x0004CD38u);                                    /* 0x04CD34 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04CD38:
    r->a[7] += 2u;                                                   /* 0x04CD38 addq.l #$2,a7 */
    r->d[3] = 4u;                                                    /* 0x04CD3A moveq #$4,d3 */

L_04CD3C:
    r->a[0] = r->a[3];                                               /* 0x04CD3C movea.l a3,a0 */
    push_long(m, r, 0x0004CD42u);                                    /* 0x04CD3E jsr $27fa.w */
    if (kk_0027fa_local(m, r) != 0) goto L_04CD30;                   /* 0x04CD42 bne.b $4cd30 */
    {
        uint16_t d3w = (uint16_t)((uint16_t)r->d[3] - 1u);           /* 0x04CD44 subq.w #$1,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        if ((int16_t)d3w < 0) goto L_04CD30;                         /* 0x04CD46 bmi.b $4cd30 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x04CD48 swap d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0020u); /* 0x04CD4A addi.w #$20,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x04CD4E swap d0 */
    r->a[3] += 0x40u;                                                /* 0x04CD50 lea.l $40(a3),a3 */
    cnt = (uint16_t)r->d[2];                                         /* 0x04CD54 dbra d2,$4cd3c */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(cnt - 1u);
    if (cnt != 0u) goto L_04CD3C;

    r->pc = 0x0004CD58u;                                             /* 0x04CD58 rts */
    return 0;
}
