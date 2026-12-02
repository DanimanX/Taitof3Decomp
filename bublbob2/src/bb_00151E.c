/* ROM 0x00151E: clear pause-active flag A5-0x3263, and if A5-0x3294 / A5-0x3293
 * are non-zero, clear them and restore A5+0x184 / A5+0x186 to 0x0100. */
#include "bb_auto.h"

int Bb_00151E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x3263u, 0u);                   /* 0x00151E clr.b -$3263(a5) */

    if (rd8(m, a5 - 0x3294u) != 0u) {           /* 0x001522 tst.b -$3294(a5) ; beq.b */
        wr8(m, a5 - 0x3294u, 0u);               /* 0x001528 (no capture reaches it yet, not counted) */
        wr16(m, a5 + 0x0184u, 0x0100u);         /* 0x00152C (no capture reaches it yet, not counted) */
    }

    if (rd8(m, a5 - 0x3293u) != 0u) {           /* 0x001532 tst.b -$3293(a5) ; beq.b */
        wr8(m, a5 - 0x3293u, 0u);               /* 0x001538 (no capture reaches it yet, not counted) */
        wr16(m, a5 + 0x0186u, 0x0100u);         /* 0x00153C (no capture reaches it yet, not counted) */
    }

    r->a[7] += 4u;                              /* 0x001542 rts */
    return 0;
}
