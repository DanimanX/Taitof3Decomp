/* ROM 0x0E96F2: clear the suspend flag of the specified task. */
#include "bb_auto.h"

int Bb_0E96F2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t task = rd16(m, r->a[6] + 0x0Cu);                 /* 0x0E96F2 */
    uint16_t offset = (uint16_t)(task << 4);                  /* 0x0E96F6 */
    r->d[0] = set_word(r->d[0], offset);
    r->a[0] = r->a[5] - 0x7FE4u;                             /* 0x0E96F8 */
    uint32_t slot = r->a[0] + (int16_t)offset;
    uint8_t flags = rd8(m, slot);
    r->sr &= 0xFFE0u;
    if (task & 0x1000u)
        r->sr |= 0x11u;
    if (offset & 0x8000u)
        r->sr |= 8u;
    if (!(flags & 4u))
        r->sr |= 4u;                                         /* 0x0E96FC */
    wr8(m, slot, flags & (uint8_t)~4u);

    r->pc = rd32(m, r->a[7]);                                 /* 0x0E9702 */
    r->a[7] += 4u;
    return 0;
}
