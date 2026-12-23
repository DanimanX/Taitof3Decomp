/* ROM 0x06FB04: clamp D7 to 3 and look up a word from a jump table, returning it in the high word of D0 */
#include "kk_auto.h"

int Kk_06FB04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d7 = r->d[7];
    uint32_t idx;

    /* 0x06FB04: move.w d7, d0 */
    d0 = set_word(d0, (uint16_t)d7);

    /* 0x06FB06: cmpi.w #$3, d0 */
    /* 0x06FB0A: bcs.b $6fb0e  (branch if d0 < 3 unsigned) */
    if ((uint16_t)d0 >= 3u) {
        /* 0x06FB0C: moveq #$3, d0 */
        d0 = 3u;
    }

    /* 0x06FB0E: move.w $6fafc(pc, d0.w), d0  — PC-relative indexed word load
     * PC = address of extension word = 0x06FB10
     * table base = 0x06FAFC, index = d0.w * 2 */
    idx = 0x06FAFCu + (uint16_t)d0 * 2u;
    d0 = set_word(d0, rd16(m, idx));

    /* 0x06FB12: swap d0 */
    d0 = (d0 << 16) | ((d0 >> 16) & 0xFFFFu);

    /* 0x06FB14: rts */
    r->d[0] = d0;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
