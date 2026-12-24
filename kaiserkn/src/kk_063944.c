/* ROM 0x063944: advance and draw UI sprite animation slot 10 (D0=0x800A0027) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_063944(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800A0027u;                                         /* 0x063944 move.l #$800a0027,d0 */
    push_long(m, r, 0x00063950u);                                  /* 0x06394A jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063950 rts */
    return 0;
}
