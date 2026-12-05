/* ROM 0x0D1C22: stage-transition dispatch — pop the one-word Line-A argument,
 * test the long in D0 and either jump to the 0x0D1B9C loop (D0 negative) or
 * run the first transition step 0x0D1C34 (blank the current text column
 * through 0x01C6F2) and then hit the $A012 task-exit trap.
 *
 *   0D1C22 548F           addq.l #2,a7
 *   0D1C24 4A80           tst.l d0
 *   0D1C26 6B00 FF74      bmi.w $0D1B9C
 *   0D1C2A 4EBA 0008      jsr $0D1C34(pc)
 *   0D1C2E 4E71           nop
 *   0D1C30 A012           dc.w $a012           (0x0E9812 task exit)
 *   0D1C32 4E71           nop
 *
 * The capture closes at 0x0D1C3A, the point inside 0x0D1C34 where 0x01C6F2
 * has returned and the next statement is the untranslatable 0x0F456E
 * sound-chip wait, so the $A012 exit and the 0x0D1B9C branch carry no capture.
 *
 * Capture: F3_INJECT=0D1C22 F3_INJECT_AT=01B6E0 F3_EXIT=0D1C3A F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: 6/6 pairs (the text row at
 * 0x62A445 is blanked). */
#include "bb_auto.h"

int Bb_0D1C22(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x0D1C22 addq.l #$2,a7 */
    if ((int32_t)r->d[0] < 0)                   /* 0x0D1C24 tst.l d0 ; 0x0D1C26 bmi.w */
        return -1;                              /* 0x0D1B9C: no capture reaches it */
    push_long(m, r, 0x000D1C2Eu);               /* 0x0D1C2A jsr $0d1c34(pc) */
    if (Bb_0D1C34(m, r) < 0)
        return -1;
    /* 0x0D1C2E nop ; 0x0D1C30 dc.w $a012 (task exit): the capture's post state
     * is taken at 0x0D1C3A inside 0x0D1C34, so nothing after this is reached. */
    return 0;
}
