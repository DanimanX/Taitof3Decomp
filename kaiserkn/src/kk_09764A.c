/* ROM 0x09764A: enqueue 0xE2, byte at SP+4, and 0xFF into A5+0x302E serial ring buffer via 0x097786, then flush via Kk_0976F2. */
#include "kk_auto.h"

int Kk_09764A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t arg;

    r->a[7] -= 2u;                                 /* 0x09764A move.b #$e2,-(a7) */
    wr8(m, r->a[7], 0xE2u);
    push_long(m, r, 0x00097652u);                  /* 0x09764E bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                 /* 0x097652 addq.l #$2,a7 */

    arg = rd8(m, r->a[7] + 4u);                    /* 0x097654 move.b $4(a7),-(a7) */
    r->a[7] -= 2u;
    wr8(m, r->a[7], arg);
    push_long(m, r, 0x0009765Cu);                  /* 0x097658 bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                 /* 0x09765C addq.l #$2,a7 */

    r->a[7] -= 2u;                                 /* 0x09765E move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00097666u);                  /* 0x097662 bsr.w $97786 */
    Kk_097786(m, r);
    r->a[7] += 2u;                                 /* 0x097666 addq.l #$2,a7 */

    do {
        push_long(m, r, 0x0009766Cu);              /* 0x097668 bsr.w $976f2 */
        if (Kk_0976F2(m, r) < 0) {
            return -1;
        }
    } while (r->d[0] != 0u);                       /* 0x09766C..0x09766E tst.l d0 ; bne.b $97668 */

    r->a[7] += 4u;                                 /* 0x097670 rts */
    return 0;
}
