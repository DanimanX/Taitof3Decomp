/* ROM 0x00531C: task-body loop; clear A5-0x7EEC (0x408114) and yield 1 frame to 0x000A86. */
#include "kk_auto.h"

int Kk_00531C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0000531Cu:
        goto L_00531C;
    case 0x00005328u:
        goto L_005328;
    default:
        return -1;
    }

L_005328:
    r->a[7] += 2u;                                                 /* 0x005328 addq.l #$2,a7 ; 0x00532A bra.b $531c */

L_00531C:
    wr16(m, r->a[5] - 0x7EECu, 0u);                                /* 0x00531C clr.w -$7eec(a5) */
    push_word(m, r, 0x0001u);                                      /* 0x005320 move.w #$1,-(a7) */
    push_long(m, r, 0x00005328u);                                  /* 0x005324 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
