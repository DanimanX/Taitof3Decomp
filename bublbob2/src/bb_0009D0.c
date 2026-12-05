/* ROM 0x0009D0: head of the boot/attract task block: clear a text row
 * (0x01C63A, Line-A 0xA038), then call the empty hook 0x00CF84. After that the
 * block queues the palette copy and suspends the task for a frame (0x00CE12),
 * resets the trackers at A5-0x3276/-0x3274/-0x3272, A5-0x326C/-0x326B,
 * A5+0x20C4, A5+0x1FA, A5+0x27E and enters the 0x000A64 task-create path.
 *
 * PREFIX ONLY: 0x00CE12 ends in a Line-A 0xA010 suspend, so every exit past
 * 0x0009DC is 8 frame ticks after the entry and the harness skips the pair as
 * VBlank-interrupted. The capture therefore stops at the 0x00CE12 call; the
 * 0x0009E2..0x000A7E remainder of the block has no usable capture. */
#include "bb_auto.h"

/* ROM 0x00CF84: empty hook (a lone rts) the task head calls through jsr. */
static int sub_00CF84(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                              /* 0x00CF84 rts */
    return 0;
}

int Bb_0009D0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000009D6u);               /* 0x0009D0 jsr $1c63a.l */
    if (Bb_01C63A(m, r) < 0)
        return -1;

    push_long(m, r, 0x000009DCu);               /* 0x0009D6 jsr $cf84.l */
    if (sub_00CF84(m, r) < 0)
        return -1;

    /* 0x0009DC jsr $ce12.l: capture exit (its $a010 suspend crosses frames). */
    return 0;
}
