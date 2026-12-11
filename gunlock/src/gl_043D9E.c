/* ROM 0x043D9E: take a quarter off the two 32-bit deltas at A4+0x18/A4+0x1C
 * and seed the state timer A4+0x62 from the frame counter (A5-0x5CF0). */
#include "gl_auto.h"

int Gl_043D9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t w;

    d0 = rd32(m, a4 + 0x18u);                   /* 0x043D9E movem.l $18(a4),d0-d1 */
    d0 = (uint32_t)((int32_t)d0 >> 2);          /* 0x043DA4 asr.l #$2,d0 */
    d1 = (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) >> 2); /* 0x043DA6 asr.l #$2,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - d0); /* 0x043DA8 sub.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - d1); /* 0x043DAC sub.l d1,$1c(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)rd16(m, a5 - 0x5CF0u); /* 0x043DB0 move.w */
    w = (uint16_t)(0u - (uint16_t)r->d[0]);     /* 0x043DB4 neg.w d0 */
    w = (uint16_t)(w + 0x0028u);                /* 0x043DB6 addi.w #$28,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x62u, w);                     /* 0x043DBA move.w d0,$62(a4) */

    /* 0x043DBE: no rts here, the block falls through into the stage-3 boss
     * handler (a tail jump: the same return address stays on the stack). */
    return Gl_043DBE(m, r);
}
