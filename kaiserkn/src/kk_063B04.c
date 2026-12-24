/* ROM 0x063B04: step sprite animation slot 0x0C via 0x05FB8A (D0=0x800C0047). */
#include "kk_auto.h"

int Kk_063B04(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800C0047u;                                         /* 0x063B04 move.l #$800c0047,d0 */

    push_long(m, r, 0x00063B10u);                                  /* 0x063B0A jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063B10 rts */
    return 0;
}
