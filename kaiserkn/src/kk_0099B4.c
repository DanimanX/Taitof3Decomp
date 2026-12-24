/* ROM 0x0099D2: also translated in this file (lines with its addresses) */
/* ROM 0x0099B4, 0x0099D2: search the 0x30 task slots at A5-0x7E9E (0x408162, stride 0x200) for an
 * active one (word < 0) whose ID word at +6 is 0x39 (the debug COLOR EDIT task): D0 = 0 and A0 =
 * that slot when found, else D0 = -1 (A0 = end of the table). Called from the debug-menu entry
 * 0x009978 (jsr $99b4.l). 0x0099D2 is Ghidra's separate entry for the "not found" rts.
 *
 * inj.py 0099B4 P_play2500 000276 N=9 MAXF=80 F3_EXIT=0099D2,0099D6 F3_EXITPC=1 F3_INJECT_ABORT=1
 *     "F3_INJECT_REGS=PC=0099B4|0099BC|0099BC,A0=0|9992|9592,D0=0|0|3"
 * (pairs end at the rts; the PC=0x0099BC entries resume in the loop with A0 aimed at ROM words that
 * satisfy the match test, so the "found" exit is exercised without a live 0x39 task.)
 */
#include "kk_auto.h"

int Kk_0099B4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0099D2u:                                                    /* 0x0099D2 rts */
    case 0x0099D6u:                                                    /* 0x0099D6 rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    case 0x0099B4u:
        r->a[0] = r->a[5] - 0x7E9Eu;                                   /* 0x0099B4 lea.l -$7e9e(a5),a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x002Fu;                   /* 0x0099B8 move.w #$2f,d0 */
        break;
    case 0x0099BCu:
        break;
    default:
        return -1;
    }

    for (;;) {
        if ((rd16(m, r->a[0]) & 0x8000u) != 0u &&                      /* 0x0099BC tst.w (a0) ; 0x0099BE bpl.b $99c8 */
            rd16(m, r->a[0] + 6u) == 0x0039u) {                        /* 0x0099C0 cmpi.w #$39,$6(a0) ; 0x0099C6 beq.b $99d4 */
            r->d[0] = 0u;                                              /* 0x0099D4 moveq #$0,d0 */
            r->pc = 0x0099D6u;                                         /* 0x0099D6 rts (pair exit) */
            return 0;
        }
        r->a[0] += 0x200u;                                             /* 0x0099C8 lea.l $200(a0),a0 */
        uint16_t c = (uint16_t)(r->d[0] - 1u);                         /* 0x0099CC dbra d0,$99bc */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | c;
        if (c == 0xFFFFu)
            break;
    }
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x0099D0 moveq #$ff,d0 */
    r->pc = 0x0099D2u;                                                 /* 0x0099D2 rts (pair exit) */
    return 0;
}
