/* ROM 0x02F512: AI task segment: draw PRNG word via Kk_001FFA, pick action 4 or 5,
 * and call 0x02AA22 (stores A2+0x58=D0.w, D1=7) which yields 1 frame at 0x000A86 via 0x02A8A2. */
#include "kk_auto.h"

int Kk_02F512(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    /* Entry (0x02F512); resume inside 02A8A2 is not reached by captures. */

    push_long(m, r, 0x0002F516u);                                   /* 0x02F512 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)((r->d[0] & 0x0001u) + 4u);                     /* 0x02F516..0x02F51A andi.w #$1,d0 ; addq.w #$4,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0002F522u);                                   /* 0x02F51C jsr $2aa22.l */

    /* 0x02AA22: store D0.w to A2+0x58, set D1=7, and yield 1 frame at 0x000A86 via 0x02A8A2 */
    wr16(m, r->a[2] + 0x58u, d0w);                                  /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                   /* 0x02AA26..0x02AA28 moveq #$8,d1 ; subq.w #$1,d1 */
    push_long(m, r, 0x0002AA32u);                                   /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                            /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                   /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
