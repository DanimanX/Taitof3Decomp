/* ROM 0x0AC6B6: if flag A5+0x6CEF is set, clear it, set object A4's sprite
 * tile from 0x0AC70C using +0x22 - 0x13D, spawn a sparkle (0x134) via 0x0AFC24
 * at y + *(0x10), clear +0x25 bit 0, and switch state +0x24 to 7. */
#include "bb_auto.h"

int Bb_0AC6B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    if (rd8(m, a5 + 0x6CEFu) == 0u)            /* 0x0AC6B6 */
        goto out;
    wr8(m, a5 + 0x6CEFu, 0u);                  /* 0x0AC6BC */
    d0 = (uint16_t)(rd16(m, a4 + 0x22u) - 0x13Du); /* 0x0AC6C0-0x0AC6C4 */
    wr16(m, a4 + 4u, rd16(m, 0x000AC70Cu + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x0AC6C8 */
    d0 = (uint16_t)(rd16(m, a4 + 0x0Au) + rd16(m, 0x00000010u)); /* 0x0AC6D0-0x0AC6D4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, 0x0134u);                  /* 0x0AC6D8 */
    push_word(m, r, rd16(m, a4 + 6u));         /* 0x0AC6DC */
    push_word(m, r, d0);                       /* 0x0AC6E0 */
    push_long(m, r, 0x000AC6E8u);              /* 0x0AC6E2 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0AC6E8 lea 6(a7),a7 */
    if (!(r->sr & 1u)) {                       /* 0x0AC6EC bcs */
        uint32_t a3 = r->a[3];

        wr16(m, a3 + 0x2Cu, 2u);               /* 0x0AC6EE */
        wr16(m, a3 + 0x12u, rd16(m, a4 + 0x12u)); /* 0x0AC6F4 */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 4u)); /* 0x0AC6FA */
    }
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x01u)); /* 0x0AC6FE */
    wr8(m, a4 + 0x24u, 7u);                    /* 0x0AC704 */
out:
    r->a[7] += 4u;                             /* 0x0AC72E rts */
    return 0;
}
