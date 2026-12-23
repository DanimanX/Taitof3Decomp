/* ROM 0x0029FA: step palette fade channels toward target buffer and queue packed-RGB CRAM upload. */
#include "kk_auto.h"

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

/* ROM 0x002CAE: advance A0 by 4 and store next non-zero DMA sequence ID (A5-0x16C) at (A0). */
static int sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1_w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);        /* 0x002CB0..0x002CB4 */
    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    if (d1_w == 0u) {                                              /* 0x002CB6 bne.b $2cba */
        d1_w = 1u;                                                 /* 0x002CB8 moveq #$1,d1 */
    }
    r->d[1] = d1_w;
    wr16(m, a5 - 0x016Cu, d1_w);                                   /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, r->a[0], d1_w);                                        /* 0x002CBE move.w d1,(a0) */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */
    return 0;
}

/* ROM 0x002D8A: queue an unpacked-RGB palette upload (handler 0x002EF4) from A0 to A1, count D0; returns 0 on success (Z=1). */
static int sKk_002D8A(const f3mem_t *m, f3regs_t *r)
{
    int z_neq;
    push_long(m, r, 0x00002D8Eu);                                  /* 0x002D8A jsr $2c92(pc) */
    z_neq = sKk_002C92(m, r);
    if (z_neq != 0) {                                              /* 0x002D8E bne.w $2c8c */
        /* 0x002C8C (no capture reaches it yet, not counted) */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 12u;
        return 1;
    }
    r->a[1] = 0x00002EF4u;                                         /* 0x002D92 lea.l $2ef4(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0xAu, rd32(m, r->a[7] + 0u));                /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, r->a[0] + 0xEu, rd32(m, r->a[7] + 4u));                /* 0x002C78 move.l $4(a7),$e(a0) */
    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    sKk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[1] = rd32(m, r->a[7] + 4u);                               /* 0x002C86..0x002C88 */
    r->a[7] += 12u;                                                /* 0x002C8A rts */
    return 0;
}

int Kk_0029FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t seq;
    uint16_t d0_w, d1_w, d2_w, d3_w, d4_w;
    uint8_t d7_b;
    uint32_t a3;
    int z_neq;

    if (r->pc == 0x002A68u) goto L_002A68;                         /* handler left in (A2) while no DMA slot was free */

    seq = rd16(m, rd32(m, a2 + 0x12u));                            /* 0x0029FA move.w ([$12,a2]),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | seq;
    if (seq == rd16(m, a2 + 0x16u)) {                              /* 0x002A00 cmp.w $16(a2),d0 ; 0x002A04 beq.b $29f8 */
        r->a[7] += 4u;                                             /* 0x0029F8 rts */
        return 0;
    }

    wr16(m, a2 + 6u, 0u);                                          /* 0x002A06 clr.w $6(a2) */
    d0_w = rd16(m, a2 + 0xCu);                                     /* 0x002A0A move.w $c(a2),d0 */
    wr16(m, a2 + 6u, (uint16_t)(rd16(m, a2 + 6u) + d0_w));         /* 0x002A0E add.w d0,$6(a2) */
    a3 = a2 + 0x1Au;                                               /* 0x002A12 lea.l $1a(a2),a3 */
    d2_w = rd16(m, a2 + 8u);                                       /* 0x002A16 move.w $8(a2),d2 */
    d0_w = (uint16_t)(d2_w + d2_w);                                /* 0x002A1A..0x002A1C */
    d2_w = (uint16_t)(d2_w + d0_w + 2u);                           /* 0x002A1E..0x002A20 */
    d3_w = (uint16_t)rd8(m, a2 + 0xBu);                            /* 0x002A22..0x002A24 */
    r->d[3] = (uint32_t)d3_w;
    d7_b = 0u;                                                     /* 0x002A28 moveq #$0,d7 */
    r->d[7] = 0u;
    d1_w = (uint16_t)(r->d[1] & 0xFFFFu);
    d4_w = (uint16_t)(r->d[4] & 0xFFFFu);

    do {
        uint8_t cur = rd8(m, a3);                                  /* 0x002A2A..0x002A2C move.b (a3),d0 */
        uint8_t tgt = rd8(m, a3 + 0xC0u);                          /* 0x002A2E..0x002A30 move.b $c0(a3),d1 */
        uint16_t diff = (uint16_t)((uint16_t)cur - (uint16_t)tgt); /* 0x002A34 sub.w d1,d0 */
        d0_w = diff;
        d1_w = (uint16_t)tgt;
        if (diff == 0u) {                                          /* 0x002A36 bne.b $2a40 */
            a3 += 1u;                                              /* 0x002A38 addq.w #$1,a3 */
        } else {
            d4_w = diff;                                           /* 0x002A40 move.w d0,d4 */
            if ((d4_w & 0x8000u) != 0u) {                          /* 0x002A42 bpl.b $2a46 */
                d4_w = (uint16_t)(0u - d4_w);                      /* 0x002A44 neg.w d4 */
            }
            if (d4_w <= d3_w) {                                    /* 0x002A46 cmp.w d3,d4 ; 0x002A48 bhi.b $2a4e */
                wr8(m, a3, (uint8_t)d1_w);                         /* 0x002A4A move.b d1,(a3)+ */
                a3 += 1u;
            } else {
                d1_w = d3_w;                                       /* 0x002A4E move.w d3,d1 */
                if ((d0_w & 0x8000u) == 0u) {                      /* 0x002A50 tst.w d0 ; 0x002A52 bmi.b $2a56 */
                    d1_w = (uint16_t)(0u - d1_w);                  /* 0x002A54 neg.w d1 */
                }
                wr8(m, a3, (uint8_t)(cur + (uint8_t)d1_w));        /* 0x002A56 add.b d1,(a3)+ */
                a3 += 1u;
            }
            d7_b = 0xFFu;                                          /* 0x002A58 st.b d7 */
        }
    } while (d2_w-- != 0u);                                        /* 0x002A3A / 0x002A5A dbra d2,$2a2a */

    r->a[3] = a3;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2_w;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4_w;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7_b;

    wr8(m, a2 + 0x18u, d7_b);                                      /* 0x002A5E move.b d7,$18(a2) */
    wr32(m, a2, 0x00002A68u);                                      /* 0x002A62 move.l #$2a68,(a2) */

L_002A68:
    r->d[0] = (uint32_t)rd16(m, a2 + 8u);                          /* 0x002A68..0x002A6A moveq #0,d0 ; move.w $8(a2),d0 */
    r->a[0] = a2 + 0x1Au;                                          /* 0x002A6E lea.l $1a(a2),a0 */
    r->a[1] = rd32(m, a2 + 0xEu);                                  /* 0x002A72 movea.l $e(a2),a1 */

    push_long(m, r, 0x00002A7Au);                                  /* 0x002A76 jsr $2d8a.w */
    z_neq = sKk_002D8A(m, r);

    if (z_neq == 0) {                                              /* 0x002A7A beq.b $2a8a */
        wr32(m, a2 + 0x12u, r->a[0]);                              /* 0x002A8A move.l a0,$12(a2) */
        wr16(m, a2 + 0x16u, rd16(m, r->a[0]));                     /* 0x002A8E move.w (a0),$16(a2) */
        wr32(m, a2, 0x00002A9Au);                                  /* 0x002A92 move.l #$2a9a,(a2) */
    } else {
        int16_t cnt6 = (int16_t)rd16(m, a2 + 6u);
        if (cnt6 > 0) {                                            /* 0x002A7C tst.w $6(a2) ; 0x002A80 ble.b $2a88 */
            wr16(m, a2 + 6u, (uint16_t)(cnt6 - 0x10));             /* 0x002A82 subi.w #$10,$6(a2) */
        }
    }
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x002A88 / 0x002A98 rts */
    return 0;
}
