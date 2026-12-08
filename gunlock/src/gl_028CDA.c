/* ROM 0x028CDA: derive the camera/scroll deltas: store the three 32-bit
 * differences (X, Y, Z) into A5-0x2958/0x2954/0x2950, negate the Y delta into
 * A5-0x294C and store (Z >> 8) - 0x100 as a word at A5-0x295C. */
#include "gl_auto.h"

int Gl_028CDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    d0 = rd32(m, a5 - 0x2968u) - rd32(m, a5 - 0x2948u); /* 0x028CDA sub.l */
    wr32(m, a5 - 0x2958u, d0);                          /* 0x028CE2 */

    d0 = rd32(m, a5 - 0x2964u) - rd32(m, a5 - 0x2944u); /* 0x028CE6 sub.l */
    wr32(m, a5 - 0x2954u, d0);                          /* 0x028CEE */
    d0 = (uint32_t)(-(int32_t)d0);                      /* 0x028CF2 neg.l */
    wr32(m, a5 - 0x294Cu, d0);                          /* 0x028CF4 */

    d0 = rd32(m, a5 - 0x2960u) - rd32(m, a5 - 0x2940u); /* 0x028CF8 sub.l */
    wr32(m, a5 - 0x2950u, d0);                          /* 0x028D00 */

    d0 = rd32(m, a5 - 0x2960u);                         /* 0x028D04 move.l */
    d0 = (uint32_t)((int32_t)d0 >> 8);                  /* 0x028D08 asr.l #8 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 - 0x0100u);            /* 0x028D0A subi.w #$100 */
    wr16(m, a5 - 0x295Cu, (uint16_t)d0);                /* 0x028D0E move.w d0,-$295c(a5) */

    r->d[0] = d0;
    r->a[7] += 4u;                                      /* 0x028D12 rts */
    return 0;
}
