/* ROM 0x00B7C4: task body that drops its word argument and uploads the palette
 * of the current player through 0x00D136, which suspends the task for one frame
 * at its own $A010 (0x00D18A) and resumes at 0x00D18E; after that 0x00B7CA
 * re-inits the player objects (0x0175B8) and pushes the 6-byte job descriptor
 * for the Line-A $A011 printer call (0x1D1B2).
 * PREFIX ONLY: the capture (F3_EXIT 0x00D18A, the callee's yield) stops there
 * so pre and post stay in the same frame. */
#include "bb_auto.h"

int Bb_00B7C4(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                 /* 0x00B7C4 addq.l #$2,a7 */
    push_long(m, r, 0x0000B7CAu);                  /* 0x00B7C6 bsr.w 0x00D136 */
    if (Bb_00D136(m, r) < 0)                       /* ends at its 0x00D18A $A010 yield */
        return -1;
    /* 0x00B7CA jsr $175b8.l ; 0x00B7D0 move.w #$5,-(a7) ; 0x00B7D4 move.w
     * #$1,-(a7) ; 0x00B7D8 pea.l $1d1b2.l ; 0x00B7DE dc.w $a011
     * (not reached by the capture; 0x00D18E's resume and the printer call are
     * not translated here) */
    return 0;                                      /* stop at the captured exit 0x00D18A */
}
