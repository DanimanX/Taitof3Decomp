/* ROM 0x001008: resume point of the game-start state handler: drop the word
 * argument; a negative D0 (state flag in bit 31) goes straight to 0x000FD2,
 * otherwise run 0x00151E and 0x0015D0 and branch on the returned byte 0xFF
 * (0x000B00) or anything else (0x000FB4).
 * PREFIX ONLY: the capture exits at the branch targets 0x000FD2 and 0x000B00;
 * no captured pair takes the 0x000FB4 exit, so that path is not counted. */
#include "bb_auto.h"

int Bb_001008(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                               /* 0x001008 addq.l #$2,a7 */
    if (r->d[0] & 0x80000000u)                   /* 0x00100A tst.l d0 ; 0x00100C bmi.w $fd2 */
        return 0;                                /* capture exit at 0x000FD2 */

    push_long(m, r, 0x00001014u);                /* 0x001010 jsr $151e(pc) */
    if (Bb_00151E(m, r) < 0)
        return -1;
    push_long(m, r, 0x00001018u);                /* 0x001014 jsr $15d0(pc) */
    if (Bb_0015D0(m, r) < 0)
        return -1;
    /* 0x001018 cmpi.b #$ff,d0 ; 0x00101C bne.w $fb4 (no capture reaches it)
     * ; 0x001020 bra.w $b00: capture exit at 0x000B00. */
    return 0;
}
