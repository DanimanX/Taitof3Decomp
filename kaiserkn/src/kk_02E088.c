/* ROM 0x02E088: AI wait/hitstun loop; jumps to 0x02D4D8 if D6 >= 0 (signed), else clears A2+0x58, calls Kk_02A770, and yields 1 frame via 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

int Kk_02E088(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int32_t)r->d[6] >= 0) {                                   /* 0x02E088..0x02E08A tst.l d6 ; bpl.w $2d4d8 */
        r->pc = 0x0002D4D8u;
        return 0;
    }

    wr16(m, a2 + 0x58u, 0x0000u);                                  /* 0x02E08E clr.w $58(a2) */

    push_long(m, r, 0x0002E098u);                                  /* 0x02E092 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }

    /* 0x02E098 jsr $2a8a2.l ; 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w */
    push_long(m, r, 0x0002E09Eu);
    push_word(m, r, 0x0001u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x00000A86u;
    return 0;
}
