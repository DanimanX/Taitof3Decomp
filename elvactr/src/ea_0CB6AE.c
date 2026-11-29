/* ROM 0x0CB6AE: one step of the A5+0x1C5E/0x1C60 ring-buffer emitter.  It ages
 * the two frame counters (reloading 7 / 2 on underflow), computes the display
 * value 0x420 - A5+0x1C5C - A5+0x1BCC into A5+0x1C9E, and -- only when that
 * value is out of the ROM's swapped signed bound pair {0x4E75,0xFFF1} and the
 * A5+0x1CF0 queue is non-empty -- walks A5+0x1D00 back by 18 bytes, filling
 * the next display record with the handler pointer A5+0x1C5E selects from the
 * long table at 0x0CB79C. */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: the following bcs (carry) means "outside" the SIGNED,
 * inclusive bound pair {lo,hi} read at the operand. */
static int cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr);
    int16_t hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

int Ea_0CB6AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0, a1;
    uint16_t w;

    /* 0x0CB6AE subq.w #1,$1C60(a5) ; 0x0CB6B2 bpl $0CB6C6 -- the branch skips
     * BOTH counter blocks, so A5+0x1C5E only ages when A5+0x1C60 wraps. */
    w = (uint16_t)(rd16(m, a5 + 0x1C60u) - 1u);
    wr16(m, a5 + 0x1C60u, w);
    if ((int16_t)w < 0) {
        wr16(m, a5 + 0x1C60u, 7u);                            /* 0x0CB6B4 */
        /* 0x0CB6BA subq.w #1,$1C5E(a5) ; 0x0CB6BE bpl ; 0x0CB6C0 move.w #$2 */
        w = (uint16_t)(rd16(m, a5 + 0x1C5Eu) - 1u);
        wr16(m, a5 + 0x1C5Eu, w);
        if ((int16_t)w < 0)
            wr16(m, a5 + 0x1C5Eu, 2u);
    }

    d0 = set_word(d0, 0x0420u);                                    /* 0x0CB6C6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1C5Cu))); /* 0x0CB6CA */
    wr16(m, a5 + 0x1C9Eu, (uint16_t)d0);                           /* 0x0CB6CE */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCCu))); /* 0x0CB6D2 */

    /* 0x0CB6D6 cmp2.w $0CB710(pc),d0 ; 0x0CB6DC bcs.b $0CB710 (the rts) */
    if (cmp2_out(m, 0x0CB710u, (uint16_t)d0))
        goto done;

    a1 = 0x0CB79Cu;                                                /* 0x0CB6DE lea */
    d1 = set_word(d1, rd16(m, a5 + 0x1C5Eu));                      /* 0x0CB6E2 */
    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4)); /* 0x0CB6E6 */

    if (rd16(m, a5 + 0x1CF0u) == 0)                                /* 0x0CB6EA tst/beq */
        goto done;

    /* 0x0CB6F0..0x0CB706: 18-byte record pushed backwards. */
    a0 = rd32(m, a5 + 0x1D00u);
    a0 -= 2u; wr16(m, a0, 0u);                                     /* 0x0CB6F4 clr.w */
    a0 -= 2u; wr16(m, a0, 0u);                                     /* 0x0CB6F6 clr.w */
    a0 -= 2u; wr16(m, a0, 0x000Eu);                                /* 0x0CB6F8 move.w #$E */
    a0 -= 2u; wr16(m, a0, (uint16_t)d0);                           /* 0x0CB6FC move.w d0 */
    a0 -= 2u; wr16(m, a0, 0u);                                     /* 0x0CB6FE move.w #0 */
    a0 -= 2u; wr16(m, a0, 0u);                                     /* 0x0CB702 clr.w */
    a0 -= 2u; wr16(m, a0, 0u);                                     /* 0x0CB704 clr.w */
    a0 -= 4u; wr32(m, a0, a1);                                     /* 0x0CB706 move.l a1 */

    w = (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u);                    /* 0x0CB708 subq.w #1 */
    wr16(m, a5 + 0x1CF0u, w);
    wr32(m, a5 + 0x1D00u, a0);                                     /* 0x0CB70C */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                                             /* 0x0CB710 rts */
    return 0;
}
