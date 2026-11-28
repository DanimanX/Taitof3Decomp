/* ROM 0x14ECAE: 5-frame "arrow" blink driver - tick A5+0x3762 down (reload 4)
 * and the 14-step index A5+0x3764 (wrapping at 0x0D); when a pool entry is
 * free (A5+0x1CF0 != 0) push an 18-byte render record (0x3AB12 + index*8,
 * 0,0,8,0,0x16,0,0) at *(A5+0x1D00) and rewind that pointer. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits (the captures show
 * MAME leaving the high half of D0 untouched across the 0x14ECD0 move.w). */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_14ECAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t a0;
    uint16_t v;
    static const uint32_t tbl[14] = {         /* 0x14ED04: 0x3AB12 + i*8 */
        0x0003AB12u, 0x0003AB1Au, 0x0003AB22u, 0x0003AB2Au, 0x0003AB32u,
        0x0003AB3Au, 0x0003AB42u, 0x0003AB4Au, 0x0003AB52u, 0x0003AB5Au,
        0x0003AB62u, 0x0003AB6Au, 0x0003AB72u, 0x0003AB7Au
    };

    /* 0x14ECAE subq.w #1,$3762(a5) ; bgt.w $14ecd0 */
    v = (uint16_t)(rd16(m, a5 + 0x3762u) - 1u);
    wr16(m, a5 + 0x3762u, v);
    if ((int16_t)v <= 0) {
        wr16(m, a5 + 0x3762u, 4u);                  /* 0x14ECB6 move.w #$4 */
        /* 0x14ECBC addq.w #1,$3764(a5) */
        v = (uint16_t)(rd16(m, a5 + 0x3764u) + 1u);
        wr16(m, a5 + 0x3764u, v);
        if ((uint16_t)v > 0x0Du)                    /* 0x14ECC0 cmpi.w #$d ; bls */
            wr16(m, a5 + 0x3764u, 0u);              /* 0x14ECCA move.w #$0 */
    }

    d0 = wset(r->d[0], rd16(m, a5 + 0x3764u));      /* 0x14ECD0 move.w $3764(a5),d0 */
    if (rd16(m, a5 + 0x1CF0u) == 0u) {              /* 0x14ECD4 tst.w $1cf0(a5) */
        r->d[0] = d0;
        r->a[7] = sp + 4u;                          /* 0x14ED02 rts */
        return 0;
    }

    a0 = rd32(m, a5 + 0x1D00u);                     /* 0x14ECDA movea.l $1d00(a5),a0 */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x14ECDE clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x14ECE0 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0016u);                 /* 0x14ECE2 move.w #$16,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x14ECE6 move.w #$0,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x0008u);                 /* 0x14ECEA move.w #$8,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x14ECEE clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x14ECF0 clr.w -(a0) */
    a0 -= 4u;                                       /* 0x14ECF2 move.l tbl(pc,d0.w),-(a0) */
    wr32(m, a0, tbl[d0 & 0x0Fu]);

    /* 0x14ECF6/0x14ECF8 nop : 0x14ECFA subq.w #1,$1cf0(a5) */
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);                      /* 0x14ECFE move.l a0,$1d00(a5) */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 0x14ED02 rts */
    return 0;
}
