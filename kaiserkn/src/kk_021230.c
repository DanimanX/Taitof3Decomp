/* ROM 0x021230: Dispatch the approach task by the object variant. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_021230(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x021230 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x021232 movea.l $2c(a2), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x021236 move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x02123A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00021244u + (uint32_t)(int16_t)r->d[0])); /* 0x02123C move.w $21244(pc, d0.w), d0 */
    return leave(r, 0x00021244u + (uint32_t)(int16_t)r->d[0]);           /* 0x021240 jmp $21244(pc, d0.w) */
}
