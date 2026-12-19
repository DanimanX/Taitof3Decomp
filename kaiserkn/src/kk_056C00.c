/* ROM 0x056C00: clear 512 words (0x400 bytes) at 0x610000 to zero */
#include "kk_auto.h"

int Kk_056C00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00610000u;                     /* 0x056C00 lea.l $610000, a0 */
    uint16_t d0 = 0x01FF;                          /* 0x056C06 move.w #$1FF, d0 */

    for (;;) {                                     /* 0x056C0A move.w #$0, (a0)+ */
        wr16(m, a0, 0u);
        a0 += 2u;
        if (--d0 == 0xFFFFu) break;                /* 0x056C0E dbra d0, $56C0A */
    }

    r->a[0] = a0;                                  /* 0x056C12 rts */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;
    return 0;
}
