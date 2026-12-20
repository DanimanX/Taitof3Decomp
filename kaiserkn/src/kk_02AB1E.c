/* ROM 0x02AB1E: task segment; clear word A2+0x58, copy D0.w to D1.w, and enter 0x02A8A2 which yields 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_02AB1E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02AB1Eu:
        goto L_02AB1E;
    default:
        return -1;
    }

L_02AB1E:
    /* 0x02AB1E  move.w #$0, $58(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);
    /* 0x02AB24  bra.b $2ab48 */
    /* 0x02AB48  move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    /* 0x02AB4A  jsr $2a8a2(pc) */
    push_long(m, r, 0x0002AB4Eu);
    /* 0x02A8A2  move.w #$1, -(a7) ; 0x02A8A6  jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}
