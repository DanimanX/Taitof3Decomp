/* ROM 0x0B50EA: reset AI sub-step counter A0+0xA2 and advance state A0+0xA0 (exits at 0x0B50F4). */
#include "pb_auto.h"

int Pb_0B50EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr16(m, a0 + 0xA2u, 0u);                                    /* 0x0B50EA clr.w $a2(a0) */
    wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u)); /* 0x0B50EE addi.w #$1, $a0(a0) */
    /* stops at 0x0B50F4 (F3_EXIT=0B50F4 F3_INJECT_ABORT=1), SP stays at entry_SP */
    return 0;
}
