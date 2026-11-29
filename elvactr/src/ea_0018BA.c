/* ROM 0x0018BA: kernel/IRQ entry stub -- record the current stack pointer in
 * the supervisor-stack slot at A5-0x7D54, publish that slot at A5-0x7D08,
 * drop the interrupt mask, call 0x001044 (which calls 0x001338) and loop
 * forever, so the stub is re-entered on every interrupt:
 *
 *   0018BA  lea.l -$7D54(a5),a6
 *   0018BE  move.l a7,(a6)              ; save SP in the slot
 *   0018C0  move.l a6,-$7D08(a5)        ; publish the slot
 *   0018C4  andi.w #$F0FF,sr            ; SR only
 *   0018C8  jsr $1044.l
 *   0018CE  bra.b $18C8                 ; repeat
 *
 * Captured from the jsr to the bra (F3_EXIT=0018CE F3_INJECT_ABORT=1), so the
 * routine's effect is the two slot writes plus 0x001044's D0/memory. */
#include "ea_auto.h"

int Ea_0018BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[6] = a5 - 0x7D54u;                         /* 0x0018BA lea.l */
    wr32(m, r->a[6], r->a[7]);                      /* 0x0018BE move.l a7,(a6) */
    wr32(m, a5 - 0x7D08u, r->a[6]);                 /* 0x0018C0 */
    /* 0x0018C4 andi.w #$F0FF,sr: status register only */

    push_long(m, r, 0x0018CEu);                     /* 0x0018C8 jsr $1044.l */
    Ea_001044(m, r);                                /* 0x0018CE bra.b $18C8 */

    return 0;                                       /* never returns in ROM */
}
