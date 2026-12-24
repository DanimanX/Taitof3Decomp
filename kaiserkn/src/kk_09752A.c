/* ROM 0x09752A: enqueue (stack byte SP+4 | 0xC0) followed by 0xFF into A5+0x302E serial ring buffer via 0x097786. */
#include "kk_auto.h"

int Kk_09752A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t cmd;

    push_long(m, r, r->a[6]);                                      /* 0x09752A link.w a6,#$0 */
    r->a[6] = r->a[7];

    cmd = (uint8_t)(rd8(m, r->a[6] + 8u) | 0xC0u);                 /* 0x09752E..0x097532 move.b $8(a6),d0 ; ori.b #$c0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    r->a[7] -= 2u;                                                 /* 0x097536 move.b d0,-(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x0009753Cu);                                  /* 0x097538 bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x09753C addq.l #$2,a7 */

    r->a[7] -= 2u;                                                 /* 0x09753E move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00097546u);                                  /* 0x097542 bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x097546 addq.l #$2,a7 */

    r->a[7] = r->a[6];                                             /* 0x097548 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x09754A rts */
    return 0;
}
