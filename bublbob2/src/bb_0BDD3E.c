/* ROM 0x0BDD3E: velocity from a direction and a speed: for the angle word
 * SP+0xE (negated, index into the (sin, cos) longs at 0x0BE572 - 8*angle) and
 * the speed SP+0xC, SP+4 = speed*cos*4 and SP+8 =
 * speed*sin*4. d0-d3 are saved and restored. */
#include "bb_auto.h"

int Bb_0BDD3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t ang = (uint16_t)-rd16(m, sp + 0x0Eu); /* 0x0BDD42-0x0BDD4E */
    int32_t spd = (int32_t)(uint32_t)rd16(m, sp + 0x0Cu);
    uint32_t d2, d3;

    wr32(m, sp - 16u, r->d[0]); wr32(m, sp - 12u, r->d[1]); /* 0x0BDD3E movem.l d0-d3,-(a7) */
    wr32(m, sp - 8u, r->d[2]); wr32(m, sp - 4u, r->d[3]);
    d2 = rd32(m, 0x000BE572u + (uint32_t)(int32_t)(int16_t)ang * 8u); /* 0x0BDD50 */
    d3 = rd32(m, 0x000BE576u + (uint32_t)(int32_t)(int16_t)ang * 8u); /* 0x0BDD58 */
    d2 = (uint32_t)((int32_t)d2 * spd);        /* 0x0BDD60 muls.l d1,d2 */
    d3 = (uint32_t)((int32_t)d3 * spd);        /* 0x0BDD64 */
    d2 <<= 2; d3 <<= 2;                        /* 0x0BDD68-0x0BDD6A asl.l #2 */
    wr32(m, sp + 8u, d2);                      /* 0x0BDD6C */
    wr32(m, sp + 4u, d3);                      /* 0x0BDD70 */
    r->a[7] = sp + 4u;                         /* 0x0BDD74 movem.l (a7)+ ; rts */
    return 0;
}
