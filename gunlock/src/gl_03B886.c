/* ROM 0x03B886: per-frame smoothing of the A4 block: delta[0x18] -= delta[0x18]>>5, delta[0x1C] += (mem[0x4056B4]-delta[0x1C])>>4, delta[0x20] += (-mem[0x4056B0]-delta[0x20])>>4, each new delta added to accumulator 0x08/0x0C/0x10. */
#include "gl_auto.h"

int Gl_03B886(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    /* 0x03B886 move.l $18(a4),d1 */
    d1 = rd32(m, a4 + 0x18u);
    /* 0x03B88A move.l d1,d0 */
    d0 = d1;
    /* 0x03B88C asr.l #$5,d0  (arithmetic, d0 = d1/32 floored) */
    d0 = (uint32_t)((int32_t)d0 >> 5);
    /* 0x03B88E sub.l d0,d1 */
    d1 -= d0;
    /* 0x03B890 move.l d1,$18(a4) */
    wr32(m, a4 + 0x18u, d1);
    /* 0x03B894 add.l d1,$8(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);

    /* 0x03B898 move.l -$294c(a5),d0   (A5-0x294C = 0x4056B4) */
    d0 = rd32(m, a5 - 0x294Cu);
    /* 0x03B89C move.l $1c(a4),d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    /* 0x03B8A0 sub.l d1,d0 */
    d0 -= d1;
    /* 0x03B8A2 asr.l #$4,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 4);
    /* 0x03B8A4 add.l d0,d1 */
    d1 += d0;
    /* 0x03B8A6 move.l d1,$1c(a4) */
    wr32(m, a4 + 0x1Cu, d1);
    /* 0x03B8AA add.l d1,$c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);

    /* 0x03B8AE move.l -$2950(a5),d0   (A5-0x2950 = 0x4056B0) */
    d0 = rd32(m, a5 - 0x2950u);
    /* 0x03B8B2 neg.l d0 */
    d0 = (uint32_t)(-(int32_t)d0);
    /* 0x03B8B4 move.l $20(a4),d1 */
    d1 = rd32(m, a4 + 0x20u);
    /* 0x03B8B8 sub.l d1,d0 */
    d0 -= d1;
    /* 0x03B8BA asr.l #$4,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 4);
    /* 0x03B8BC add.l d0,d1 */
    d1 += d0;
    /* 0x03B8BE move.l d1,$20(a4) */
    wr32(m, a4 + 0x20u, d1);
    /* 0x03B8C2 add.l d1,$10(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d1);

    /* 0x03B8C6 rts: only D0/D1 change, SP just pops the caller's PC */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
