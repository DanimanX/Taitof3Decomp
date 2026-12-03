/* ROM 0x0ADE10: count down word timer A4+0x26; on underflow clear A5+0x1FB,
 * A5+0x6CE6, set A5+0x6CED = 0xFF, and clear the slot header (A4). */
#include "bb_auto.h"

int Bb_0ADE10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t t = rd16(m, a4 + 0x26u);

    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));    /* 0x0ADE10 subq.w #1,$26(a4) */
    if (t == 0u) {                              /* 0x0ADE14 bcs.b $ade18 */
        wr8(m, a5 + 0x1FBu, 0u);                /* 0x0ADE18 clr.b $1fb(a5) */
        wr8(m, a5 + 0x6CE6u, 0u);               /* 0x0ADE1C clr.b $6ce6(a5) */
        wr8(m, a5 + 0x6CEDu, 0xFFu);            /* 0x0ADE20 st.b $6ced(a5) */
        wr32(m, a4, 0u);                        /* 0x0ADE24 clr.l (a4) */
    }
    r->a[7] += 4u;                              /* 0x0ADE16 / 0x0ADE26 rts */
    return 0;
}
