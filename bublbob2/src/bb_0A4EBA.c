/* ROM 0x0A4EBA: per-frame task body (continuation after the Line-A 0xA010
 * yield at 0x0A4EB8) of the 0x4B0-iteration screen-transition loop: D7 = 0x4B0,
 * then the eight sub-steps 0x0A4FEE, 0x0A5140, 0x0A5116, 0x0A4F64, 0x0A5594,
 * 0x0A54A4, 0x0A5676 and 0x0A55D0 run in order; every register is saved
 * (movem.l d0-d7/a0-a6) and 0x0A56CC draws the step.  The capture ends at
 * 0x0A4EE8 (the jsr 0x0D11E that follows, the movem restore, the one-frame
 * push and the 0xA010 yield, and then the D7 loop tail at 0x0A4EFA which
 * branches back to 0x0A4EC0, belong to the rest of the frame). */
#include "bb_auto.h"

int Bb_0A4EBA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x0A4EBA addq.l #$2,a7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x04B0u; /* 0x0A4EBC move.w #$4b0,d7 */

    push_long(m, r, 0x000A4EC4u);              /* 0x0A4EC0 bsr $a4fee */
    if (Bb_0A4FEE(m, r) < 0) return -1;
    push_long(m, r, 0x000A4EC8u);              /* 0x0A4EC4 bsr $a5140 */
    if (Bb_0A5140(m, r) < 0) return -1;
    push_long(m, r, 0x000A4ECCu);              /* 0x0A4EC8 bsr $a5116 */
    if (Bb_0A5116(m, r) < 0) return -1;
    push_long(m, r, 0x000A4ED0u);              /* 0x0A4ECC bsr $a4f64 */
    if (Bb_0A4F64(m, r) < 0) return -1;
    push_long(m, r, 0x000A4ED4u);              /* 0x0A4ED0 bsr $a5594 */
    if (Bb_0A5594(m, r) < 0) return -1;
    push_long(m, r, 0x000A4ED8u);              /* 0x0A4ED4 bsr $a54a4 */
    if (Bb_0A54A4(m, r) < 0) return -1;
    push_long(m, r, 0x000A4EDCu);              /* 0x0A4ED8 bsr $a5676 */
    if (Bb_0A5676(m, r) < 0) return -1;
    push_long(m, r, 0x000A4EE0u);              /* 0x0A4EDC bsr $a55d0 */
    if (Bb_0A55D0(m, r) < 0) return -1;

    /* 0x0A4EE0 movem.l d0-d7/a0-a6,-(a7) (15 longs, pushed in mask order) */
    push_long(m, r, r->a[6]);
    push_long(m, r, r->a[5]);
    push_long(m, r, r->a[4]);
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    push_long(m, r, 0x000A4EE8u);              /* 0x0A4EE4 bsr $a56cc */
    if (Bb_0A56CC(m, r) < 0) return -1;
    /* 0x0A4EE8: the capture's post state is taken here. */
    r->pc = 0x000A4EE8u;
    return 0;
}
