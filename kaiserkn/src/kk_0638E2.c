/* ROM 0x0638E2: advance and draw UI sprite animation slot 3 (D0=0x8003001E) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_0638E2(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8003001Eu;                                         /* 0x0638E2 move.l #$8003001e,d0 */
    push_long(m, r, 0x000638EEu);                                  /* 0x0638E8 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x0638EE rts */
    return 0;
}
