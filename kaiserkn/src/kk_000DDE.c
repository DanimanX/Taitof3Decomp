/* ROM 0x000DDE: D1 = table[angle - 0x40], D0 = table[angle] from the 256-word sine table 0x000DF6 (angle in D0.b). Nothing known calls it.
 * Entries: 0x000DDE, and 0x000DE2 (angle already masked) */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

static inline uint32_t set_byte(uint32_t reg, uint32_t b) { return (reg & 0xFFFFFF00u) | (b & 0xFFu); }

int Kk_000DDE(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x000DE2u)
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));    /* 0x000DDE andi.w #$ff, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x000DE2 move.w d0, d1 */
    r->d[1] = set_byte(r->d[1], r->d[1] + 0xC0u);                    /* 0x000DE4 addi.b #$c0, d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x000DF6u + (uint32_t)(int16_t)r->d[1] * 2u)); /* 0x000DE8 move.w $df6(pc, d1.w*2), d1 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x000DF6u + (uint32_t)(int16_t)r->d[0] * 2u)); /* 0x000DEE move.w $df6(pc, d0.w*2), d0 */
    return rts(m, r);                                                /* 0x000DF4 rts */
}
