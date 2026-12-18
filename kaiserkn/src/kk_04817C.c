/* ROM 0x04817C: fill 0x70 longs (0x1C0 bytes) in GFX RAM at 0x627600 + (int16_t)(A5-0x7EF8) with duplicated D0.w. */
#include "kk_auto.h"

int Kk_04817C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00627600u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04817C..0x048182 lea.l $627600.l,a0 ; adda.w -$7ef8(a5),a0 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t d1 = ((uint32_t)d0w << 16) | d0w;                     /* 0x048186..0x04818A move.w d0,d1 ; swap d1 ; move.w d0,d1 */
    uint16_t cnt = 0x006Fu;                                        /* 0x04818C moveq #$6f,d0 */

    for (;;) {
        wr32(m, a0, d1);                                           /* 0x04818E move.l d1,(a0)+ */
        a0 += 4u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x048190 dbra d0,$4818e */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = d1;
    r->d[0] = 0x0000FFFFu;
    r->a[7] += 4u;                                                 /* 0x048194 rts */
    return 0;
}
