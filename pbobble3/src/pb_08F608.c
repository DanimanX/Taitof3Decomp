/* ROM 0x08F608: select mode 1 (A5+0x2FE5=1, 0x41F76C=1, 0x41F772=0) and branch to yield at 0x08F632 (segment-verified). */
#include "pb_auto.h"

int Pb_08F608(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0008F608u: goto L_08F608;
    default: return -1;
    }

L_08F608:
    wr8(m, a5 + 0x2FE5u, 0x01u);                    /* 0x08F608 move.b #$1, $2fe5(a5) */
    wr16(m, 0x0041F76Cu, 0x0001u);                  /* 0x08F60E move.w #$1, $41f76c.l */
    wr16(m, 0x0041F772u, 0x0000u);                  /* 0x08F616 clr.w $41f772.l */
    r->pc = 0x0008F632u;                            /* 0x08F61C bra.b $8f632 -> 0x08F632 trap #$5 */
    return 0;
}
