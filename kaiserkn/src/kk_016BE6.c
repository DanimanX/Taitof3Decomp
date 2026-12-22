/* ROM 0x016BE6: fighter move code reached through the jump table at 0x016B4C: 0x016BE6. */
#include "kk_auto.h"

int Kk_016BE6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x005768u; return 0;                                       /* 0x016BE6 jmp $5768.w */
}
