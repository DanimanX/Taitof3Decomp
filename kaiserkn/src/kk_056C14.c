/* ROM 0x056C14: look up word in table at 0x056C22 indexed by byte (A5+0x631B) into D0.w. */
#include "kk_auto.h"

int Kk_056C14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0u;                                              /* 0x056C14 moveq #$0, d0 */
    uint8_t idx = rd8(m, r->a[5] + 0x631Bu);                       /* 0x056C16 move.b $631b(a5), d0 */
    uint16_t d0w = (uint16_t)idx;

    d0w = (uint16_t)(d0w + d0w);                                   /* 0x056C1A add.w d0, d0 */
    d0w = rd16(m, (uint32_t)((int32_t)0x00056C22 + (int32_t)(int16_t)d0w)); /* 0x056C1C move.w $56c22(pc, d0.w), d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->a[7] += 4u;                                                 /* 0x056C20 rts */
    return 0;
}
