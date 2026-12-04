/* ROM 0x0E96CE: set the suspend flag for a task other than the current one. */
#include "bb_auto.h"

int Bb_0E96CE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t task = rd16(m, r->a[6] + 0x0Cu);                 /* 0x0E96CE */
    r->d[0] = set_word(r->d[0], task);

    if (task == rd16(m, r->a[5] - 0x7EDEu)) {               /* 0x0E96D2-0x0E96D6 */
        r->sr = (r->sr & 0xFFF0u) | 4u;
    } else {
        uint16_t offset = (uint16_t)(task << 4);              /* 0x0E96D8 */
        r->d[0] = set_word(r->d[0], offset);
        r->a[0] = r->a[5] - 0x7FE4u;                         /* 0x0E96DA */
        uint32_t slot = r->a[0] + (int16_t)offset;
        uint8_t flags = rd8(m, slot);
        r->sr &= 0xFFE0u;
        if (task & 0x1000u)
            r->sr |= 0x11u;
        if (offset & 0x8000u)
            r->sr |= 8u;
        if (!(flags & 4u))
            r->sr |= 4u;                                     /* 0x0E96DE */
        wr8(m, slot, flags | 4u);
    }

    r->pc = rd32(m, r->a[7]);                                 /* 0x0E96E4 */
    r->a[7] += 4u;
    return 0;
}
