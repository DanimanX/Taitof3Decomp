/* ROM 0x002F68: Convert 14 RGB555 words at A0 to 24-bit RGB longs at A1 using masks D3/D4/D5 */
#include "gl_auto.h"

int Gl_002F68(const f3mem_t *m, f3regs_t *r)
{
    uint16_t m_r = (uint16_t)r->d[3];
    uint16_t m_g = (uint16_t)r->d[4];
    uint16_t m_b = (uint16_t)r->d[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    unsigned i;

    for (i = 0; i < 14u; i++) {                   /* 0x002F68..0x00315E 14 unrolled entries */
        uint16_t w = rd16(m, a0);
        uint16_t r_idx, g_idx, b_idx;

        a0 += 2u;
        r_idx = (uint16_t)(w & m_r);
        r_idx = (uint16_t)((r_idx << 6) | (r_idx >> 10));
        g_idx = (uint16_t)((w & m_g) >> 5);
        b_idx = (uint16_t)(w & m_b);

        d0 = rd32(m, 0x0029A8u + (uint32_t)(int32_t)(int16_t)r_idx * 4u)
           + rd32(m, 0x002A28u + (uint32_t)(int32_t)(int16_t)g_idx * 4u)
           + rd32(m, 0x002AA8u + (uint32_t)(int32_t)(int16_t)b_idx * 4u);
        d1 = set_word(d1, g_idx);
        d2 = set_word(d2, b_idx);
        wr32(m, a1, d0);
        a1 += 4u;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                               /* 0x003160 rts */
    return 0;
}
