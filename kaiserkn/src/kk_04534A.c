/* ROM 0x04534A: pack inverted P1/P2 input words into D0 (P1 low, P2 high) with auto-repeat debounce via A5+0x45D2/0x45D4. */
#include "kk_auto.h"

static uint16_t poll_player_input(const f3mem_t *m, uint32_t cur_hi, uint32_t prev_hi,
                                  uint32_t cur_lo, uint32_t prev_lo, uint32_t timer_addr)
{
    uint16_t cur = (uint16_t)(((uint16_t)rd8(m, cur_hi) << 8) | rd8(m, cur_lo));
    uint16_t prev = (uint16_t)(((uint16_t)rd8(m, prev_hi) << 8) | rd8(m, prev_lo));

    if (cur == prev) {
        uint16_t cnt = (uint16_t)(rd16(m, timer_addr) - 1u);
        wr16(m, timer_addr, cnt);
        if ((int16_t)cnt >= 0) {
            cur = 0xFFFFu;
        }
    } else {
        wr16(m, timer_addr, 0x000Cu);
    }
    return (uint16_t)~cur;
}

int Kk_04534A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t p1, p2;

    push_word(m, r, (uint16_t)r->d[1]);                            /* 0x04534C move.w d1,-(a7) */

    /* 0x04534A..0x045378: P1 input word and repeat timer at A5+0x45D2 */
    p1 = poll_player_input(m, a5 + 0x138Fu, a5 + 0x138Eu,
                           a5 + 0x138Bu, a5 + 0x138Au, a5 + 0x45D2u);

    /* 0x04537A..0x0453A8: P2 input word (swapped to high word) and repeat timer at A5+0x45D4 */
    p2 = poll_player_input(m, a5 + 0x1391u, a5 + 0x1390u,
                           a5 + 0x138Du, a5 + 0x138Cu, a5 + 0x45D4u);

    r->d[0] = ((uint32_t)p2 << 16) | (uint32_t)p1;
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7]));                 /* 0x0453AA move.w (a7)+,d1 */
    r->a[7] = sp + 4u;                                             /* 0x0453AC rts */
    return 0;
}
