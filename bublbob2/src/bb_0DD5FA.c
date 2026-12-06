/* ROM 0x0DD5FA: start the attack animation, save the position, advance the
 * substate. Jump-table target of the attack phase (0x0DD3AC, phase 4) picked
 * with jmp ([$dd5ea,pc,d0.w*4]) on the substate byte A6+0x74. A5 = 0x408000
 * (work RAM), A6 = object. Ends with its own rts. */
#include "bb_auto.h"

int Bb_0DD5FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr32(m, a6 + 0x26u, 0x000DC674u);              /* 0x0DD5FA move.l #$dc674,$26(a6) */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));      /* 0x0DD602 move.l $26(a6),$2a(a6) */
    wr16(m, a6 + 0x2Eu, 0u);                       /* 0x0DD608 clr.w $2e(a6) */
    wr32(m, a5 + 0x6E98u, rd32(m, a6 + 6u));       /* 0x0DD60C move.l $6(a6),$6e98(a5) */
    wr32(m, a5 + 0x6E9Cu, rd32(m, a6 + 0xAu));     /* 0x0DD612 move.l $a(a6),$6e9c(a5) */
    wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0DD618 addq.b #1,$74(a6) */
    r->a[7] += 4u;                                 /* 0x0DD61C rts */
    return 0;
}
