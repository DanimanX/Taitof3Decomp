/* ROM 0x01C744: tail of the 0xA038 caller at 0x01C724 — A0 = the returned text
 * cell (D0); the list at A1 is (count, value) word pairs — `count` copies of
 * `value` are written to consecutive cells — terminated by a 0 count word. */
#include "bb_auto.h"

int Bb_01C744(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w;

    r->a[7] += 4u;                                        /* 0x01C744 adda.w #$4,a7 */
    r->a[0] = r->d[0];                                    /* 0x01C748 movea.l d0,a0 */
    for (;;) {
        uint16_t d1w = rd16(m, r->a[1]);                  /* 0x01C74A move.w (a1)+,d1 */
        r->a[1] += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w == 0u)                                    /* 0x01C74C beq */
            break;
        d1w = (uint16_t)(d1w - 1u);                       /* 0x01C74E subq.w #1,d1 */
        d2w = rd16(m, r->a[1]);                           /* 0x01C750 move.w (a1)+,d2 */
        r->a[1] += 2u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        for (;;) {                                        /* d2 is loaded once, the loop only stores */
            wr16(m, r->a[0], d2w);                        /* 0x01C752 move.w d2,(a0)+ */
            r->a[0] += 2u;
            d1w = (uint16_t)(d1w - 1u);
            if (d1w == 0xFFFFu)                           /* 0x01C754 dbra d1,$1c752 */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    }
    /* 0x01C75A movem.l (a7)+,d0-d2/a0-a1: five longs from the caller's frame,
     * which the injected entry never pushed. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0x01C75E rts: the capture's post state is taken at this instruction. */
    return 0;
}
