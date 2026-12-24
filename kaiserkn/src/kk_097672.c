/* ROM 0x097672: enqueue 0xE4 and 0xFF into A5+0x302E serial ring buffer via 0x097786. */
#include "kk_auto.h"

int Kk_097672(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                                 /* 0x097672 move.b #$e4,-(a7) */
    wr8(m, r->a[7], 0xE4u);
    push_long(m, r, 0x0009767Au);                                  /* 0x097676 bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x09767A addq.l #$2,a7 */

    r->a[7] -= 2u;                                                 /* 0x09767C move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00097684u);                                  /* 0x097680 bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x097684 addq.l #$2,a7 */

    r->a[7] += 4u;                                                 /* 0x097686 rts */
    return 0;
}
