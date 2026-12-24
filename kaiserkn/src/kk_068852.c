/* ROM 0x068852: advance and render sprite animation slot 6 (id 0x0073) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_068852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x068852 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[0] = 0x00060073u;                                         /* 0x068856 move.l #$60073,d0 */
    push_long(m, r, 0x00068862u);                                  /* 0x06885C jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x068862 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                             /* 0x068866 rts */
    return 0;
}
