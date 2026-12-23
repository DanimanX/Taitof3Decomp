/* ROM 0x001A3C: coin 1 stuck-switch timer at A5-0x1E60; increments while
 * A5-0x1E76 == 2 (and would halt at 0x001ABC on 30), else resets to 0. */
#include "kk_auto.h"

int Kk_001A3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x1E76u) == 2u) {                /* 0x001A3C cmpi.w #2, -$1e76(a5) */
        uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x1E60u) + 1u); /* 0x001A44 addq.b #1, -$1e60(a5) */
        wr8(m, a5 - 0x1E60u, cnt);
        if (cnt == 0x1Eu) {                           /* 0x001A48 cmpi.b #$1e, -$1e60(a5) */
            r->pc = 0x001ABCu;                        /* 0x001A4E beq.w $1abc */
            return Kk_001ABC(m, r);
        }
    } else {
        wr8(m, a5 - 0x1E60u, 0u);                     /* 0x001A54 (not run in this copy, not counted here: validated in another file) */
    }
    r->a[7] += 4u;                                    /* 0x001A52 / 0x001A58 rts */
    return 0;
}
