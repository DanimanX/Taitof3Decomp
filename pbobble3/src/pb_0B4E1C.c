/* ROM 0x0B4E1C: integrate sub-pixel velocity components at A0+8/9 into position A0+0xC and A0+0xA/0xB into position A0+0xE (1/16 px fractional). */
#include "pb_auto.h"

static void step_axis(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                      uint32_t vel_off, uint32_t frac_off, uint32_t pos_off)
{
    uint8_t vel = rd8(m, a0 + vel_off);
    uint8_t frac = rd8(m, a0 + frac_off);
    uint16_t d0 = vel & 0x7Fu;
    uint16_t d1 = frac;

    if ((vel & 0x80u) == 0u) {
        d1 = (uint16_t)(d1 + d0);
        d0 = d1 & 0x0Fu;
        wr8(m, a0 + frac_off, (uint8_t)d0);
        d1 >>= 4;
        wr16(m, a0 + pos_off, (uint16_t)(rd16(m, a0 + pos_off) + d1));
    } else {
        d0 = (uint16_t)(d0 + d1);
        d1 = d0 & 0xFFu;
        d0 &= 0x0Fu;
        wr8(m, a0 + frac_off, (uint8_t)d0);
        d1 >>= 4;
        wr16(m, a0 + pos_off, (uint16_t)(rd16(m, a0 + pos_off) - d1));
    }
    r->d[0] = d0;
    r->d[1] = d1;
}

int Pb_0B4E1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    step_axis(m, r, a0, 0x08u, 0x09u, 0x0Cu);           /* 0x0B4E1C..0x0B4E68 */
    step_axis(m, r, a0, 0x0Au, 0x0Bu, 0x0Eu);           /* 0x0B4E6C..0x0B4EB8 */
    r->a[7] += 4u;                                      /* 0x0B4EBC rts */
    return 0;
}
