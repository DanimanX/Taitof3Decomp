/* ROM 0x0CD698: initialise the object at A1 from the block at A0: the words
 * A0+0x0A and A0+0x0E go to A1+0x48 and A1+0x7E, then the step pointer long
 * at (A1) is replaced by the word/entry selected through the descriptor at
 * A1+0x44 (long pointer, dereferenced), the step words A1+0x18..0x22 are
 * cleared, the corner longs A1+0x28/0x30/0x38/0x40 zeroed, and the state is
 * seeded with A1+0x4A = 0xFFFE, A1+0x0A = 0xFFFF, A1+0x06 = 0x80. */
#include "ea_auto.h"

int Ea_0CD698(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];
    const uint32_t a1 = r->a[1];

    wr16(m, a1 + 0x48u, rd16(m, a0 + 0x0Au));       /* 0x0CD698 move.w $a(a0),$48(a1) */
    wr16(m, a1 + 0x7Eu, rd16(m, a0 + 0x0Eu));       /* 0x0CD69E move.w $e(a0),$7e(a1) */

    /* 0x0CD6A4 move.l ([$44,a1]),(a1): source = mem32[mem32[a1+0x44]] */
    wr32(m, a1, rd32(m, rd32(m, a1 + 0x0044u)));

    wr16(m, a1 + 0x18u, 0u);                        /* 0x0CD6AA clr.w $18(a1) */
    wr16(m, a1 + 0x1Au, 0u);                        /* 0x0CD6AE clr.w $1a(a1) */
    wr16(m, a1 + 0x1Cu, 0u);                        /* 0x0CD6B2 clr.w $1c(a1) */
    wr16(m, a1 + 0x1Eu, 0u);                        /* 0x0CD6B6 clr.w $1e(a1) */
    wr16(m, a1 + 0x20u, 0u);                        /* 0x0CD6BA clr.w $20(a1) */
    wr16(m, a1 + 0x22u, 0u);                        /* 0x0CD6BE clr.w $22(a1) */
    wr32(m, a1 + 0x28u, 0u);                        /* 0x0CD6C2 clr.l $28(a1) */
    wr32(m, a1 + 0x38u, 0u);                        /* 0x0CD6C6 clr.l $38(a1) */
    wr32(m, a1 + 0x30u, 0u);                        /* 0x0CD6CA clr.l $30(a1) */
    wr32(m, a1 + 0x40u, 0u);                        /* 0x0CD6CE clr.l $40(a1) */
    wr16(m, a1 + 0x7Cu, 0u);                        /* 0x0CD6D2 clr.w $7c(a1) */
    wr16(m, a1 + 0x4Au, 0xFFFEu);                   /* 0x0CD6D6 move.w #$fffe,$4a(a1) */
    wr16(m, a1 + 0x0Au, 0xFFFFu);                   /* 0x0CD6DC move.w #$ffff,$a(a1) */
    wr16(m, a1 + 0x06u, 0x0080u);                   /* 0x0CD6E2 move.w #$80,$6(a1) */

    r->a[7] += 4u;                                  /* 0x0CD6E8 rts */
    return 0;
}
