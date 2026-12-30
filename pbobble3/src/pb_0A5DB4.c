/* ROM 0x0A5DB4: clear 128 bytes (32 longs) at 0x0041CEF0..0x0041CF6F. */
#include "pb_auto.h"

int Pb_0A5DB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0w;

    r->a[7] = sp - 8u;                              /* 0x0A5DB4 movem.l d0/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    a0 = 0x0041CEF0u;                               /* 0x0A5DB8 lea.l $41cef0.l, a0 */
    d0w = 7u;                                       /* 0x0A5DBE move.w #$7, d0 */
    do {                                            /* 0x0A5DC2..0x0A5DCA clr.l (a0)+ x4 ; dbra d0 */
        wr32(m, a0 + 0u, 0u);
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);
        a0 += 16u;
    } while (d0w-- != 0u);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0A5DCE movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x0A5DD2 rts */
    return 0;
}
