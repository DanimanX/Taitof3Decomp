/* ROM 0x0022D4: print D0.w + 1 characters of the string A1 as words, backwards from A0. Nothing known calls it. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

static inline uint32_t set_byte(uint32_t reg, uint32_t b) { return (reg & 0xFFFFFF00u) | (b & 0xFFu); }

int Kk_0022D4(const f3mem_t *m, f3regs_t *r)
{
    do {
        r->d[6] = set_byte(r->d[6], rd8(m, r->a[1]));                /* 0x0022D4 move.b (a1)+, d6 */
        r->a[1] += 1u;
        r->a[0] -= 2u;                                               /* 0x0022D6 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));       /* 0x0022D8 dbra d0, $22d4 */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    return rts(m, r);                                                /* 0x0022DC rts */
}
