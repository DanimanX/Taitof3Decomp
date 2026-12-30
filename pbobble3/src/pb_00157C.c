/* ROM 0x00157C: IRQ3 VBlank handler; acknowledge VBlank wait flag at A5-0x61C or jump to scheduler 0x0013BE. */
#include "pb_auto.h"

int Pb_00157C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if (rd8(m, a5 - 0x061Cu) == 0u) {           /* 0x00157C..0x001580 tst.b -$61c(a5) ; beq.w $158e */
        /* 0x00158E jmp $13be.l (no capture reaches it yet, not counted) */
        return -1;
    }

    wr8(m, a5 - 0x061Bu, 0xFFu);                /* 0x001584 st.b -$61b(a5) */
    wr8(m, a5 - 0x061Cu, 0x00u);                /* 0x001588 sf.b -$61c(a5) */

    r->sr = rd16(m, sp);                        /* 0x00158C rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
