/* ROM 0x00813E: clear 28 column entries (stride 0x80) in GFX RAM starting at 0x61C04A - 4*word(A5-0x5CDA). */
#include "gl_auto.h"

int Gl_00813E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w;
    uint32_t a0;

    push_movem(m, r, 0x1FFFu);                          /* 0x00813E movem.l d0-d7/a0-a4, -(a7) */

    d1w = rd16(m, a5 - 0x5CDAu);                        /* 0x008142 move.w -$5cda(a5), d1 */
    d1w = (uint16_t)(d1w << 2);                         /* 0x008146 lsl.w #$2, d1 */
    a0 = 0x0061C04Au;                                   /* 0x008148 lea.l $61c04a.l, a0 */
    a0 -= (uint32_t)(int32_t)(int16_t)d1w;              /* 0x00814E suba.w d1, a0 */

    for (uint16_t i = 0; i < 0x1Cu; ++i) {              /* 0x008150..0x00815A dbra loop (28x) */
        wr16(m, a0, 0u);                                /* 0x008154 move.w d0, (a0) */
        a0 += 0x80u;                                    /* 0x008156 lea.l $80(a0), a0 */
    }

    r->a[7] += 52u;                                     /* 0x00815E movem.l (a7)+, d0-d7/a0-a4 */
    r->a[7] += 4u;                                      /* 0x008162 rts */
    return 0;
}
