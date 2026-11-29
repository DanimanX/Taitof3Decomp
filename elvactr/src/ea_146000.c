/* ROM 0x146000: the executable prefix of the blob at 0x146000 — two byte
 * operations on D0 followed by a bsr into the table that follows:
 *
 *   146000  subi.b #$21,d0
 *   146004  neg.b  d0
 *   146006  bsr.b  $146027   ; pushes 0x00146008
 *
 * This is as far as the ROM can execute from 0x146000.  The region is a data
 * table (the code before it ends with the rts at 0x145942, and 0x145944 holds
 * a long pointer table), and the bsr target 0x146027 decodes as
 * `move.l d4,d1` followed at 0x146029 by the word 0x0061 = ORI.W with
 * destination EA mode 4 (immediate), which is not a legal destination: the
 * CPU takes an illegal-instruction exception into the 0xFFFFFFFF vector and
 * halts.  MAME never reaches any PC >= 0x146029 from this entry (checked with
 * an exit list covering every 2-byte boundary up to 0x146800), and the game
 * never executes 0x146000 in 900 frames of P_play3500 either — the capture is
 * an injected call that stops at the bsr target.
 *
 * Only D0 (low byte) changes and the bsr pushes its return address on the
 * stack. */
#include "ea_auto.h"

int Ea_146000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint8_t b;

    b = (uint8_t)(((uint8_t)d0) - 0x21u);          /* 0x146000 subi.b #$21,d0 */
    b = (uint8_t)(0u - b);                         /* 0x146004 neg.b d0 */
    r->d[0] = (d0 & 0xFFFFFF00u) | (uint32_t)b;

    push_long(m, r, 0x00146008u);                  /* 0x146006 bsr.b $146027 */
    return 0;
}
