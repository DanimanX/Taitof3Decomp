/* ROM 0x00B402: clear two 0x38-byte blocks backwards from A4 and A4-0x80. */
#include "kk_auto.h"

int Kk_00B402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[4];                                         /* 0x00B402 movea.l a4,a0 */
    uint32_t d1 = 1u;                                              /* 0x00B404 moveq #$1,d1 */
    uint32_t d0 = 0u;

    for (;;) {
        push_long(m, r, a0);                                       /* 0x00B406 move.l a0,-(a7) */
        d0 = 0x0Du;                                                /* 0x00B408 moveq #$d,d0 */
        for (;;) {
            a0 -= 4u;                                              /* 0x00B40A clr.l -(a0) */
            wr32(m, a0, 0u);
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x00B40C dbra d0,$b40a */
            if ((uint16_t)d0 == 0xFFFFu) {
                break;
            }
        }
        a0 = rd32(m, r->a[7]);                                     /* 0x00B410 movea.l (a7)+,a0 */
        r->a[7] += 4u;
        a0 -= 0x80u;                                               /* 0x00B412 lea.l -$80(a0),a0 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);   /* 0x00B416 dbra d1,$b406 */
        if ((uint16_t)d1 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                             /* 0x00B41A rts */
    return 0;
}
