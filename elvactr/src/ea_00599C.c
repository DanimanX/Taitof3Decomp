/* ROM 0x00599C: clear the flags word at +0x10 of the object the task struct
 * at A4 points to. The callers (0x16A2E0, 0x16D674, both task-body tails) keep
 * A4 = their task struct and [A4+4] = the task's object (0x16D61C does the same
 * `movea.l $4(a4),a0` and tests bit 5 of $10(a0)); this routine zeroes that
 * word. Registers: only A0 changes (the loaded object pointer); SP +4. */
#include "ea_auto.h"

int Ea_00599C(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 4u);                /* 0x00599C movea.l $4(a4),a0 */
    wr16(m, r->a[0] + 0x10u, 0u);                   /* 0x0059A0 clr.w $10(a0) */
    r->a[7] += 4u;                                  /* 0x0059A4 rts */
    return 0;
}
