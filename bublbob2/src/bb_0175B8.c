/* ROM 0x0175B8: initialize each player's state word and reset active player objects. */
#include "bb_auto.h"

int Bb_0175B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0 = r->a[0]; /* 0x0175B8 */
    wr32(m, sp - 16u, d0);
    wr32(m, sp - 12u, d1);
    wr32(m, sp - 8u, d2);
    wr32(m, sp - 4u, a0);
    r->a[7] = sp - 16u;
    r->a[0] = a5 - 0x36B8u; /* 0x0175BC */
    r->d[1] = set_word(r->d[1], 1u); /* 0x0175C0 */
    r->d[2] = 0u; /* 0x0175C4 */

    do {
        uint32_t object = r->a[0], player = r->d[2];
        uint32_t state_word = a5 + 0x184u + player * 2u;
        if (rd8(m, a5 - 0x3280u + player) != 2u) { /* 0x0175C6-0x0175CE */
            uint16_t index = rd16(m, a5 - 0x7DDEu) == 0 ? 0xFFFFu : 0u; /* 0x0175D0-0x0175D6 */
            r->d[0] = set_word(r->d[0], index);
            wr16(m, state_word, rd16(m, 0x01761Au + (int16_t)index * 2)); /* 0x0175D8-0x0175E2 */
        } else {
            wr8(m, object + 3u, (rd8(m, object + 3u) & 0xFEu) | (player & 1u)); /* 0x0175E4 */
            wr16(m, state_word, 0u); /* 0x0175EA */
            wr16(m, object + 0x58u, 0u); /* 0x0175F2 */
            push_long(m, r, object); /* 0x0175F8 */
            push_word(m, r, 0u); /* 0x0175FA */
            push_long(m, r, 0x017604u); /* 0x0175FE */
            if (Bb_01BE54(m, r) != 0)
                return -1;
            r->a[7] += 6u; /* 0x017604 */
        }
        ++r->d[2]; /* 0x017608 */
        r->a[0] += 0x80u; /* 0x01760A */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u)); /* 0x01760E */
    } while ((uint16_t)r->d[1] != 0xFFFFu);

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->a[0] = a0; /* 0x017612 */
    r->a[7] = sp + 4u; /* 0x017616 */
    return 0;
}
