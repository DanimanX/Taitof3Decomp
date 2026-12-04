/* ROM 0x0F4E8C: debug-console command 0xE5: queue 0xE5 and 0xFF through the
 * 0x0F4F8A ring.  (No flush: the caller pumps 0x0F4EF6 itself.) */
#include "bb_auto.h"

int Bb_0F4E8C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                             /* 0x0F4E8C move.b #$e5,-(a7) */
    wr8(m, r->a[7], 0xE5u);
    push_long(m, r, 0x000F4E94u);              /* 0x0F4E90 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E94 addq.l #2,a7 */
    r->a[7] -= 2u;                             /* 0x0F4E96 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4E9Eu);              /* 0x0F4E9A bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E9E addq.l #2,a7 */
    r->a[7] += 4u;                             /* 0x0F4EA0 rts */
    return 0;
}
