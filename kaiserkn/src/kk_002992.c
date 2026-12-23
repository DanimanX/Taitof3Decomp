/* ROM 0x002992: mark palette dirty, expand palette data via handler at A2+0x12, and queue 0x002F46 upload to CRAM. */
#include "kk_auto.h"

/* ROM 0x00298A: zero-fill D3+1 longs at (A4)+. */
static int sKk_00298A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt = (uint16_t)(r->d[3] & 0xFFFFu);

    do {
        wr32(m, r->a[4], 0u);                                      /* 0x00298A clr.l (a4)+ */
        r->a[4] += 4u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x00298C dbra d3,$298a */
    } while (cnt != 0xFFFFu);

    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->a[7] += 4u;                                                 /* 0x002990 rts */
    return 0;
}

/* ROM 0x002D9A: reserve a slot in A5-0x28C queue for 0x002F46 copy; returns 1 on success (Z=1), 0 if full (Z=0). */
static int sKk_002D9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret_2d9e;
    uint16_t d1w;
    int found = 0;

    push_long(m, r, 0x00002D9Eu);                                  /* 0x002D9A jsr $2c92(pc) */
    ret_2d9e = rd32(m, r->a[7]);                                   /* 0x002C92 move.l (a7)+,d1 */
    r->a[7] += 4u;
    r->d[1] = ret_2d9e;
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                      /* 0x002C98 move.l d1,-(a7) */

    r->a[0] = r->a[5] - 0x028Cu;                                   /* 0x002C9A lea.l -$28c(a5),a0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x002C9E moveq #$f,d1 */
    d1w = 0x000Fu;
    for (;;) {
        if (rd32(m, r->a[0]) == 0u) {                              /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
            found = 1;
            break;
        }
        r->a[0] += 0x12u;                                          /* 0x002CA4 lea.l $12(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (d1w == 0xFFFFu) {
            r->d[1] = set_word(r->d[1], 0xFFFFu);
            break;
        }
    }
    r->a[7] += 4u;                                                 /* 0x002CAC rts */

    if (!found) {                                                  /* 0x002D9E bne.w $2c8c */
        r->a[0] = rd32(m, r->a[7]);                                /* 0x002C8C movem.l (a7)+,a0-a1 */
        r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[7] += 4u;                                             /* 0x002C90 rts */
        return 0;
    }

    r->a[1] = 0x00002F46u;                                         /* 0x002DA2 lea.l $2f46(pc),a1 ; 0x002DA6 bra.w $2c70 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7]));                    /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));               /* 0x002C78 move.l $4(a7),$e(a0) */

    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    {
        uint16_t seq = (uint16_t)(rd16(m, r->a[5] - 0x016Cu) + 1u);/* 0x002CB0..0x002CB4 */
        if (seq == 0u) {                                           /* 0x002CB6 bne.b $2cba */
            r->d[1] = 0x00000001u;                                 /* 0x002CB8 moveq #$1,d1 */
            seq = 1u;
        } else {
            r->d[1] = set_word(r->d[1], seq);
        }
        wr16(m, r->a[5] - 0x016Cu, seq);                           /* 0x002CBA move.w d1,-$16c(a5) */
        wr16(m, r->a[0], seq);                                     /* 0x002CBE move.w d1,(a0) */
    }
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */

    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[7] += 4u;                                                 /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 1;
}

int Kk_002992(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t target;
    uint16_t d0w;
    int ok;

    if (r->pc == 0x0029E4u) {                                      /* retry state: the DMA queue was full */
        r->a[0] = rd32(m, a2 + 0x0Eu);                             /* 0x0029E4 movea.l $e(a2),a0 */
        r->pc = rd32(m, r->a[7]);                                  /* where every rts below goes */
        goto L_0029CC;                                             /* 0x0029E8 bra.b $29cc */
    }

    wr32(m, a2 + 6u, rd32(m, a2 + 6u) & 0x1FFF1FFFu);              /* 0x002992 andi.l #$1fff1fff,$6(a2) */
    wr16(m, a2 + 0x0Cu, rd16(m, a2 + 0x0Cu) & 0x7FFFu);            /* 0x00299A andi.w #$7fff,$c(a2) */
    r->d[0] = rd32(m, a2 + 6u);                                    /* 0x0029A0 move.l $6(a2),d0 */

    push_long(m, r, 0x000029A8u);                                  /* 0x0029A4 jsr $2938(pc) */
    if (Kk_002938(m, r) < 0) {
        return -1;
    }

    r->a[3] = rd32(m, a2 + 0x0Eu);                                 /* 0x0029A8 movea.l $e(a2),a3 */
    r->a[4] = a2 + 0xDAu;                                          /* 0x0029AC lea.l $da(a2),a4 */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 8u));                 /* 0x0029B0 move.w $8(a2),d3 */

    target = rd32(m, a2 + 0x12u);                                  /* 0x0029B4 jsr ([$12,a2]) */
    push_long(m, r, 0x000029BAu);
    if (target == 0x0000298Au) {
        if (sKk_00298A(m, r) < 0) {
            return -1;
        }
    } else if (target == 0x00002E3Au) {
        if (Kk_002E3A(m, r) < 0) {
            return -1;
        }
    } else {
        return -1; /* not counted: impossible, 0028AA stores only these two handlers */
    }

    d0w = (uint16_t)(rd16(m, a2 + 6u) << 2);                       /* 0x0029BA..0x0029BE move.w $6(a2),d0 ; lsl.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = 0x00440000u + (uint32_t)(int32_t)(int16_t)d0w;       /* 0x0029C0 lea.l $440000(d0.w),a0 */
    wr32(m, a2 + 0x0Eu, r->a[0]);                                  /* 0x0029C8 move.l a0,$e(a2) */

L_0029CC:
    r->a[1] = a2 + 0x1Au;                                          /* 0x0029CC lea.l $1a(a2),a1 */
    r->d[0] = (uint32_t)rd16(m, a2 + 8u);                          /* 0x0029D0..0x0029D2 moveq #0,d0 ; move.w $8(a2),d0 */

    push_long(m, r, 0x000029DAu);                                  /* 0x0029D6 jsr $2d9a.w */
    ok = sKk_002D9A(m, r);
    if (!ok) {                                                     /* 0x0029DA beq.b $29ea */
        wr32(m, a2, 0x000029E4u);                                  /* 0x0029DC move.l #$29e4,(a2) */
        r->a[7] += 4u;                                             /* 0x0029E2 rts */
        return 0;
    }

    wr32(m, a2 + 0x12u, r->a[0]);                                  /* 0x0029EA move.l a0,$12(a2) */
    wr16(m, a2 + 0x16u, rd16(m, r->a[0]));                         /* 0x0029EE move.w (a0),$16(a2) */
    wr32(m, a2, 0x000029FAu);                                      /* 0x0029F2 move.l #$29fa,(a2) */
    r->a[7] += 4u;                                                 /* 0x0029F8 rts */
    return 0;
}
