/* ROM 0x0B55C2: clear sound DPRAM 0xC00000..0xC007FF and initialize sound command table pointer A5+0x709C = 0xB5CFC and flag A5+0x70A0 = 0. */
#include "gl_auto.h"

int Gl_0B55C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00C00000u;
    uint16_t i;

    for (i = 0u; i < 8u; i++) {                 /* 0x0B55C2 movem.l d0-d7/a0-a6, -(a7) */
        wr32(m, sp - 60u + i * 4u, r->d[i]);
    }
    for (i = 0u; i < 7u; i++) {
        wr32(m, sp - 28u + i * 4u, r->a[i]);
    }

    for (i = 0u; i < 0x200u; i++) {             /* 0x0B55C6..0x0B55D4 clear 0x200 longs at 0xC00000 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }

    wr32(m, r->a[5] + 0x709Cu, 0x000B5CFCu);    /* 0x0B55D8 move.l #$b5cfc, $709c(a5) */
    wr8(m, r->a[5] + 0x70A0u, 0u);              /* 0x0B55E0 clr.b $70a0(a5) */

    r->a[7] = sp + 4u;                          /* 0x0B55E4..0x0B55E8 movem.l (a7)+; rts */
    return 0;
}
