/* ROM 0x0D1D58: initialize player 1 active state and related flags. */
#include "bb_auto.h"

int Bb_0D1D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x3280u, 2u);                  /* 0x0D1D58 move.b #$2,-$3280(a5) */
    wr16(m, a5 - 0x364Au, 0u);                 /* 0x0D1D5E move.w #$0,-$364a(a5) */
    wr8(m, a5 - 0x327Fu, 0u);                  /* 0x0D1D64 move.b #$0,-$327f(a5) */
    wr16(m, a5 - 0x35CAu, 1u);                 /* 0x0D1D6A move.w #$1,-$35ca(a5) */
    wr32(m, a5 + 0x024Au, 0u);                 /* 0x0D1D70 move.l #$0,$24a(a5) */
    r->a[7] += 4u;                             /* 0x0D1D78 rts */
    return 0;
}
