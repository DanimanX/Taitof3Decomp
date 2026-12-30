/* ROM 0x0B1DF6: scan (0x41F788 + 1) 16-byte grid slots from A4 for active (+0 bit 7) entries matching D0.b at +2, setting +1 bit 0 and 0x41F844 bit 4, then clear A0+0..2. */
#include "pb_auto.h"

int Pb_0B1DF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint32_t inner_sp = save_sp - 4u;
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[4];
    uint32_t d1 = r->d[1];
    uint16_t d1w;
    uint8_t d0b = (uint8_t)r->d[0];

    r->a[7] = save_sp;                              /* 0x0B1DF6 movem.l d0-d1/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);
    wr32(m, save_sp + 24u, r->a[4]);

    d1w = rd16(m, 0x0041F788u);                     /* 0x0B1DFC move.w $41f788.l, d1 */
    d1 = set_word(d1, d1w);

    for (;;) {
        wr32(m, inner_sp, d1);                      /* 0x0B1E02 movem.l d1, -(a7) */
        if ((rd8(m, a1) & 0x80u) != 0u &&           /* 0x0B1E06..0x0B1E0A btst.b #$7, (a1) ; beq.w $b1e22 */
            rd8(m, a1 + 2u) == d0b) {               /* 0x0B1E0E..0x0B1E12 cmp.b $2(a1), d0 ; bne.b $b1e22 */
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x01u)); /* 0x0B1E14 bset.b #$0, $1(a1) */
            wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x10u)); /* 0x0B1E1A bset.b #$4, $41f844.l */
        }
        d1 = rd32(m, inner_sp);                     /* 0x0B1E22 movem.l (a7)+, d1 */
        a1 += 0x10u;                                /* 0x0B1E26 adda.l #$10, a1 */
        d1w = (uint16_t)(d1w - 1u);                 /* 0x0B1E2C dbra d1, $b1e02 */
        d1 = set_word(d1, d1w);
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    wr8(m, a0 + 0u, 0u);                            /* 0x0B1E30 clr.b (a0) */
    wr8(m, a0 + 1u, 0u);                            /* 0x0B1E32 clr.b $1(a0) */
    wr8(m, a0 + 2u, 0u);                            /* 0x0B1E36 clr.b $2(a0) */

    r->a[7] = sp + 4u;                              /* 0x0B1E3A..0x0B1E3E movem.l (a7)+, d0-d1/a0-a4 ; rts */
    return 0;
}
