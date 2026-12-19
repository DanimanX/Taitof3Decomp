/* ROM 0x055382: zero-fill a 0x10-byte region starting at 0x61C180 (16 words) */
#include "kk_auto.h"

int Kk_055382(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061C180u;                     /* 0x055382 movea.l #$61C180,A0 */
    uint32_t a1 = 0x0061E000u - 0x10u;             /* 0x055388 lea.l $61E000,A1 ; 0x05538E suba.l #$10,A1 */

    /* 0x055394 clr.w (A0)+ */
    /* 0x055396 cmpa.l A1,A0 */
    /* 0x055398 bne.w $55394 */
    for (;;) {
        wr16(m, a0, 0u);                           /* 0x055394 */
        a0 += 2u;
        if (a0 == a1) break;                       /* 0x055396/0x055398 */
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = r->a[7] + 4u;                        /* rts pops return address */
    return 0;
}
