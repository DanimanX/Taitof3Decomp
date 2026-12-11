/* ROM 0x090F24: zero-fill 0x2A0 bytes from A4+0x60 up to A4+0x300 (672 bytes). */
#include "gl_auto.h"

int Gl_090F24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x0300u; /* 0x090F24 lea.l $300(a4), a3 */
    uint32_t sp = r->a[7];
    uint16_t d4 = 0x0029u;           /* 0x090F30 moveq #$29, d4 */

    r->d[0] = 0u;                    /* 0x090F28 moveq #$0, d0 */
    r->d[1] = 0u;                    /* 0x090F2A moveq #$0, d1 */
    r->d[2] = 0u;                    /* 0x090F2C moveq #$0, d2 */
    r->d[3] = 0u;                    /* 0x090F2E moveq #$0, d3 */

    for (;;) {
        a3 -= 16u;                   /* 0x090F32 movem.l d0-d3, -(a3) */
        wr32(m, a3 + 0u, 0u);
        wr32(m, a3 + 4u, 0u);
        wr32(m, a3 + 8u, 0u);
        wr32(m, a3 + 12u, 0u);
        if (d4 == 0u) {              /* 0x090F36 dbra d4, $90f32 */
            d4 = 0xFFFFu;
            break;
        }
        d4 = (uint16_t)(d4 - 1u);
    }

    r->d[4] = d4;
    r->a[3] = a3;
    r->a[7] = sp + 4u;               /* 0x090F3A rts */
    return 0;
}
