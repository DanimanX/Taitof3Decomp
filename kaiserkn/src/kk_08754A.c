/* ROM 0x08754A: read a sprite record at A0: tile (added to D0), D5, position D2/D3, D4; goes on in the scroll code 0x087558. */
#include "kk_auto.h"

int Kk_08754A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[0]))); r->a[0] += 2u; /* 0x08754A add.w (a0)+, d0 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[0])); r->a[0] += 2u;      /* 0x08754C move.w (a0)+, d5 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]);            /* 0x08754E movem.w (a0)+, d2-d3 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + 2u);
    r->a[0] += 4u;
    r->d[4] = 0x0u;                                                    /* 0x087552 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[0]));                     /* 0x087554 move.w (a0), d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                    /* 0x087556 move.w d3, d1 */
    r->pc = 0x087558u;
    return 0;
}
