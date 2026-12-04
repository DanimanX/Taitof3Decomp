/* ROM 0x0D8EBA: start the jump sequence after 40 walking steps. */

#include "bb_auto.h"

int Bb_0D8EBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if ((int8_t)rd8(m, enemy + 0x68u) >= 0x28) {    /* 0x0D8EBA-0x0D8EC0 */
        wr8(m, enemy + 0x68u, 0u);                  /* 0x0D8EC2 */
        wr8(m, enemy + 0x63u, 0u);                  /* 0x0D8EC6 */
        wr8(m, enemy + 0x69u, rd8(m, enemy + 0x69u) | 1u); /* 0x0D8ECA */
    }
    r->a[7] += 4u;                                  /* 0x0D8ED0 */
    return 0;
}
