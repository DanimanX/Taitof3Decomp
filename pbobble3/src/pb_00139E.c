/* ROM 0x00139E: TRAP #12 handler; OR word arg at SP+8 into task word table A5-0x292C indexed by A5-0x29BA. */
#include "pb_auto.h"

int Pb_00139E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint16_t d2w;
    uint32_t d3;
    uint32_t a4;
    uint32_t target;

    r->sr |= 0x0700u;                           /* 0x00139E ori.w #$700, sr */

    r->a[7] = save_sp;                          /* 0x0013A2 movem.l d2-d3/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->a[4]);

    d2w = rd16(m, a5 - 0x29BAu);                /* 0x0013A6 move.w -$29ba(a5), d2 */
    d3 = rd32(m, save_sp + 0x14u);              /* 0x0013AA move.l $14(a7), d3 */
    a4 = a5 - 0x292Cu;                          /* 0x0013AE lea.l -$292c(a5), a4 */
    d2w = (uint16_t)(d2w + d2w);                /* 0x0013B2 add.w d2, d2 */
    target = a4 + (uint32_t)(int32_t)(int16_t)d2w;
    wr16(m, target, rd16(m, target) | (uint16_t)d3); /* 0x0013B4 or.w d3, (a4, d2.w) */

    r->d[2] = rd32(m, save_sp + 0u);            /* 0x0013B8 movem.l (a7)+, d2-d3/a4 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->a[4] = rd32(m, save_sp + 8u);
    r->sr = rd16(m, sp);                        /* 0x0013BC rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
