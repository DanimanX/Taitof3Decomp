/* ROM 0x0C1944: restart the current animation at script 0x0C14A4. */
#include "bb_auto.h"

int Bb_0C1944(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr32(m, a6 + 0x2Au, 0x000C14A4u);        /* 0x0C1944 */
    wr16(m, a6 + 0x2Eu, 0u);                 /* 0x0C194C */
    r->a[7] += 4u;                           /* 0x0C1950 */
    return 0;
}
