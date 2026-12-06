/* ROM 0x0B5C3C: begin the round-banner sequence: clear the five 0x6D60-0x6D68
 * words, run 0x0B2B46, 0x0B5E58 and 0x0B5F34, and only continue (0x0B5C66)
 * when the banner word A5+0x6DC8 came out non-zero.
 *
 * SEGMENT ONLY: the 0x0B5C66 branch calls 0x0B5CE8, which suspends the task, so
 * the rest of the routine (0x0B5CE8 -> 0x0B6588, the 0x0B6568 tail and the
 * A5+0x6DC8 == 0 path at 0x0B6558) lives in later frames. The capture stops at
 * 0x0B5C66.
 * Fix: the return address after bsr 0x0B5F34 is 0x0B5C5E, not 0x0B5C60. */
#include "bb_auto.h"

int Bb_0B5C3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x6D68u, 0u);                 /* 0x0B5C3C clr.w $6d68(a5) */
    wr16(m, a5 + 0x6D60u, 0u);                 /* 0x0B5C40 clr.w $6d60(a5) */
    wr16(m, a5 + 0x6D62u, 0u);                 /* 0x0B5C44 clr.w $6d62(a5) */
    wr16(m, a5 + 0x6D64u, 0u);                 /* 0x0B5C48 clr.w $6d64(a5) */
    wr16(m, a5 + 0x6D66u, 0u);                 /* 0x0B5C4C clr.w $6d66(a5) */

    push_long(m, r, 0x000B5C56u);              /* 0x0B5C50 jsr $b2b46.l */
    if (Bb_0B2B46(m, r) < 0)
        return -1;
    push_long(m, r, 0x000B5C5Cu);              /* 0x0B5C56 bsr.w $b5e58 */
    if (Bb_0B5E58(m, r) < 0)
        return -1;
    push_long(m, r, 0x000B5C5Eu);              /* 0x0B5C5A bsr.w $b5f34 */
    if (Bb_0B5F34(m, r) < 0)
        return -1;

    if (rd16(m, a5 + 0x6DC8u) == 0u)           /* 0x0B5C5E tst.w $6dc8(a5) */
        return -1;                             /* 0x0B5C62 beq.w $b6558 (not captured) */
    /* 0x0B5C66 bsr.w $b5ce8 suspends the task: captured exit. */
    return 0;
}
