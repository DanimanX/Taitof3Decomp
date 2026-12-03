/* ROM 0x0BC2A6: select palette group 0x17 and initialize the falling enemy. */
#include "bb_auto.h"

/* ROM 0x01BC70: return a cached palette slot or zero when the cache is full. */
static int select_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], arg = r->a[7] + 4u;

    push_movem(m, r, 0x0107u);                         /* 0x01BC70 */
    int16_t group = (int16_t)rd16(m, arg);             /* 0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)group); /* 0x01BC78 */

    if (slot != 0u) {                                  /* 0x01BC7E */
        wr16(m, arg, slot);                            /* 0x01BCCA-0x01BCCE */
    } else {
        if ((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) /* 0x01BC80-0x01BC8A */
            return -1; /* 0x01BC8C (no capture reaches it yet, not counted): Line-A allocation. */
        wr16(m, arg, 0u);                              /* 0x01BCD0 */
    }
    r->a[7] += 20u;                                    /* 0x01BCD6-0x01BCDA */
    return 0;
}

int Bb_0BC2A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, r->d[0]);                          /* 0x0BC2A6 */
    push_long(m, r, 0x000BC2BAu);                      /* 0x0BC2A8 */
    push_word(m, r, 0x17u);                            /* 0x0BC2AC */
    push_long(m, r, 0x000BC2B6u);                      /* 0x0BC2B0 */
    if (select_palette(m, r) < 0)
        return -1;

    uint16_t slot = rd16(m, r->a[7]);                  /* 0x0BC2B6 bra; 0x0BC1BC move.w */
    r->d[0] = set_word(r->d[0], slot);
    r->a[7] += 6u;                                     /* 0x0BC1BE */
    if (slot == 0u) {                                  /* 0x0BC1C2-0x0BC1C4 */
        wr32(m, a6, 0u);                               /* 0x0BC1C6-0x0BC1C8 */
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)slot);              /* 0x0BC1CA */
        wr8(m, a6 + 0x5Eu, (uint8_t)slot);              /* 0x0BC1CE */
        push_long(m, r, 0x000BC1D6u);                  /* 0x0BC1D2 */
        if (Bb_0BC1DA(m, r) < 0)
            return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                         /* 0x0BC1D6 */
    r->a[7] += 8u;                                     /* 0x0BC1D6-0x0BC1D8 */
    return 0;
}
