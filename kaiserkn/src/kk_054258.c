/* ROM 0x054258: check for new button presses on A0/A1, called directly at 0x053704. */
#include "kk_auto.h"

int Kk_054258(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x05425Cu);                    /* 0x054258 jsr $5425e(pc) */
    if (Kk_05425E(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x05425C rts */
    return 0;
}
