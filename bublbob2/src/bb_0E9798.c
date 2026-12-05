/* ROM 0x0E9798: resume point of the task-slot scan of 0x0E9784, taken when the
 * Line-A 0xA042 request at 0x0E9794 (release task slot D2) returns: pop its
 * word argument, advance the slot index (D2.b) and the slot pointer (A0 += 16),
 * and repeat while DBRA D1 has iterations left (the loop body at 0x0E978C
 * belongs to 0x0E9784). When the counter runs out it restores D1/D2 from the
 * stack and returns.
 *
 * Capture note: the entry is a mid-loop label, so the movem.l (a7)+,d1-d2 at
 * 0x0E97A4 pops whatever 0x0E9784 had saved at the caller's frame; the pairs
 * are taken from 0x0E9798 to the rts at 0x0E97A8 (the injected call has no
 * saved frame there). The DBRA `taken` side (loop back to 0x0E978C, inside
 * 0x0E9784) is not covered by any capture yet, so it returns -1. */
#include "bb_auto.h"

int Bb_0E9798(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;

    r->a[7] += 2u;                             /* 0x0E9798 addq.l #$2,a7 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u)          /* 0x0E979A addq.b #$1,d2 */
            | (((r->d[2] & 0xFFu) + 1u) & 0xFFu);
    r->a[0] += 0x10u;                          /* 0x0E979C adda.w #$10,a0 */
    d1w = (uint16_t)(r->d[1] - 1u);            /* 0x0E97A0 dbra d1,$e978c */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if (d1w != 0xFFFFu)
        return -1;                             /* 0x0E978C-0x0E97A0 (body of 0x0E9784), not captured */
    r->d[1] = rd32(m, r->a[7] + 0u);           /* 0x0E97A4 movem.l (a7)+,d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x0E97A8 rts: the capture's post state is taken at the rts itself, so the
     * return-address pop is not part of the pair. */
    return 0;
}
