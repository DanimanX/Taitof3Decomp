/* ROM 0x00CE32: fragment of the boot/palette-load task body: drop the 16 bytes
 * of a previous Line-A 0xA01F copy request, then suspend the task for one frame
 * through Line-A 0xA010.  The continuation after the yield (0x00CE3E) queues
 * the two 0x200-unit palette copies to 0x444800 / 0x445000 through 0xA01F and
 * yields again; it is outside the captured region.  The capture's post state is
 * taken at the trap (0x00CE3A).  This fragment only moves SP and pushes one
 * word, so it is verified in segment mode (SEG=1: PC and SP are compared). */
#include "bb_auto.h"

int Bb_00CE32(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                          /* 0x00CE32 adda.w #$10,a7 */
    push_word(m, r, 1u);                       /* 0x00CE36 move.w #$1,-(a7) */
    /* 0x00CE3A dc.w $a010: one-frame task yield; the capture's post state is
     * taken at this instruction. */
    r->pc = 0x0000CE3Au;
    return 0;
}
