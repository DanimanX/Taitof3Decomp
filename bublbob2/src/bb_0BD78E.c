/* ROM 0x0BD78E: compare the enemy's height with its target player
 * (*(A6+0x7C)): same row: +0x6D = 2 and the turn/landing state cleared;
 * player above: +0x6D = 0; below: +0x6D = 1. The decision timer +0x60
 * reloads from +0x7A and toggles the jump state +0x67 when it runs out. */
#include "bb_auto.h"

int Bb_0BD78E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = rd32(m, a6 + 0x7Cu);
    uint16_t d0, t;

    r->a[0] = a0;                              /* 0x0BD78E */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) - rd16(m, a6 + 0x0Au)); /* 0x0BD792-0x0BD796 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {
        wr8(m, a6 + 0x6Au, 0u);                /* 0x0BD79C */
        wr8(m, a6 + 0x64u, 0u);                /* 0x0BD7A0 */
        wr8(m, a6 + 0x6Du, 2u);                /* 0x0BD7A4 */
    } else if (d0 & 0x8000u) {                 /* 0x0BD7AC tst.w ; bpl */
        wr8(m, a6 + 0x6Du, 0u);                /* 0x0BD7B0 */
    } else {
        wr8(m, a6 + 0x64u, 0u);                /* 0x0BD7B6 */
        wr8(m, a6 + 0x6Du, 1u);                /* 0x0BD7BA */
    }
    t = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);
    wr16(m, a6 + 0x60u, t);                    /* 0x0BD7C0 subq.w #1 ; bpl */
    if (t & 0x8000u) {
        uint16_t d1 = rd16(m, a6 + 0x7Au);     /* 0x0BD7C6 */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        wr16(m, a6 + 0x60u, d1);               /* 0x0BD7CA */
        wr8(m, a6 + 0x64u, 0u);                /* 0x0BD7CE */
        wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) ^ 1u)); /* 0x0BD7D2 bchg #0 */
    }
    r->a[7] += 4u;                             /* 0x0BD7D8 rts */
    return 0;
}
