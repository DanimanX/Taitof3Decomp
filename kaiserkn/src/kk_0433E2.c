/* ROM 0x0433E2: clear two 20-byte (5-long) regions starting at 0x61CE80 and 0x61CE00. */
#include "kk_auto.h"

int Kk_0433E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061CE80u;                                     /* 0x0433E2 lea.l $61ce80.l,a0 */
    uint16_t cnt = 4u;                                             /* 0x0433E8 moveq #$4,d0 */

    for (;;) {
        wr32(m, a0, 0u);                                           /* 0x0433EA clr.l (a0)+ */
        a0 += 4u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0433EC dbra d0,$433ea */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    a0 = 0x0061CE00u;                                              /* 0x0433F0 lea.l $61ce00.l,a0 */
    cnt = 4u;                                                      /* 0x0433F6 moveq #$4,d0 */
    for (;;) {
        wr32(m, a0, 0u);                                           /* 0x0433F8 clr.l (a0)+ */
        a0 += 4u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0433FA dbra d0,$433f8 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[0] = (uint32_t)cnt;
    r->a[7] += 4u;                                                 /* 0x0433FE rts */
    return 0;
}
