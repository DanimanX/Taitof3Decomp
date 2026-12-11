/* ROM 0x0A3DFE: unpack 16-bit palette word D0.w into 5-bit R/G/B and LSB at A5+0x6942..0x6948. */
#include "gl_auto.h"

int Gl_0A3DFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t src = (uint16_t)r->d[0];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (src & 0xF008u); /* 0x0A3DFE..0x0A3E04 */
    uint32_t d1 = (r->d[1] & 0xFFFF0000u) | (src & 0x0F04u); /* 0x0A3DFE, 0x0A3E08 */
    uint32_t d2 = (r->d[2] & 0xFFFF0000u) | (src & 0x00F2u); /* 0x0A3E00, 0x0A3E0C */
    uint32_t d3 = (r->d[3] & 0xFFFF0000u) | (src & 0x0001u); /* 0x0A3E02, 0x0A3E10 */
    uint16_t w0, w1, w2;

    if ((d0 & (1u << 3)) != 0u) {                          /* 0x0A3E14..0x0A3E1A bclr #3,d0; bset #11,d0 */
        d0 &= ~(1u << 3);
        d0 |= (1u << 11);
    }
    if ((d1 & (1u << 2)) != 0u) {                          /* 0x0A3E1E..0x0A3E24 bclr #2,d1; bset #7,d1 */
        d1 &= ~(1u << 2);
        d1 |= (1u << 7);
    }
    if ((d2 & (1u << 1)) != 0u) {                          /* 0x0A3E28..0x0A3E2E bclr #1,d2; bset #3,d2 */
        d2 &= ~(1u << 1);
        d2 |= (1u << 3);
    }

    w0 = (uint16_t)(((d0 & 0xFFFFu) << 5) | ((d0 & 0xFFFFu) >> 11)); /* 0x0A3E32 rol.w #5,d0 */
    w1 = (uint16_t)((d1 & 0xFFFFu) >> 7);                  /* 0x0A3E34 lsr.w #7,d1 */
    w2 = (uint16_t)((d2 & 0xFFFFu) >> 3);                  /* 0x0A3E36 lsr.w #3,d2 */

    r->d[0] = set_word(d0, w0);
    r->d[1] = set_word(d1, w1);
    r->d[2] = set_word(d2, w2);
    r->d[3] = d3;

    wr16(m, a5 + 0x6942u, w0);                            /* 0x0A3E38 */
    wr16(m, a5 + 0x6944u, w1);                            /* 0x0A3E3C */
    wr16(m, a5 + 0x6946u, w2);                            /* 0x0A3E40 */
    wr16(m, a5 + 0x6948u, (uint16_t)d3);                  /* 0x0A3E44 */

    r->a[7] += 4u;                                         /* 0x0A3E48 rts */
    return 0;
}
