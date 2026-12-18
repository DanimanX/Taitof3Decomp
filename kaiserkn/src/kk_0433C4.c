/* ROM 0x0433C4: clear two 20-byte (5-long) regions ending at 0x61CED0 and 0x61CE50. */
#include "kk_auto.h"

int Kk_0433C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061CED0u;                                     /* 0x0433C4 lea.l $61ced0.l,a0 */
    uint16_t cnt = 4u;                                             /* 0x0433CA moveq #$4,d0 */

    for (;;) {
        a0 -= 4u;                                                  /* 0x0433CC clr.l -(a0) */
        wr32(m, a0, 0u);
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0433CE dbra d0,$433cc */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    a0 = 0x0061CE50u;                                              /* 0x0433D2 lea.l $61ce50.l,a0 */
    cnt = 4u;                                                      /* 0x0433D8 moveq #$4,d0 */
    for (;;) {
        a0 -= 4u;                                                  /* 0x0433DA clr.l -(a0) */
        wr32(m, a0, 0u);
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0433DC dbra d0,$433da */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[0] = (uint32_t)cnt;
    r->a[7] += 4u;                                                 /* 0x0433E0 rts */
    return 0;
}
