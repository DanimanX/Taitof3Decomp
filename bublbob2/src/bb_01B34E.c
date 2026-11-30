/* ROM 0x01B34E: enemy script step of object SP+4: when the frame timer +0x2E
 * runs out read the next (tile, time) pair at *(+0x2A): a negative tile sets
 * the flip (bit 4), tile bit 14 goes to bit 0, the time is halved (+1) in
 * state 7 (+0x4C); a (0, 0) pair marks the end (bit 7 of +2) and loops back
 * to the script start +0x26 (the only opcode, table 0x01B37C). Bit 1 of
 * byte 0 = bit 0 of +3 xor the flip. d0-d1/a0/a6 are saved and restored. */
#include "bb_auto.h"

int Bb_01B34E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, r->a[7] + 4u), a0, sp = r->a[7] - 16u;
    uint16_t t, d0;
    uint8_t b;

    wr32(m, sp, r->d[0]); wr32(m, sp + 4u, r->d[1]); /* 0x01B34E movem.l d0-d1/a0/a6,-(a7) */
    wr32(m, sp + 8u, r->a[0]); wr32(m, sp + 12u, r->a[6]);
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x80u)); /* 0x01B356 */
    t = rd16(m, a6 + 0x2Eu);
    wr16(m, a6 + 0x2Eu, (uint16_t)(t - 1u));   /* 0x01B35C subq.w #1 ; bcc */
    if (t == 0u) {
        a0 = rd32(m, a6 + 0x2Au);              /* 0x01B362 */
        d0 = rd16(m, a0); a0 += 2u;            /* 0x01B366 move.w (a0)+,d0 */
        if (d0 == 0u) {
            wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x80u)); /* 0x01B36A */
            d0 = rd16(m, a0); a0 += 2u;        /* 0x01B370 */
            if (rd32(m, 0x0001B37Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u) != 0x0001B380u) /* 0x01B372 jmp ([$1b37c,pc,d0.w*4]) */
                return -1;
            wr32(m, a6 + 0x26u, a0);           /* 0x01B380 */
            wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x01B384 */
            wr16(m, a6 + 0x2Eu, 0u);           /* 0x01B38A */
        } else {
            b = (uint8_t)(rd8(m, a6) & ~0x10u); /* 0x01B392 */
            if (d0 & 0x8000u) {                /* 0x01B396 */
                d0 = (uint16_t)-d0;
                b |= 0x10u;
            }
            b = (uint8_t)((b & ~0x01u) | ((d0 & 0x4000u) ? 1u : 0u)); /* 0x01B3A0 bfclr d0{17:1} ; sne ; bfins (a6){7:1} */
            d0 &= (uint16_t)~0x4000u;
            wr8(m, a6, b);
            wr16(m, a6 + 4u, d0);              /* 0x01B3AA */
            d0 = rd16(m, a0); a0 += 2u;        /* 0x01B3AE */
            if (rd16(m, a6 + 0x4Cu) == 7u)     /* 0x01B3B0 */
                d0 = (uint16_t)((d0 >> 1) + 1u); /* 0x01B3B8 */
            wr16(m, a6 + 0x2Eu, d0);           /* 0x01B3BE */
            wr32(m, a6 + 0x2Au, a0);           /* 0x01B3C2 */
        }
    }
    b = (uint8_t)(((rd8(m, a6 + 3u) & 1u) != 0u) ^ ((rd8(m, a6) & 0x10u) != 0u)); /* 0x01B3C6-0x01B3D4 */
    wr8(m, a6, (uint8_t)((rd8(m, a6) & ~0x02u) | (b << 1))); /* 0x01B3D6 bfins d0,(a6){6:1} */
    r->a[7] += 4u;                             /* 0x01B3DA movem.l (a7)+ ; rts */
    return 0;
}
