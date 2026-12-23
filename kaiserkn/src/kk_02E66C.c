/* ROM 0x02E66C: AI fallback step: release the held action (A2+0x58 = 0), set the stick byte via Kk_02A770 and yield one frame inside 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

int Kk_02E66C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x02E67Cu) {                                      /* back from 0x02A8A2, a frame later */
        r->pc = 0x02D4D8u;                                         /* 0x02E67C bra.w $2d4d8 */
        return 0;
    }
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x02E66C clr.w $58(a2) */

    push_long(m, r, 0x0002E676u);                                  /* 0x02E670 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0002E67Cu);                                  /* 0x02E676 jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;                                                      /* goes on behind the jsr */
}
