/* ROM 0x045904: clear 48 bytes at tilemap 0x610910 and clear bit 7 of *(A6). */
#include "bb_auto.h"

int Bb_045904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00610910u;                                           /* 0x045904 lea $610910.l,a0 */

    for (int i = 0; i < 12; i++) {                                       /* 0x04590A-0x04594C */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    r->a[0] = a0;
    wr8(m, r->a[6], rd8(m, r->a[6]) & (uint8_t)~0x80u);                  /* 0x045952 bclr #7,(a6) */
    r->a[7] += 4u;                                                       /* 0x045956 rts */
    return 0;
}
