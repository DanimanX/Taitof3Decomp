/* ROM 0x01C710: second half of Bb_01C6F2, entered right after its Line-A
 * 0xA038. D0 is the text RAM cell returned by the service: clear D1+1 words
 * from it, then restore d0-d1/a0 from the frame the caller pushed. */
#include "bb_auto.h"

int Bb_01C710(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0;
    uint16_t d1;

    r->a[7] = sp + 4u;                         /* 0x01C710 adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x01C714 movea.l d0,a0 */
    d1 = (uint16_t)r->d[1];
    for (;;) {
        wr16(m, a0, 0u);                       /* 0x01C716 move.w #$0,(a0)+ */
        a0 += 2u;
        d1 = (uint16_t)(d1 - 1u);              /* 0x01C71A dbra d1,$1c716 */
        if (d1 == 0xFFFFu)
            break;
    }
    r->d[0] = rd32(m, sp + 4u);                /* 0x01C71E movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;                        /* 0x01C722 rts (capture exits here) */
    return 0;
}
