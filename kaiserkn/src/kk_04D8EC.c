/* ROM 0x04D8EC: decrement timer byte A2+1 when pause flags A5+0x5796/0x13A9 are clear, and reload/queue palette task (0x002D50 or 0x002D2C) on zero. */
#include "kk_auto.h"

/* ROM 0x002C92: save A0-A1 below return address and find a free slot in A5-0x28C (returns 1 if found). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 move.l (a7)+,d1 */
    uint32_t a0;
    uint16_t cnt;

    r->a[7] += 4u;
    r->a[7] -= 8u;                                                 /* 0x002C94 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);                                          /* 0x002C98 move.l d1,-(a7) */

    a0 = r->a[5] - 0x028Cu;                                        /* 0x002C9A lea.l -$28c(a5),a0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x002C9E moveq #$f,d1 */
    cnt = 0x000Fu;

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], cnt);
            r->a[7] += 4u;                                         /* 0x002CAC rts */
            return 1;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
        cnt = (uint16_t)(cnt - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], cnt);
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    return 0;
}

/* ROM 0x002CAE: advance A0 by 4 and assign the next non-zero sequence id at A5-0x16C. */
static void sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w;

    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);                  /* 0x002CB0..0x002CB4 move.w -$16c(a5),d1 ; addq.w #$1,d1 */
    if (d1w == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        /* 0x002CB8 (not run in this copy, not counted here: validated in another file) */
        r->d[1] = 1u;
        d1w = 1u;
    } else {
        r->d[1] = set_word(r->d[1], d1w);
    }
    wr16(m, a5 - 0x016Cu, d1w);                                    /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, r->a[0], d1w);                                         /* 0x002CBE move.w d1,(a0) */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */
}

/* ROM 0x002D2C: queue a 0x002DF6 task into the 16-slot queue at A5-0x28C. */
static int sKk_002D2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x00002D30u);                                  /* 0x002D2C jsr $2c92(pc) */
    if (!sKk_002C92(m, r)) {                                       /* 0x002D30 bne.w $2c8c */
        /* 0x002C8C (not run in this copy, not counted here: validated in another file) */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] = sp + 4u;
        return 0;
    }

    r->a[1] = 0x00002DF6u;                                         /* 0x002D34 lea.l $2df6(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002D38 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));               /* 0x002D3C move.l $4(a7),$e(a0) */
    push_long(m, r, 0x00002D46u);                                  /* 0x002D42 jsr $2cae(pc) */
    sKk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002D46 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002D4A moveq #$0,d1 */
    r->a[7] += 4u;                                                 /* 0x002D4C bra.w $2c86 ; 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] = sp + 4u;                                             /* 0x002C8A rts */
    return 0;
}

int Kk_04D8EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint8_t cnt;
    uint16_t val;

    if (rd8(m, a5 + 0x5796u) != 0u || (rd8(m, a5 + 0x13A9u) & 1u) != 0u) { /* 0x04D8EC..0x04D8F8 */
        r->a[7] += 4u;                                             /* 0x04D904 rts */
        return 0;
    }

    a0 = rd32(m, a2 - 8u);                                         /* 0x04D8FA movea.l -$8(a2),a0 */
    r->a[0] = a0;
    cnt = (uint8_t)(rd8(m, a2 + 1u) - 1u);                         /* 0x04D8FE subq.b #$1,$1(a2) */
    wr8(m, a2 + 1u, cnt);
    if (cnt != 0u) {                                               /* 0x04D902 beq.b $4d8d6 */
        r->a[7] += 4u;                                             /* 0x04D904 rts */
        return 0;
    }

    r->a[1] = rd32(m, a0);                                         /* 0x04D8D8 movea.l (a0),a1 */
    r->d[0] = (uint32_t)rd16(m, a0 + 4u);                          /* 0x04D8D6..0x04D8DA moveq #0,d0 ; move.w $4(a0),d0 */
    val = rd16(m, a0 + 6u);                                        /* 0x04D8DE move.w $6(a0),(a2) */
    wr16(m, a2, val);
    if ((int16_t)val >= 0) {                                       /* 0x04D8E2 bmi.b $4d8e8 */
        return Kk_002D50(m, r);                                    /* 0x04D8E4 jmp $2d50.w */
    }
    return sKk_002D2C(m, r);                                       /* 0x04D8E8 jmp $2d2c.w */
}
