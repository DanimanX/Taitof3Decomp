/* ROM 0x0014EC: set pause-active flag A5-0x3263 to 0xFF, clear A5-0x3294,
 * and clear player pause/hold words A5+0x184 / A5+0x186 if table 0xD51C[hi_byte] == 0. */
#include "bb_auto.h"

int Bb_0014EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    wr8(m, a5 - 0x3263u, 0xFFu);                /* 0x0014EC st.b -$3263(a5) */
    wr32(m, a5 - 0x3294u, 0u);                  /* 0x0014F0 clr.l -$3294(a5) */

    d0 = (uint32_t)rd8(m, a5 + 0x0184u);        /* 0x0014F4 bfextu $184(a5){0:8}, d0 */
    r->d[0] = d0;
    if (rd8(m, 0x0000D51Cu + d0) == 0u) {       /* 0x0014FA tst.b $d51c(d0.w) ; bne.b */
        wr16(m, a5 + 0x0184u, 0u);              /* 0x001504 clr.w $184(a5) */
    }

    d0 = (uint32_t)rd8(m, a5 + 0x0186u);        /* 0x001508 bfextu $186(a5){0:8}, d0 */
    r->d[0] = d0;
    if (rd8(m, 0x0000D51Cu + d0) == 0u) {       /* 0x00150E tst.b $d51c(d0.w) ; bne.b */
        wr16(m, a5 + 0x0186u, 0u);              /* 0x001518 clr.w $186(a5) */
    }

    r->a[7] += 4u;                              /* 0x00151C rts */
    return 0;
}
