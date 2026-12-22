/* ROM 0x010F98: two handler slots that both go to 0x005FA4 */
#include "kk_auto.h"

int Kk_010F98(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    switch (r->pc) {
    case 0x010F9Cu: goto L_010F9C;
    default: goto L_010F98;
    }
L_010F98:
    r->pc = 0x005FA4u; return 0;                                       /* 0x010F98 jmp $5fa4.w */
L_010F9C:
    r->pc = 0x005FA4u; return 0;                                       /* 0x010F9C jmp $5fa4.w */
}
