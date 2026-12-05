/* ROM 0x0B6536: clear the 0x47 x 0x40 byte "post" (item/sparkle) pool at
 * A5-0x55B8 and then yield the task with Line-A 0xA010 (argument 2). The
 * capture's post state is taken at the 0xA010, so the draft stops there, as
 * bb_000444 does. */
#include "bb_auto.h"

int Bb_0B6536(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x55B8u);        /* 0x0B6536 pea -$55b8(a5) */
    push_word(m, r, 0x0040u);                  /* 0x0B653A move.w #$40,-(a7) */
    push_word(m, r, 0x0047u);                  /* 0x0B653E move.w #$47,-(a7) */
    push_long(m, r, 0x0B6548u);                /* 0x0B6542 jsr 0x01754C */
    Bb_01754C(m, r);
    r->a[7] += 8u;                             /* 0x0B6548 lea $8(a7),a7 */
    push_word(m, r, 2u);                       /* 0x0B654C move.w #$2,-(a7) */
    /* 0x0B6550 dc.w $a010 -> task yield; the capture's post state is taken
     * here (0x0B6554 resumes on a later frame). */
    return 0;
}
