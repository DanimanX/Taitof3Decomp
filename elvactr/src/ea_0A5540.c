/* ROM 0x0A5540: start the 0x12E3F2 task in kernel slot 4 (TRAP #1, the task
 * creator at 0x001420) and then wait for that task to release the slot. The
 * long #4 and the entry PC 0x12E3F2 are pushed as the trap's arg2/arg1.
 *
 * The capture (elvactr/work/recipes/0A5540.env) is an ABORT pair from this
 * entry to 0x0A5550, the point right after the TRAP #1 returns: it holds the
 * creator's Work-RAM writes (slot 4 set in the A5-0x7D0C mask, 0xFFFF in the
 * A5-0x7C80 slot word, the start frame built down from 0x41A244) and D0 = 4.
 * The rest of the routine runs only after the slot clears (a later frame), so
 * it is outside this pair: the poll at 0x0A5550 (btst #4 of A5-0x7D0C), then
 * 0x0C58/0x0A55B6/0x006814/0x132724/0x006D96 and the TRAP #5/#4 yields. */
#include "ea_auto.h"

int Ea_0A5540(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A5540 move.l #$4,-(a7) ; 0x0A5546 pea.l $12e3f2.l */
    push_long(m, r, 0x00000004u);                  /* arg2 = requested slot */
    push_long(m, r, 0x0012E3F2u);                  /* arg1 = new task entry PC */

    /* 0x0A554C trap #1: the CPU pushes a format-0 frame (8 bytes) and enters
     * 0x001420 with the args above it: sp+0x08 = arg1, sp+0x0C = arg2,
     * sp+0x10 = the long at the caller's SP. 0x001420 pops its own registers,
     * does the rte, so it leaves a[7] = frame+8 and D0 = the slot (or 0). */
    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x0084u);                /* format 0, vector offset 0x84 */
    wr16(m, r->a[7] + 2u, 0x2000u);                /* SR (supervisor) */
    wr32(m, r->a[7] + 4u, 0x000A554Eu);            /* return PC after the trap */
    (void)Ea_001420(m, r);

    /* 0x0A554E addq.l #$8,a7: drop the two argument longs. */
    r->a[7] += 8u;

    /* 0x0A5550 trap #5: the ABORT capture stops at this PC, before the routine
     * polls bit 4 of A5-0x7D0C and yields until the created task clears it. */
    return 0;
}
