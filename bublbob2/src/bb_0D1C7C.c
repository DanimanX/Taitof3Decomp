/* ROM 0x0D1C7C: task step that clears the "stage over" message block
 * (A5-0x3280 long, A5+0x49C/0x49E words), runs 0x006480, posts the message
 * 0x0000BD88 via 0x017578 and then waits 0x0D frames through 0x01C78C.
 *
 * SEGMENT ONLY: 0x01C78C suspends this task for the given number of frames,
 * so the rest of the routine (0x0D1CB6 onwards: 0x00385A, 0x01B3E0, the
 * second 0x006480/0x017578 pair and the $A010 yield at 0x0D1CDC) belongs to
 * later frames. The capture stops at the call's first instruction (exit PC
 * 0x01C78C) with the return address 0x0D1CB2 pushed. */
#include "bb_auto.h"

int Bb_0D1C7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                             /* 0x0D1C7C addq.l #$2,a7 */
    wr32(m, a5 - 0x3280u, 0u);                 /* 0x0D1C7E move.l #$0,-$3280(a5) */
    wr16(m, a5 + 0x049Cu, 0u);                 /* 0x0D1C86 move.w #$0,$49c(a5) */
    wr16(m, a5 + 0x049Eu, 0u);                 /* 0x0D1C8C move.w #$0,$49e(a5) */

    push_long(m, r, 0x000D1C98u);              /* 0x0D1C92 jsr $6480.l */
    if (Bb_006480(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000BD88u);              /* 0x0D1C98 pea.l $bd88.l */
    push_long(m, r, 0x000D1CA4u);              /* 0x0D1C9E jsr $17578.l */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D1CA4 adda.w #$4,a7 */

    push_word(m, r, 0x000Du);                  /* 0x0D1CA8 move.w #$d,-(a7) */
    /* 0x0D1CAC jsr $1c78c.l: the task sleeps 13 frames; the capture ends at
     * 0x01C78C with the return address 0x0D1CB2 on the stack. */
    push_long(m, r, 0x000D1CB2u);
    return 0;
}
