/* ROM 0x0A57E0: the "GAME OVER / INSERT COIN / PUSH START BUTTON" banner
 * task. It is a stackless task body that never returns: every pass clears the
 * 0x61C714 text line, writes one banner string into it through 0x0069F4
 * (colour in the high byte of each cell), pushes #0x1E and TRAP #4 to sleep
 * one frame, and finally branches back to 0x0A57E0.
 *
 *   0A57E0  print "     GAME OVER   " (0x0A5784) at 0x61C714, colour 2
 *   0A57F8  sleep 0x1E frames (TRAP #4)          <- the captured pair ends here
 *   0A5802  print a blank line (0x0A57A8)
 *   0A5824  if A5-0x7F2D: "PUSH START BUTTON" (0x0A57CB)
 *           else if the ROM locale word 0x1FFFFE == 2 and A5-0x7F5C != 1:
 *                 "  INSERT " + the coin count (0x006AA8) + " COINS"
 *           else "    INSERT COIN  " (0x0A5796)
 *   0A58B6  sleep, print the blank line, sleep, bra 0x0A57E0
 *
 * A pair can only be captured up to the first TRAP #4: the trap suspends the
 * task past the frame, and test_fn drops pairs whose frame advanced, so the
 * translation stops where the capture does (same convention as the other
 * "yield" routines). The captured registers are D0 = the end of the copied
 * text and SP after the 0x1E push. */
#include "ea_auto.h"

int Ea_0A57E0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    (void)a5;

    /* 0x0A57E0..0x0A57F4: 0x69F4(src 0x0A5784, dst 0x61C714, colour 2) */
    push_word(m, r, 0x0002u);
    push_long(m, r, 0x0061C714u);                    /* 0x0A57E4 pea.l */
    push_long(m, r, 0x000A5784u);                    /* 0x0A57EA pea.l */
    push_long(m, r, 0x000A57F4u);
    (void)Ea_0069F4(m, r);                           /* 0x0A57EE jsr $69f4 */
    r->a[7] += 0x0Au;                                /* 0x0A57F4 lea.l $a(a7),a7 */

    /* 0x0A57F8 move.l #$1e,-(a7) ; the pair ends before the TRAP #4 at
     * 0x0A57FE, which suspends the task for a frame. */
    push_long(m, r, 0x001Eu);

    return 0;
}
