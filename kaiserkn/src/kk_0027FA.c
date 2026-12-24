/* ROM 0x0027FA: mark palette range dirty and queue a packed-RGB upload from A0, preserving A0 only on queue failure. */
#include "kk_auto.h"

/* ROM 0x0027D8: mark dirty and unpack D0 into D0=start (low word), D1.w=count. */
static int sKk_0027D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    push_long(m, r, 0x000027DCu);                                  /* 0x0027D8 jsr $2938(pc) */
    Kk_002938(m, r);
    d0 = r->d[0] & 0x1FFF1FFFu;                                    /* 0x0027DC andi.l #$1fff1fff,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d0 & 0xFFFFu);            /* 0x0027E2 move.w d0,d1 */
    r->d[0] = (d0 << 16) | (d0 >> 16);                             /* 0x0027E4 swap d0 */
    r->a[7] += 4u;                                                 /* 0x0027E6 rts */
    return 0;
}

/* ROM 0x002C92: save A0-A1 on caller stack and find a free DMA slot at A5-0x28C. */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 move.l (a7)+,d1 */
    uint32_t a0 = r->a[5] - 0x028Cu;                               /* 0x002C9A lea.l -$28c(a5),a0 */
    uint16_t cnt = 15u;                                            /* 0x002C9E moveq #$f,d1 */
    int found = 0;

    r->a[7] -= 4u;                                                 /* 0x002C94 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);                                          /* 0x002C98 move.l d1,-(a7) */

    do {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
            found = 1;
            break;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
    } while (cnt-- != 0u);                                         /* 0x002CA8 dbra d1,$2ca0 */

    r->a[0] = a0;
    r->d[1] = cnt;                                                 /* moveq #$f,d1 cleared the high word */
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    return found ? 0 : 1;
}

/* ROM 0x002D7A: queue a packed-RGB palette upload (handler 0x002E84), returns 0 on success (Z=1). */
static int sKk_002D7A(const f3mem_t *m, f3regs_t *r)
{
    int z_neq;
    push_long(m, r, 0x00002D7Eu);                                  /* 0x002D7A jsr $2c92(pc) */
    z_neq = sKk_002C92(m, r);
    if (z_neq != 0) {                                              /* 0x002D7E bne.w $2c8c */
        r->a[0] = rd32(m, r->a[7] + 0u);                           /* 0x002C8C movem.l (a7)+,a0-a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 12u;                                            /* 0x002C90 rts */
        return 1;
    }
    r->a[1] = 0x00002E84u;                                         /* 0x002D82 lea.l $2e84(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0xAu, rd32(m, r->a[7] + 0u));                /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, r->a[0] + 0xEu, rd32(m, r->a[7] + 4u));                /* 0x002C78 move.l $4(a7),$e(a0) */
    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    Kk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[1] = rd32(m, r->a[7] + 4u);                               /* 0x002C86..0x002C88 */
    r->a[7] += 12u;                                                /* 0x002C8A rts */
    return 0;
}

/* ROM 0x0027E8: set A1 = 0x440000 + D0.w*4, D0 = D1.w, and call 0x002D7A. */
static int sKk_0027E8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0_w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d1_w = (uint16_t)(r->d[1] & 0xFFFFu);
    int z_neq;
    r->a[1] = 0x00440000u + (uint32_t)((int32_t)(int16_t)d0_w * 4); /* 0x0027E8 lea.l $440000(d0.w*4),a1 */
    r->d[0] = (uint32_t)d1_w;                                      /* 0x0027F0..0x0027F2 */
    push_long(m, r, 0x000027F8u);                                  /* 0x0027F4 jsr $2d7a.w */
    z_neq = sKk_002D7A(m, r);
    r->a[7] += 4u;                                                 /* 0x0027F8 rts */
    return z_neq;
}

int Kk_0027FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int z_neq;

    r->a[7] = sp - 8u;                                             /* 0x0027FA movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    push_long(m, r, 0x00002800u);                                  /* 0x0027FE bsr.b $27d8 */
    sKk_0027D8(m, r);

    push_long(m, r, 0x00002802u);                                  /* 0x002800 bsr.b $27e8 */
    z_neq = sKk_0027E8(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x002804 / 0x00280C movem.l (a7)+,d0[/a0] */
    if (z_neq != 0) {                                              /* 0x002802 bne.b $280c */
        r->a[0] = rd32(m, r->a[7] + 4u);                           /* 0x00280C movem.l (a7)+,d0/a0 */
    }
    r->a[7] = sp + 4u;                                             /* 0x002808..0x00280A / 0x002810 rts */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | (r->sr & 8u) | (z_neq == 0 ? 4u : 0u)); /* its flags: a beq / bmi after the rts reads them */
    return 0;
}
