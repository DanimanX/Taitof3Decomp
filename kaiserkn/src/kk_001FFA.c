/* ROM 0x001FFA: obfuscate the 16-bit word at A5-0x1E40 via XOR, subtract, and rotate */
#include "kk_auto.h"

int Kk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t addr = a5 - 0x1E40u;

    /* 0x001FFA: move.w -$1e40(a5), d0 */
    uint16_t d0 = rd16(m, addr);

    /* 0x001FFE: eori.w #$9630, d0 */
    d0 ^= 0x9630u;

    /* 0x002002: subi.w #$6553, d0 */
    d0 -= 0x6553u;

    /* 0x002006: rol.w #$2, d0 */
    d0 = (uint16_t)((d0 << 2) | (d0 >> 14));

    /* 0x002008: move.w d0, -$1e40(a5) */
    wr16(m, addr, d0);

    /* 0x00200C: rts */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] = sp + 4u;
    return 0;
}
