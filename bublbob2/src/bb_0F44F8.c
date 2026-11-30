/* ROM 0x0F44F8: take the pending byte for slot (A0)&0x7F from A5-0x7340
 * (cleared), and when it was set queue the commands 04 86 <b> 00 and
 * 03 82 <b> through 0x0F4238. */
#include "bb_auto.h"

int Bb_0F44F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a2;
    uint32_t d0, d2 = r->d[2];

    d0 = (uint32_t)(rd8(m, r->a[0]) & 0x7Fu);   /* 0x0F44F8 moveq ; move.b (a0) ; andi.b #$7f */
    a2 = a5 - 0x7340u;                          /* 0x0F4500 */
    d2 = (d2 & 0xFFFFFF00u) | rd8(m, a2 + d0);  /* 0x0F4504 move.b (a2,d0.w),d2 */
    r->d[0] = d0;
    r->d[2] = d2;
    r->a[2] = a2;
    if ((uint8_t)d2 == 0u) {                    /* 0x0F4508 beq */
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a2 + d0, 0u);                        /* 0x0F450A clr.b (a2,d0.w) */
    a2 = a5 - 0x72C0u;                          /* 0x0F450E */
    wr16(m, a2, 0x0486u);                       /* 0x0F4512 */
    wr8(m, a2 + 2u, (uint8_t)d2);               /* 0x0F4516 */
    wr8(m, a2 + 3u, 0u);                        /* 0x0F4518 */
    r->a[2] = a2 + 4u;
    push_long(m, r, 0x000F4520u);               /* 0x0F451C bsr.w 0x0F4238 */
    Bb_0F4238(m, r);
    a2 = a5 - 0x72C0u;                          /* 0x0F4520 */
    wr16(m, a2, 0x0382u);                       /* 0x0F4524 */
    wr8(m, a2 + 2u, (uint8_t)r->d[2]);          /* 0x0F4528 */
    r->a[2] = a2 + 3u;
    push_long(m, r, 0x000F452Eu);               /* 0x0F452A bsr.w 0x0F4238 */
    Bb_0F4238(m, r);
    r->a[7] += 4u;                              /* 0x0F452E rts */
    return 0;
}
