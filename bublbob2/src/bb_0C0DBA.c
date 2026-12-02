/* ROM 0x0C0DBA: update a chase timer and alternate the warning sprite */
#include "bb_auto.h"

static uint32_t low_word(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Bb_0C0DBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t dy = rd16(m, enemy + 0xAu) - rd16(m, r->a[0] + 0xAu); /* 0x0C0DBA-0x0C0DBE */
    if (dy & 0x8000u)
        dy = (uint16_t)-dy;                           /* 0x0C0DC2-0x0C0DC4 */
    r->d[1] = low_word(r->d[1], dy);
    uint16_t timer = rd16(m, enemy + 0x6Eu) - 1u;      /* 0x0C0DC6 */
    wr16(m, enemy + 0x6Eu, timer);
    if (timer & 0x8000u) {                            /* 0x0C0DCA */
        timer = rd16(m, enemy + 0x78u);
        wr16(m, enemy + 0x6Eu, timer);                /* 0x0C0DCC */
        wr8(m, enemy + 0x61u, 1);                     /* 0x0C0DD2 */
        wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) | 4u); /* 0x0C0DD8 */
    }
    if ((int16_t)timer <= 0x20) {                     /* 0x0C0DDE-0x0C0DE4 */
        wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 0x10u); /* 0x0C0DE6 */
        uint8_t blink = rd8(m, enemy + 0x69u) - 1u;    /* 0x0C0DEC */
        wr8(m, enemy + 0x69u, blink);
        if (blink & 0x80u) {                          /* 0x0C0DF0 */
            wr8(m, enemy + 0x69u, 3);                 /* 0x0C0DF2 */
            uint8_t state = rd8(m, enemy + 0x68u) ^ 8u;
            wr8(m, enemy + 0x68u, state);             /* 0x0C0DF8 */
            wr16(m, enemy + 4u, state & 8u ? 0x264u : 0x263u); /* 0x0C0DFE-0x0C0E0C */
        }
    }
    r->a[7] += 4u;                                   /* 0x0C0E12 */
    return 0;
}
