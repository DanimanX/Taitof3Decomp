/* ROM 0x000F80: message task, "bump the phase byte, then repaint or jump into
 * the scheduler body" section:
 *
 *   000F80  addq.l #$2,a7                 (pop the word the $A011 call pushed)
 *   000F82  tst.l d0 ; bmi.w 0x000F52     (negative -> back into 0x000F50's
 *                                          yield path, a different function)
 *   000F88  addq.b #$1,-$326c(a5)         phase counter (A5-0x326C = 0x404D94)
 *   000F8C  tst.l $340.l ; beq.w 0x000A5C (second phase not armed: jump into
 *                                          the scheduler task body at 0x0A5C)
 *   000F96  jsr 0x64FA                    (repaint; yields at 0x00CE12)
 *
 * PREFIX ONLY: the capture (injected call, D0 = 3) stops at 0x000F8C, right
 * after the byte increment; nothing past it is observed. Both exits of the
 * prefix leave for other code: 0x000F52 is inside 0x000F50's body and 0x000A5C
 * is the endless scheduler task body, and 0x0064FA reaches the $A010 yield at
 * 0x00CE3A (through 0x0EE1D4's Line-A $A039), so the tail is untranslated. */
#include "bb_auto.h"

int Bb_000F80(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                     /* 0x000F80 addq.l #$2,a7 */
    if ((r->d[0] & 0x80000000u) != 0u)                 /* 0x000F82 tst.l d0 ; 0x000F84 bmi.w */
        return -1;                                     /* 0x000F52: 0x000F50's yield path */
    wr8(m, r->a[5] - 0x326Cu,                          /* 0x000F88 addq.b #$1,-$326c(a5) */
        (uint8_t)(rd8(m, r->a[5] - 0x326Cu) + 1u));
    /* 0x000F8C tst.l $340.l ; 0x000F92 beq.w 0x000A5C ; 0x000F96 jsr 0x64FA:
     * no capture reaches any of them. */
    return 0;
}
