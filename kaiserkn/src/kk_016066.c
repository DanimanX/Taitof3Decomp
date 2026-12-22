/* ROM 0x016066: fighter move code reached through the jump table at 0x0153B2: one entry per handler: 0x016066,
 * 0x01606A. */
#include "kk_auto.h"

int Kk_016066(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    switch (r->pc) {
    case 0x01606Au: goto L_01606A;
    default: goto L_016066;
    }
L_016066:
    r->pc = 0x005FA4u; return 0;                                       /* 0x016066 jmp $5fa4.w */
L_01606A:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01606A jmp $5fa4.w */
}
