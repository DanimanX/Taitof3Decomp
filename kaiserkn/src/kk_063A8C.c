/* ROM 0x063A8C: step sprite animation slot 6 via 0x05FB8A (D0=0x8006003A, D4=0x68680000). */
#include "kk_auto.h"

int Kk_063A8C(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x68680000u;                                         /* 0x063A8C move.l #$68680000,d4 */
    r->d[0] = 0x8006003Au;                                         /* 0x063A92 move.l #$8006003a,d0 */

    push_long(m, r, 0x00063A9Eu);                                  /* 0x063A98 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063A9E rts */
    return 0;
}
