/* ROM 0x01CBC4 (weak capture: the stack pop is the only effect and the FN1
 * harness does not compare SP; checked by hand against the ROM bytes):
 * tail of the 0x01CA96 rotation-clear task — drop the 0x3C-frame
 * yield argument pushed at 0x01CBBC and end the task through Line-A $A012
 * (0x0E9812 task exit), which never returns to 0x01CBC8.
 *
 *   01CBB8 51C9 FEAE   dbra d1,$1ca68        (last block of the clear loop)
 *   01CBBC 3F3C 003C   move.w #$3c,-(a7)
 *   01CBC0 A010        dc.w $a010            (60-frame yield)
 *   01CBC2 4E71        nop
 *   01CBC4 548F        addq.l #$2,a7         (entry: the $a010 resume)
 *   01CBC6 A012        dc.w $a012            (task exit)
 *   01CBC8 4E71        nop
 *   01CBCA 3F3C 0000   move.w #$0,-(a7)      (start of the next routine)
 *
 * The capture closes at 0x01CBC6, i.e. at the $A012 opcode itself, so only the
 * stack pop is measured: SP + 2 is the sole register effect and no memory byte
 * changes (the popped word, the 0x3C pushed at 0x01CBBC, is discarded and
 * never read, so F3_INJECT_STACK cannot make it observable). The harness
 * compares D0/D1/A0/A1 and memory only, so a do-nothing stub also passes; the
 * translation rests on the bytes above plus the "does not return" test below.
 * The $A012 trap is a task exit: a capture with F3_EXIT=01CBCA yields 0 pairs,
 * i.e. 0x01CBC8 onwards is never reached, so the translation stops here.
 *
 * Capture: F3_INJECT=01CBC4 F3_INJECT_AT=01B6E0 F3_EXIT=01CBC6 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: 3/3 pairs, every pair
 * same-frame, PC 0x01CBC4 -> 0x01CBC6. */
#include "bb_auto.h"

int Bb_01CBC4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 2u;                             /* 0x01CBC4 addq.l #$2,a7 */
    /* 0x01CBC6 dc.w $a012 -> 0x0E9812 task exit: the task is gone, the
     * capture's post state is taken at this trap. */
    r->pc = 0x0001CBC6u;                       /* post PC of the capture */
    return 0;
}
