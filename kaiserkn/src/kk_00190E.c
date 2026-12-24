/* ROM 0x00190E: lock-out coils of coin slots 3 and 4: on while the credits (A2) are below 9. */
#include "kk_auto.h"

int Kk_00190E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x001914u) goto L_001914;
    if (rd16(m, r->a[2]) < 9u) goto L_001922;                        /* 0x00190E cmpi.w #$9, (a2) ; 0x001912 bcs.b $1922 */
L_001914:
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) & 0xFEu);    /* 0x001914 bclr.b #$0, -$1e79(a5) */
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) & 0xFDu);    /* 0x00191A bclr.b #$1, -$1e79(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001920 rts */
    r->a[7] += 4u;
    return 0;
L_001922:
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) | 0x01u);    /* 0x001922 bset.b #$0, -$1e79(a5) */
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) | 0x02u);    /* 0x001928 bset.b #$1, -$1e79(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00192E rts */
    r->a[7] += 4u;
    return 0;
}
