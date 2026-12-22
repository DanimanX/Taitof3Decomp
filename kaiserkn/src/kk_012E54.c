/* ROM 0x012E54: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x012E54,
 * 0x012E58. */
#include "kk_auto.h"

int Kk_012E54(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    switch (r->pc) {
    case 0x012E58u: goto L_012E58;
    default: goto L_012E54;
    }
L_012E54:
    r->pc = 0x005FA4u; return 0;                                       /* 0x012E54 jmp $5fa4.w */
L_012E58:
    r->pc = 0x005FA4u; return 0;                                       /* 0x012E58 jmp $5fa4.w */
}
