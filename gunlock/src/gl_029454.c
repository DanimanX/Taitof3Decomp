/* ROM 0x029454: append an entry to the A5+0xE88 render buffer if below 0x40938E */
#include "gl_auto.h"

int Gl_029454(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x0E88u);                /* 0x029454 movea.l $e88(a5), a1 */

    r->a[1] = a1;
    /* 0x029458 cmpa.l #$40938e, a1 ; bcc.b $29478 */
    if (a1 < 0x40938Eu) {
        /* 0x029460 addq.w #$1, $e8c(a5) */
        wr16(m, a5 + 0x0E8Cu, (uint16_t)(rd16(m, a5 + 0x0E8Cu) + 1u));
        wr16(m, a1, 0xFFFFu);                           /* 0x029464 move.w #$ffff, (a1) */
        wr32(m, a1 + 0x0Cu, r->a[0]);                   /* 0x029468 move.l a0, $c(a1) */
        wr32(m, a1 + 0x06u, r->a[4]);                   /* 0x02946C move.l a4, $6(a1) */
        a1 += 0x14u;                                    /* 0x029470 lea.l $14(a1), a1 */
        r->a[1] = a1;
        wr32(m, a5 + 0x0E88u, a1);                      /* 0x029474 move.l a1, $e88(a5) */
    }

    r->a[7] += 4u;                                      /* 0x029478 rts */
    return 0;
}
