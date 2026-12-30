/* ROM 0x0401B8: post-link entry of 0x0401AC; clear 64 KiB at 0x620000 (D0 even) or 0x630000 (D0 odd), restore D0/A0, and unwind A6 frame. */
#include "pb_auto.h"

int Pb_0401B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t d0 = ((r->d[0] & 1u) << 16);           /* 0x0401B8..0x0401BE andi.w #$1,d0 ; swap d0 ; clr.w d0 */
    uint32_t a0 = 0x00620000u + d0;                 /* 0x0401C0 lea.l $620000(d0.l), a0 */
    uint32_t cnt = 0x7FFFu;                         /* 0x0401C8 move.l #$7fff, d0 */

    for (;;) {
        wr16(m, a0, 0u);                            /* 0x0401CE clr.w (a0)+ */
        a0 += 2u;
        if (cnt == 0u) {                            /* 0x0401D0 dbra d0, $401ce */
            break;
        }
        cnt--;
    }

    r->d[0] = rd32(m, sp + 0u);                     /* 0x0401D4 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, sp + 4u);

    r->a[6] = rd32(m, a6);                          /* 0x0401D8 unlk a6 */
    r->a[7] = a6 + 8u;                              /* 0x0401D8..0x0401DA unlk a6 ; rts */
    return 0;
}
