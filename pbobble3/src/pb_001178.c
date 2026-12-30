/* ROM 0x001178: TRAP #6 handler; save task SP at *(A5-0x29B4), check task A5-0x29BA event bit (SP+8 & 0xF) in A5-0x292C, deliver event payload into D0 or yield to 0x001404. */
#include "pb_auto.h"

int Pb_001178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    uint32_t a6;
    uint32_t a3;
    uint16_t d1w;
    uint32_t i;

    r->sr |= 0x0700u;                               /* 0x001178 ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x00117C movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0u; i < 8u; i++) {
        wr32(m, save_sp + i * 4u, r->d[i]);
    }
    for (i = 0u; i < 7u; i++) {
        wr32(m, save_sp + 32u + i * 4u, r->a[i]);
    }

    a6 = rd32(m, a5 - 0x29B4u);                     /* 0x001180 movea.l -$29b4(a5), a6 */
    wr32(m, a6, save_sp);                           /* 0x001184 move.l a7, (a6) */
    a3 = rd32(m, a5 - 0x29B0u);                     /* 0x001186 movea.l -$29b0(a5), a3 */
    d1w = rd16(m, a5 - 0x29BAu);                    /* 0x00118A move.w -$29ba(a5), d1 */

    if (d1w <= 0x000Fu) {                           /* 0x00118E..0x001192 cmpi.w #$f, d1 ; bhi.w $11d0 */
        uint32_t a4 = a5 - 0x292Cu;                 /* 0x001198 lea.l -$292c(a5), a4 */
        uint16_t d2w;
        uint32_t d3;
        uint32_t bit;
        uint16_t d3w;

        d1w = (uint16_t)(d1w + d1w);                /* 0x00119C add.w d1, d1 */
        d2w = rd16(m, a4 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x00119E move.w (a4, d1.w), d2 */
        d3 = rd32(m, save_sp + 0x44u);              /* 0x0011A2 move.l $44(a7), d3 */
        d3 = set_word(d3, (uint16_t)(d3 & 0x000Fu)); /* 0x0011A6 andi.w #$f, d3 */
        bit = 1u << (d3 & 0x0Fu);

        if ((d2w & bit) != 0u) {                    /* 0x0011AA..0x0011AC bset d3, d2 ; beq.b $11be */
            /* 0x0011AE..0x0011BA (no capture reaches it yet, not counted) */
            return -1;
        }

        d2w |= (uint16_t)bit;
        wr16(m, a4 + (uint32_t)(int32_t)(int16_t)d1w, d2w); /* 0x0011BE move.w d2, (a4, d1.w) */
        wr8(m, a3 + 1u, (uint8_t)d3);               /* 0x0011C2 move.b d3, $1(a3) */
        d1w = (uint16_t)(d1w << 3);                 /* 0x0011C6 asl.w #$3, d1 */
        d3w = (uint16_t)((uint16_t)d3 << 2);        /* 0x0011C8 asl.w #$2, d3 */
        d1w = (uint16_t)(d1w + d3w);                /* 0x0011CA add.w d3, d1 */
        wr32(m, save_sp, rd32(m, a4 + 0x20u + (uint32_t)(int32_t)(int16_t)d1w)); /* 0x0011CC move.l $20(a4, d1.w), (a7) */
    }

    for (i = 0u; i < 8u; i++) {                     /* 0x0011D0 movem.l (a7)+, d0-d7/a0-a6 */
        r->d[i] = rd32(m, save_sp + i * 4u);
    }
    for (i = 0u; i < 7u; i++) {
        r->a[i] = rd32(m, save_sp + 32u + i * 4u);
    }
    r->sr = rd16(m, sp);                            /* 0x0011D4 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
