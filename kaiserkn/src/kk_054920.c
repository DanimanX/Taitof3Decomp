/* ROM 0x054920: post-match presentation when player 1 won: 0x055870 (yields), then the common end 0x05492C (0x054928) */
#include "kk_auto.h"

int Kk_054920(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00054924u) goto L_054924;
    push_long(m, r, 0x00054924u);                                      /* 0x054920 jsr $55870(pc) */
    r->pc = 0x00055870u;
    if (Kk_055870(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_054924:
    r->pc = 0x0005492Cu;                                               /* 0x054924 bra.w $5492c */
    return Kk_054928(m, r);
}
