/* ROM 0x018EB0: move the player A6 towards its target position (16.16 x/y
 * from 0x01A9C0 + 8*(+0x7A)) by at most the step pair of the speed class
 * +0x64 (0x018F4A + 8*class: negative step at -4, positive at 0). */
#include "bb_auto.h"

static void axis(const f3mem_t *m, f3regs_t *r, uint32_t tgt, uint32_t pos)
{
    uint32_t a0 = r->a[0], d0, d1, step;
    uint8_t d2, d3;

    d0 = rd32(m, tgt) - rd32(m, pos);          /* move.l tgt,d0 ; sub.l pos,d0 ; beq */
    r->d[0] = d0;
    if (d0 == 0u)
        return;
    d2 = (d0 & 0x80000000u) ? 0xFFu : 0u;      /* smi d2 ; ext.w d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)d2;
    step = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 4u);
    d1 = d0 - step;                            /* move.l d0,d1 ; sub.l (a0,d2.w*4),d1 */
    r->d[1] = d1;
    d3 = (uint8_t)(((d1 & 0x80000000u) ? 0xFFu : 0u) ^ d2); /* smi d3 ; eor.b d2,d3 ; bne */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 == 0u)
        d0 = step;                             /* limit to the step */
    r->d[0] = d0;
    wr32(m, pos, rd32(m, pos) + d0);           /* add.l d0,pos */
}

int Bb_018EB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d7;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x64u); /* 0x018EB0 */
    r->a[0] = 0x00018F4Au + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x64u) * 8u; /* 0x018EB4 */
    d7 = rd16(m, a6 + 0x7Au);                  /* 0x018EBA */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    axis(m, r, 0x0001A9C0u + (uint32_t)(int32_t)(int16_t)d7 * 8u, a6 + 6u);    /* 0x018EBE-0x018EDE */
    axis(m, r, 0x0001A9C4u + (uint32_t)(int32_t)(int16_t)d7 * 8u, a6 + 0x0Au); /* 0x018EE2-0x018F02 */
    r->a[7] += 4u;                             /* 0x018F06 rts */
    return 0;
}
