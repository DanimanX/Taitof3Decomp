/* ROM 0x02947A: append an entry to the A5-0xA8A render buffer if below 0x407F7C */
#include "gl_auto.h"

int Gl_02947A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x0A8Au);                /* 0x02947A movea.l -$a8a(a5), a1 */

    r->a[1] = a1;
    /* 0x02947E cmpa.l #$407f7c, a1 ; bcc.b $2949e */
    if (a1 < 0x407F7Cu) {
        /* 0x029486 addq.w #$1, -$a86(a5) */
        wr16(m, a5 - 0x0A86u, (uint16_t)(rd16(m, a5 - 0x0A86u) + 1u));
        wr16(m, a1, 0xFFFFu);                           /* 0x02948A move.w #$ffff, (a1) */
        wr32(m, a1 + 0x0Cu, r->a[0]);                   /* 0x02948E move.l a0, $c(a1) */
        wr32(m, a1 + 0x06u, r->a[4]);                   /* 0x029492 move.l a4, $6(a1) */
        a1 += 0x14u;                                    /* 0x029496 lea.l $14(a1), a1 */
        r->a[1] = a1;
        wr32(m, a5 - 0x0A8Au, a1);                      /* 0x02949A move.l a1, -$a8a(a5) */
    }

    r->a[7] += 4u;                                      /* 0x02949E rts */
    return 0;
}
