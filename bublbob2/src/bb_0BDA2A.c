/* ROM 0x0BDA2A: enemy crouching before a jump (object A6, handler slot A4):
 * frozen and hidden from hits (bits 4/3 of +2), it blinks (bit 1 of byte 0)
 * every 16 frames (+0x68); after two blinks (+0x69) it jumps (0x0BD9E8),
 * else it stays in this state. */
#include "bb_auto.h"

int Bb_0BDA2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t t;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x18u)); /* 0x0BDA2A / 0x0BDA30 */
    t = (uint8_t)(rd8(m, a6 + 0x68u) - 1u);
    wr8(m, a6 + 0x68u, t);                     /* 0x0BDA36 subq.b #1 ; bpl */
    if (t & 0x80u) {
        wr8(m, a6 + 0x69u, (uint8_t)(rd8(m, a6 + 0x69u) + 1u)); /* 0x0BDA3C */
        wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x02u)); /* 0x0BDA40 bchg #1,(a6) */
        wr8(m, a6 + 0x68u, 0x10u);             /* 0x0BDA44 */
    }
    if (rd8(m, a6 + 0x69u) != 2u) {            /* 0x0BDA4A */
        wr32(m, r->a[4], 0x000BDA2Au);         /* 0x0BDA22 */
        r->a[7] += 4u;                         /* 0x0BDA28 rts */
        return 0;
    }
    wr8(m, a6 + 0x69u, 0u);                    /* 0x0BDA52 */
    wr8(m, a6 + 0x68u, 0x10u);                 /* 0x0BDA56 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x18u)); /* 0x0BDA5C / 0x0BDA62 */
    return Bb_0BD9E8_jump(m, r);               /* 0x0BDA68 bra 0x0BD9E8 */
}
