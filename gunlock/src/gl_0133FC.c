/* ROM 0x0133FC: Fill 112 longs (0x1C0 bytes) at A0 with the 16-bit word D0 repeated twice */
#include "gl_auto.h"

int Gl_0133FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t w = (uint16_t)r->d[0];
    uint32_t fill = ((uint32_t)w << 16) | w;        /* 0x013400..0x013404 */
    uint16_t cnt = 0x6Fu;                           /* 0x013406 moveq #$6f, d1 */

    r->a[7] = sp - 12u;                             /* 0x0133FC movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, a0);

    for (;;) {
        wr32(m, a0, fill);                          /* 0x013408 move.l d0, (a0)+ */
        a0 += 4u;
        cnt = (uint16_t)(cnt - 1u);                 /* 0x01340A dbra d1, $13408 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x01340E movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x013412 rts */
    return 0;
}
