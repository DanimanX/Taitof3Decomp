/* ROM 0x038766: if D6 >= 0 exit to 0x037B98; else clear A2+0x58, call Kk_02A770, and yield via 0x02A8A2 (0x000A86). */
#include "kk_auto.h"

int Kk_038766(const f3mem_t *m, f3regs_t *r)
{
    if ((int32_t)r->d[6] >= 0) {                                   /* 0x038766..0x038768 tst.l d6 ; bpl.w $37b98 */
        r->pc = 0x00037B98u;
        return 0;                                                  /* exits to 0x037B98 (stack untouched) */
    }
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x03876C clr.w $58(a2) */
    push_long(m, r, 0x00038776u);                                  /* 0x038770 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003877Cu);                                  /* 0x038776 jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;                                           /* exits at 0x000A86 (task yield) */
    return 0;
}
