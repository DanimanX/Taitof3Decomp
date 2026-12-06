/* ROM 0x0EF52A: resume point inside the task-setup body 0x0EF4A6 (after
 * the $A051 trap at 0x0EF526): release the heap block whose payload is in D3
 * through Line-A $A051 (service 0x51 -> 0x0E94D4, unlink this payload from
 * the block list); the following addq.l #8,a7 at 0x0EF530 also pops the
 * older D2 argument, so the captured region stops at that PC
 * (F3_EXIT=0EF530).
 * Fixed: the exception frame stores the dispatcher's final stacked PC 0x0EF530
 * (opcode + 4) and the CPU's supervisor SR (0x2700). */
#include "bb_auto.h"

int Bb_0EF52A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_a6 = r->a[6], frame;
    uint16_t sr = 0x2700u;

    push_long(m, r, r->d[3]);                    /* 0x0EF52A move.l d3,-(a7) */

    /* 0x0EF52C dc.w $a051: dispatcher 0x0EA2BC -> [0x0EA2E4+0x51*4] 0x0E94D4 */
    r->a[7] -= 8u;                               /* format-0 exception frame */
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, 0x000EF530u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                      /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                               /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0051u; /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x000EA2DAu);                /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    if (Bb_0E94D4(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);               /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                    /* 0x0EA2E0 unlk a6 */
    r->a[7] = frame + 12u;                       /* 0x0EA2E2 rte */
    r->sr = sr;
    /* exit PC 0x0EF530: SP still points at the pushed D3 argument. */
    return 0;
}
