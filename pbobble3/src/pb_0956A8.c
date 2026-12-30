/* ROM 0x0956A8: reset selection bytes A5+0x302E/0x302F, set index A5+0x3038=1, and configure menu bounds A5+0x3030..0x3036 based on A5-0x696. */
#include "pb_auto.h"

int Pb_0956A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x302Eu, 0u);                       /* 0x0956A8 clr.b $302e(a5) */
    wr8(m, a5 + 0x302Fu, 0u);                       /* 0x0956AC clr.b $302f(a5) */
    wr16(m, a5 + 0x3038u, 1u);                      /* 0x0956B0 move.w #$1, $3038(a5) */

    if (rd8(m, a5 - 0x0696u) != 0u) {               /* 0x0956B6..0x0956BA tst.b -$696(a5) ; beq.b $956d6 */
        wr16(m, a5 + 0x3036u, 2u);                  /* 0x0956BC move.w #$2, $3036(a5) */
        wr16(m, a5 + 0x3034u, 0x0060u);             /* 0x0956C2 move.w #$60, $3034(a5) */
        wr16(m, a5 + 0x3030u, 0x0014u);             /* 0x0956C8 move.w #$14, $3030(a5) */
        wr16(m, a5 + 0x3032u, 0x0058u);             /* 0x0956CE move.w #$58, $3032(a5) */
    } else {                                        /* 0x0956D4 bra.b $956ee */
        wr16(m, a5 + 0x3036u, 1u);                  /* 0x0956D6 move.w #$1, $3036(a5) */
        wr16(m, a5 + 0x3034u, 0x0060u);             /* 0x0956DC move.w #$60, $3034(a5) */
        wr16(m, a5 + 0x3030u, 0x0044u);             /* 0x0956E2 move.w #$44, $3030(a5) */
        wr16(m, a5 + 0x3032u, 0x0058u);             /* 0x0956E8 move.w #$58, $3032(a5) */
    }

    r->a[7] += 4u;                                  /* 0x0956EE rts */
    return 0;
}
