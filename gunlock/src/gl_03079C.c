/* ROM 0x03079C: tally pending lock-on damage bonus from active laser slots (returns D1, Z flag) */
#include "gl_auto.h"

static uint16_t tally_slot_group(const f3mem_t *m, f3regs_t *r, uint8_t mask,
                                 uint32_t slot_base, uint16_t d1w)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = slot_base;
    uint16_t d0w = 0u;
    uint16_t d2w = 8u;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | mask;
    if (mask == 0u) {
        return d1w;
    }
    r->a[1] = a1;
    r->d[0] = 0u;
    r->d[2] = 8u;
    do {
        if ((r->d[3] & (1u << (d0w & 31u))) != 0u) {
            if (rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                d1w = (uint16_t)(d1w + 0x10u);
                r->d[1] = set_word(r->d[1], d1w);
            }
        }
        a1 += 0x1C0u;
        r->a[1] = a1;
        d0w = (uint16_t)(d0w + 1u);
        r->d[0] = set_word(r->d[0], d0w);
    } while (d0w < d2w);
    return d1w;
}

int Gl_03079C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d1w = 0u;

    r->d[1] = 0u;                                       /* 0x03079C moveq #$0, d1 */
    d1w = tally_slot_group(m, r, rd8(m, a0), a5 + 0x4648u, d1w);      /* 0x03079E..0x0307C4 */
    d1w = tally_slot_group(m, r, rd8(m, a0 + 2u), a5 + 0x5448u, d1w); /* 0x0307C6..0x0307EE */
    if (d1w == 0u) {                                    /* 0x0307F0 tst.w d1 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
    } else {
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | (((int16_t)d1w < 0) ? 0x0008u : 0u));
    }
    r->a[7] += 4u;                                      /* 0x0307F2 rts */
    return 0;
}
