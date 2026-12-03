/* ROM 0x0CC7DE: load the boss movement speed for the current speed index. */
#include "bb_auto.h"

int Bb_0CC7DE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[5] + 0x1C8u);        /* 0x0CC7DE */
    uint32_t entry = 0x0001BCE0u + (uint32_t)((int32_t)(int16_t)index * 4);

    r->d[0] = set_word(r->d[0], index);
    r->d[5] = rd32(m, entry);                          /* 0x0CC7E2 */
    r->a[7] += 4u;                                     /* 0x0CC7EA rts */
    return 0;
}
