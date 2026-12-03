/* ROM 0x0AE058: animate A4 via 0x0431AE, advance X by A4+0x28 and Y by 2;
 * clear (A4) when bit 5 of A4+3 is set. */
#include "bb_auto.h"

int Bb_0AE058(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], vx;

    r->a[7] -= 4u; wr32(m, r->a[7], a4);        /* 0x0AE058 pea (a4) */
    push_long(m, r, 0x000AE060u);               /* 0x0AE05A jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0AE060 lea $4(a7),a7 */
    vx = rd32(m, a4 + 0x28u);                   /* 0x0AE064 */
    r->d[0] = vx;
    wr32(m, a4 + 6u, rd32(m, a4 + 6u) + vx);    /* 0x0AE068 */
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + 2u)); /* 0x0AE06C */
    if (rd8(m, a4 + 3u) & 0x20u)                /* 0x0AE070 btst #5,$3(a4) */
        wr32(m, a4, 0u);                        /* 0x0AE078 clr.l (a4) */
    r->a[7] += 4u;                              /* 0x0AE07A rts */
    return 0;
}
