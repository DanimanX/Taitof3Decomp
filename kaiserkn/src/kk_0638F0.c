/* ROM 0x0638F0: advance and draw UI sprite animation slot 4 (D0=0x8004001F) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_0638F0(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8004001Fu;                                         /* 0x0638F0 move.l #$8004001f,d0 */
    push_long(m, r, 0x000638FCu);                                  /* 0x0638F6 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x0638FC rts */
    return 0;
}
