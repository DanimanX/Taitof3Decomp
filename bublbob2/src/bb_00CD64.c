/* ROM 0x00CD64: mark player 1 active (state 2 at A5-0x3280, flag A5-0x364A = 0),
 * and if player 2 is enabled (bits 4-2 of A5-0x7E55 clear), mark player 2 active
 * (state 2 at A5-0x327F, flag A5-0x35CA = 1). */
#include "bb_auto.h"

int Bb_00CD64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x3280u, 2u);                  /* 0x00CD64 move.b #$2,-$3280(a5) */
    wr16(m, a5 - 0x364Au, 0u);                 /* 0x00CD6A move.w #$0,-$364a(a5) */
    if ((rd8(m, a5 - 0x7E55u) & 0x1Cu) == 0u) { /* 0x00CD70 bftst -$7e56(a5){11:3} ; bne */
        wr8(m, a5 - 0x327Fu, 2u);              /* 0x00CD78 move.b #$2,-$327f(a5) */
        wr16(m, a5 - 0x35CAu, 1u);             /* 0x00CD7E move.w #$1,-$35ca(a5) */
    }
    r->a[7] += 4u;                             /* 0x00CD84 rts */
    return 0;
}
