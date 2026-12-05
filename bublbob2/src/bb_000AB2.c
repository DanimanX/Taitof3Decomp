/* ROM 0x000AB2: tail fragment of the boot "wait for a key/pad answer" step.
 * It drops the 2-byte frame word a Line-A left on the stack, and when D0
 * (that Line-A's answer, non-negative = answer received) is not negative it
 * bumps the "answer seen" counter at A5-0x3270 (0x404D90) and branches into
 * 0x000B00 (the boot state machine: set A5-0x326B = 1 and test the 0xFFFFE
 * word). The negative answer branches back to 0x000A84, the $A010 wait loop.
 *
 *   0AB2  addq.l #2,a7
 *   0AB4  tst.l d0
 *   0AB6  bmi.w 0A84
 *   0ABA  addq.w #1,-$3270(a5)
 *   0ABE  bra.w 0B00
 *
 * The routine has no rts: 0x000ABE hands control to 0x000B00, which is not
 * part of this entry (boot code, Line-A $A011/$A010). The capture (entry
 * 0x000AB2, exit 0x000B00) only reaches the fall-through path, so the bmi
 * target 0x000A84 is not modelled. */
#include "bb_auto.h"

int Bb_000AB2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[7] += 2u;                               /* 0x000AB2 addq.l #2,a7 */
    if ((r->d[0] & 0x80000000u) != 0u)           /* 0x000AB4 tst.l d0 ; 0x000AB6 bmi.w */
        return -1;                               /* 0x000A84 (no capture reaches it) */
    wr16(m, a5 - 0x3270u,                        /* 0x000ABA addq.w #1,-$3270(a5) */
         (uint16_t)(rd16(m, a5 - 0x3270u) + 1u));
    return 0;                                    /* 0x000ABE bra.w $b00 (out of this entry) */
}
