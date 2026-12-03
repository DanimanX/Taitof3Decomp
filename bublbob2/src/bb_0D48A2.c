/* ROM 0x0D48A2: switch movement state at the target angle, or apply velocity. */
#include "bb_auto.h"

int Bb_0D48A2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    r->d[0] = rd8(m, object + 0x60u);                   /* 0x0D48A2-0x0D48A4 */
    if (r->d[0] == rd8(m, object + 0x65u)) {             /* 0x0D48A8-0x0D48AC */
        wr8(m, object + 0x64u, rd8(m, object + 0x66u));  /* 0x0D48AE-0x0D48B4 */
    } else {
        wr32(m, object + 6u, rd32(m, object + 6u) + r->d[6]); /* 0x0D48B6 */
        wr32(m, object + 0x0Au, rd32(m, object + 0x0Au) + r->d[7]); /* 0x0D48BA */
    }
    r->a[7] += 4u;                                      /* 0x0D48BE */
    return 0;
}
