/* ROM 0x0444DE: build an 8-bit "blocked" mask from the sign bits of eight
 * object words at A4+0x00F2, 0x013A, 0x0182, 0x01B2, 0x01E2, 0x0212, 0x0092,
 * 0x00C2 (bit 0 first), store it at A4+0x6A and the XOR against the previous
 * mask at A4+0x6B. */
#include "gl_auto.h"

int Gl_0444DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    static const uint32_t off[8] = {
        0x0F2u, 0x13Au, 0x182u, 0x1B2u, 0x1E2u, 0x212u, 0x092u, 0x0C2u
    };
    int i;

    d0 = 0;                                        /* 0x0444DE moveq #0,D0 */
    for (i = 0; i < 8; i++) {                      /* 0x0444E0..0x04452C */
        if (rd16(m, a4 + off[i]) & 0x8000u)        /* tst.w / bpl */
            d0 |= 1u << i;                         /* bset.b #i,D0 */
    }
    d1 = rd8(m, a4 + 0x6Au);                       /* 0x044530 move.b $6a(a4),D1 */
    wr8(m, a4 + 0x6Au, (uint8_t)d0);               /* 0x044534 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 ^ d1);  /* 0x044538 eor.b D1,D0 */
    wr8(m, a4 + 0x6Bu, (uint8_t)d0);               /* 0x04453A */
    r->d[0] = d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;

    r->a[7] += 4u;                                 /* 0x04453E rts */
    return 0;
}
