/* ROM 0x0BC7B2: enter the falling enemy mode and reset its extra state byte. */
#include "bb_auto.h"

int Bb_0BC7B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x000BC7B6u);            /* 0x0BC7B2 */
    if (Bb_0BC1DA(m, r) < 0)
        return -1;
    wr8(m, a6 + 0x0Eu, 0xAAu);               /* 0x0BC7B6 */
    wr8(m, a6 + 0x5Eu, 0xAAu);               /* 0x0BC7BC */
    wr8(m, a6 + 0x6Eu, 0u);                  /* 0x0BC7C2 */
    r->a[7] += 4u;                           /* 0x0BC7C6 */
    return 0;
}
