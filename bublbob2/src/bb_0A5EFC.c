/* ROM 0x0A5EFC: clear consecutive occupied display records until the first empty record. */
#include "bb_auto.h"

int Bb_0A5EFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t record = r->a[5] - 0x6B78u;           /* 0x0A5EFC */

    while (rd8(m, record) != 0u) {                 /* 0x0A5F00-0x0A5F02 */
        wr8(m, record, 0u);                       /* 0x0A5F04 */
        record += 0x20u;                          /* 0x0A5F06-0x0A5F0A */
    }
    r->a[2] = record;
    r->pc = rd32(m, r->a[7]);                      /* 0x0A5F0C rts */
    r->a[7] += 4u;
    return 0;
}
