/* ROM 0x0A445C: copy 16 longs (64 bytes) from ROM 0x0A44B2 to Work RAM 0x40EFF4. */
#include "gl_auto.h"

int Gl_0A445C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1;
    uint16_t d0w;

    /* 0x0A445C  movem.l d0/a0-a1, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[0]);

    /* 0x0A4460  lea.l $40eff4.l, a0 ; 0x0A4466 lea.l $a44b2.l, a1 ; 0x0A446C moveq #$7, d0 */
    a0 = 0x0040EFF4u;
    a1 = 0x000A44B2u;
    d0w = 7u;
    do {
        wr32(m, a0, rd32(m, a1));               /* 0x0A446E move.l (a1)+, (a0)+ */
        a1 += 4u;
        a0 += 4u;
        wr32(m, a0, rd32(m, a1));               /* 0x0A4470 move.l (a1)+, (a0)+ */
        a1 += 4u;
        a0 += 4u;
    } while (d0w-- != 0u);                      /* 0x0A4472 dbra d0, $a446e */

    /* 0x0A4476  movem.l (a7)+, d0/a0-a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->a[7] += 4u;                              /* 0x0A447A rts */
    return 0;
}
