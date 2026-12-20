/* ROM 0x02DF26: AI attack/wait routine; rolls PRNG via Kk_001FFA, sets A2+0x58 to 4 or 5, enters 0x02AA22 wait loop (yielding 1 frame via 0x02A8A2 -> 0x000A86). */
#include "kk_auto.h"

int Kk_02DF26(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    push_long(m, r, 0x0002DF2Au);                                  /* 0x02DF26 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)(r->d[0] & 0x0001u);                           /* 0x02DF2A andi.w #$1, d0 */
    d0w = (uint16_t)(d0w + 4u);                                    /* 0x02DF2E addq.w #$4, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x0002DF36u);                                  /* 0x02DF30 jsr $2aa22.l */
    wr16(m, r->a[2] + 0x58u, d0w);                                 /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 0x00000008u;                                         /* 0x02AA26 moveq #$8, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));         /* 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
    /* 0x02DF36..0x02DF62 (no capture reaches it yet, not counted) */
}
