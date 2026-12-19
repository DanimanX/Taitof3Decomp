/* ROM 0x06EE20: write three 0x41 bytes at (A0) and return */
#include "kk_auto.h"

int Kk_06EE20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr8(m, a0 + 0, 0x41);       /* 0x06EE20 move.b #$41, (a0) */
    wr8(m, a0 + 1, 0x41);       /* 0x06EE24 move.b #$41, $1(a0) */
    wr8(m, a0 + 2, 0x41);       /* 0x06EE2A move.b #$41, $2(a0) */

    /* 0x06EE30 bra.b $6ee18 -> eventually rts */
    r->a[7] = r->a[7] + 4;      /* rts pops return address */
    return 0;
}
