/* ROM 0x02F844: fighter AI task, first step: random pick between two approach loops, up to its first frame wait. */
#include "kk_auto.h"

int Kk_02F844(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret;

    if (r->pc != 0x02F844u)
        return -1;

    push_long(m, r, 0x0002F848u);                                  /* 0x02F844 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    /* 0x02F848 bmi.w $2f8da: two identical openings, different return address */
    ret = (r->d[0] & 0x8000u) ? 0x0002F8E0u : 0x0002F852u;
    push_long(m, r, ret);                                          /* 0x02F84C / 0x02F8DA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0)
        return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x02F852 / 0x02F8E0 clr.w $58(a2) */
    push_long(m, r, ret + 0x0Au);                                  /* 0x02F856 / 0x02F8E4 jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    /* 0x02F85C..0x02F950 run only after resuming inside 0x02A8A2: not translated */
    return 0;
}
