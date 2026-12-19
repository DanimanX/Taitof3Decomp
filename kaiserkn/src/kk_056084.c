/* ROM 0x056084: bit-manipulation on D0/D1: extract low 9 bits of D0, byte-swap
 * and toggle bit 1 of D1's low byte, then add D1 to D0. */
#include "kk_auto.h"

int Kk_056084(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x056084  move.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);

    /* 0x056086  andi.w #$1ff, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x01FFu);

    /* 0x05608A  andi.w #$fe00, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 0xFE00u);

    /* 0x05608E  ror.w #$8, d1 */
    {
        uint16_t w = (uint16_t)r->d[1];
        w = (w >> 8) | (w << 8);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
    }

    /* 0x056090  bchg.b #$1, d1 — toggle bit 1 of the low byte (bit 1 mod 32) */
    r->d[1] ^= (1u << 1);

    /* 0x056094  rol.w #$8, d1 */
    {
        uint16_t w = (uint16_t)r->d[1];
        w = (w << 8) | (w >> 8);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
    }

    /* 0x056096  add.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)(r->d[0] + r->d[1]));

    /* 0x056098  rts */
    r->a[7] += 4u;
    return 0;
}
