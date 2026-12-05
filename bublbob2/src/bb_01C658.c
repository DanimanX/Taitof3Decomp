/* ROM 0x01C658: tail of the 0xA038 caller at 0x01C63A — A0 = the returned
 * text cell (D0), then 0xE0 cells (D1 = 0xDF) are rewritten with the low byte
 * of each cell's word kept and the attribute 0xA200 OR'd in. */
#include "bb_auto.h"

int Bb_01C658(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;

    r->a[7] += 4u;                                        /* 0x01C658 adda.w #$4,a7 */
    r->a[0] = r->d[0];                                    /* 0x01C65C movea.l d0,a0 */
    d1w = (uint16_t)r->d[1];
    for (;;) {
        uint16_t w = rd16(m, r->a[0]);                    /* 0x01C65E move.w (a0),d0 */
        w = (uint16_t)(w & 0x00FFu);                      /* 0x01C660 andi.w #$ff,d0 */
        w = (uint16_t)(w | 0xA200u);                      /* 0x01C664 ori.w #$a200,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        wr16(m, r->a[0], w);                              /* 0x01C668 move.w d0,(a0)+ */
        r->a[0] += 2u;
        d1w = (uint16_t)(d1w - 1u);
        if (d1w == 0xFFFFu)                               /* 0x01C66A dbra d1 */
            break;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    /* 0x01C66E movem.l (a7)+,d0-d1/a0: the three words come from the caller's
     * frame, which the injected entry never pushed. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0x01C672 rts: the capture's post state is taken at this instruction. */
    return 0;
}
