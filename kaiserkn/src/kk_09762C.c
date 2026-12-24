/* ROM 0x09762C: enqueue 0xE1 and 0xFF into A5+0x302E serial ring buffer via 0x097786, then flush via Kk_0976F2. */
#include "kk_auto.h"

int Kk_09762C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                                 /* 0x09762C move.b #$e1,-(a7) */
    wr8(m, r->a[7], 0xE1u);
    push_long(m, r, 0x00097634u);                                  /* 0x097630 bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x097634 addq.l #$2,a7 */

    r->a[7] -= 2u;                                                 /* 0x097636 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0009763Eu);                                  /* 0x09763A bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x09763E addq.l #$2,a7 */

    do {
        push_long(m, r, 0x00097644u);                              /* 0x097640 bsr.w $976f2 */
        if (Kk_0976F2(m, r) < 0) {
            return -1;
        }
    } while (r->d[0] != 0u);                                       /* 0x097644..0x097646 tst.l d0 ; bne.b $97640 */

    r->a[7] += 4u;                                                 /* 0x097648 rts */
    return 0;
}
