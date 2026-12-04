/* ROM 0x0F4624: copy the low bytes of four word arguments to sound DPRAM. */
#include "bb_auto.h"

int Bb_0F4624(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t ports = 0x00C007F8u;              /* 0x0F4628 lea */

    wr32(m, sp - 4u, r->a[0]);                 /* 0x0F4624 movem.l */
    wr8(m, ports, rd8(m, sp + 5u));            /* 0x0F462E */
    wr8(m, ports + 1u, rd8(m, sp + 7u));       /* 0x0F4632 */
    wr8(m, ports + 2u, rd8(m, sp + 9u));       /* 0x0F4638 */
    wr8(m, ports + 3u, rd8(m, sp + 11u));      /* 0x0F463E */
    r->a[0] = rd32(m, sp - 4u);               /* 0x0F4644 movem.l */
    r->a[7] = sp + 4u;                        /* 0x0F4648 rts */
    return 0;
}
