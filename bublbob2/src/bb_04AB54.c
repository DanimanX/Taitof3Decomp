/* ROM 0x04AB54: fill 0x38 words of (phase << 6) from the raster line-scroll
 * slot at A5+0x2288 into the buffer at A4+0x12 and advance the 32-bit phase
 * accumulator at A4+0x0E by 0x2000. */
#include "bb_auto.h"

int Bb_04AB54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = a5 + 0x2288u;
    uint16_t d0, d7;

    r->a[4] = a4;                              /* 0x04AB54 lea $2288(a5),a4 */
    d0 = (uint16_t)(rd16(m, a4 + 0x0Eu) << 6); /* 0x04AB58-0x04AB5C */
    r->d[0] = set_word(r->d[0], d0);
    wr32(m, a4 + 0x0Eu, rd32(m, a4 + 0x0Eu) + 0x2000u); /* 0x04AB5E addi.l #$2000,$e(a4) */
    d7 = 0x0037u;                              /* 0x04AB66 move.w #$37,d7 */
    r->a[0] = rd32(m, a4 + 0x12u);             /* 0x04AB6A movea.l $12(a4),a0 */
    for (;;) {                                 /* 0x04AB6E move.w d0,(a0)+ ; dbra d7 */
        wr16(m, r->a[0], d0);
        r->a[0] += 2u;
        if (d7 == 0u)
            break;
        d7--;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;                             /* 0x04AB74 rts */
    return 0;
}
