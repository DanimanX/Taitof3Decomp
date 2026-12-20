/* ROM 0x031B9C: set fighter action 0x0004 via 0x02AA22 (stores D0.w to A2+0x58, seeds D1=7, yields 1 frame at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

int Kk_031B9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc != 0x00031B9Cu) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x031B9C move.w #$4, d0 */
    push_long(m, r, 0x00031BA6u);                                  /* 0x031BA0 jsr $2aa22.l */

    /* Inline ROM 0x02AA22 -> 0x02A8A2 -> 0x000A86 */
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                        /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 0x00000008u;                                         /* 0x02AA26 moveq #$8, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));         /* 0x02AA28 subq.w #$1, d1 (7 -> bpl) */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
