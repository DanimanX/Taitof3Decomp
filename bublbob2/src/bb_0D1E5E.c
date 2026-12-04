/* ROM 0x0D1E5E: copy 4 words of a per-type parameter record
 * (table 0x0D201A + type*8) into the object at A0 (+6, +0xA, +0x26, +0x2A),
 * after a stray btst/bchg on the entry path (0x0D1E5E is entered 6 bytes
 * into the routine at 0x0D1E52). */
#include "bb_auto.h"

int Bb_0D1E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint32_t d0 = r->d[0];
    uint8_t b;
    int32_t idx = (int16_t)(uint16_t)d0;

    a0 -= 1u;                             /* 0x0D1E5E btst.b d2,-(a0) */
    b = rd8(m, a0);
    (void)b;
    {   /* 0x0D1E60 bchg.b d0,$24(a6,d0.w) */
        uint32_t ea = (uint32_t)(a6 + 0x24u + idx);
        uint8_t v = rd8(m, ea);
        uint8_t bit = (uint8_t)(1u << (d0 & 7u));
        wr8(m, ea, (uint8_t)(v ^ bit));
    }
    /* 0x0D1E66/0D1E70/0D1E7A/0D1E84: four word fields of the 8-byte record */
    wr16(m, a0 + 0x6u,  rd16(m, (uint32_t)(0x0D201A + idx * 8)));
    wr16(m, a0 + 0xAu,  rd16(m, (uint32_t)(0x0D201C + idx * 8)));
    wr16(m, a0 + 0x26u, rd16(m, (uint32_t)(0x0D201E + idx * 8)));
    wr16(m, a0 + 0x2Au, rd16(m, (uint32_t)(0x0D2020 + idx * 8)));
    r->a[0] = a0;
    r->a[7] += 4u;                        /* 0x0D1E8E rts */
    return 0;
}
