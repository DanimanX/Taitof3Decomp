/* ROM 0x02ABA2: pop saved D1.l from stack, clear word A2+0x58, and enter 0x02A8A2 which yields 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_02ABA2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x02ABA2  move.l (a7)+, d1 */
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x02ABA4  clr.w $58(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);
    /* 0x02ABA8  bra.b $2ab4a */
    /* 0x02AB4A  jsr $2a8a2(pc) */
    push_long(m, r, 0x0002AB4Eu);
    /* 0x02A8A2  move.w #$1, -(a7) ; 0x02A8A6  jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}
