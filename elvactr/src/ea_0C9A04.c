/* ROM 0x0C9A04: one-shot stage latch: on the first call with the stage state
 * A5+0x1C02 == 5 and the latch byte A5+0x1C62 still clear, it sets the byte
 * flag A5+0x1C62 = 0xFF, arms the script PC A5+0x1C42 = 0x000CA1A0 and the
 * redraw byte A5+0x1C36 = 0xFF. Both guards otherwise fall straight to the rts.
 * No register changes, no callee.
 *
 *   0C9A04  tst.b A5+0x1C62 ; 0C9A08 bne.b $c9a22    ; already latched
 *   0C9A0A  cmpi.w #$5,A5+0x1C02 ; 0C9A10 bne.b $c9a22 ; not state 5
 *   0C9A12  st.b A5+0x1C62
 *   0C9A16  move.l #$CA1A0,A5+0x1C42
 *   0C9A1E  st.b A5+0x1C36
 *   0C9A22  rts */
#include "ea_auto.h"

int Ea_0C9A04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0C9A04 tst.b $1c62(a5) ; 0x0C9A08 bne.b $c9a22 */
    if (rd8(m, a5 + 0x1C62u) == 0u) {
        /* 0x0C9A0A cmpi.w #$5,$1c02(a5) ; 0x0C9A10 bne.b $c9a22 */
        if (rd16(m, a5 + 0x1C02u) == 5u) {
            wr8(m, a5 + 0x1C62u, 0xFFu);              /* 0x0C9A12 st.b */
            wr32(m, a5 + 0x1C42u, 0x000CA1A0u);       /* 0x0C9A16 move.l #$ca1a0 */
            wr8(m, a5 + 0x1C36u, 0xFFu);              /* 0x0C9A1E st.b */
        }
    }
    r->a[7] += 4u;                                    /* 0x0C9A22 rts pops the return PC */
    return 0;
}
