/* ROM 0x0B946E: install the next boss state and begin its upward motion. */
#include "bb_auto.h"

/* ROM 0x0D1788: update the boss health display. */
static int update_health(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t display = a5 + 0x6F0Eu;
    uint8_t state = rd8(m, display);                     /* 0x0D1790-0x0D1796 */

    if (state == 0u) {                                  /* 0x0D17D4 */
        uint8_t ticks = (uint8_t)(rd8(m, display + 1u) - 1u);
        wr8(m, display + 1u, ticks);
        if (ticks & 0x80u) {                            /* 0x0D17D8 */
            uint8_t count = rd8(m, display + 8u);
            unsigned shift = rd8(m, a5 + 0x6F1Au) & 63u; /* 0x0D17B0-0x0D17B8 */
            uint16_t shown = shift < 16u ? (uint16_t)((uint32_t)count << shift) : 0u;
            uint32_t dest = rd32(m, display + 2u);
            uint8_t half = rd8(m, display + 6u);

            wr8(m, display + 1u, 8u);                   /* 0x0D17DC */
            if ((int16_t)shown >= (int16_t)rd16(m, display - 2u)) { /* 0x0D17E2-0x0D17F2 */
                if (half == 0u)
                    wr32(m, display + 2u, dest - 4u);   /* 0x0D17F4-0x0D17FA */
                wr8(m, display, 1u);                   /* 0x0D1802 */
            } else {
                push_movem(m, r, 0x1F3Fu);             /* 0x0D1788 */
                push_long(m, r, 0x0D179Eu);             /* 0x0D1796 */
                push_long(m, r, half ? 0x084C1Eu : 0x084C22u); /* 0x0D1812-0x0D1818 / 0x0D183A-0x0D1840 */
                push_word(m, r, 0x56u);                 /* 0x0D181A / 0x0D1842 */
                push_long(m, r, dest);                  /* 0x0D181E / 0x0D1846 */
                push_long(m, r, half ? 0x0D184Eu : 0x0D1826u);
                Bb_01B434_copy(m, r);                  /* 0x0D1820 / 0x0D1848 */
                wr8(m, display + 6u, half ^ 1u);        /* 0x0D182A / 0x0D1852 */
                wr8(m, display + 8u, (uint8_t)(count + 1u)); /* 0x0D1830 / 0x0D1858 */
                if (half)
                    wr32(m, display + 2u, dest + 4u);    /* 0x0D185C */
            }
        }
    } else if (state == 2u) {
        wr8(m, display + 6u, 0u);                       /* 0x0D18D6 */
    } else {
        return -1;                                     /* 0x0D1866 (no capture reaches it yet, not counted) */
    }
    r->a[7] = sp + 4u;                                  /* 0x0D179E-0x0D17A2 */
    return 0;
}

/* ROM 0x0B9486: update targeting, the health display and the hit flash. */
static int boss_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x0B948Cu);                         /* 0x0B9486 */
    if (Bb_0B08D0(m, r) < 0)
        return -1;
    push_long(m, r, 0x0B9492u);                         /* 0x0B948C */
    if (update_health(m, r) < 0)
        return -1;

    int16_t flash = (int16_t)rd16(m, a6 + 0x66u);        /* 0x0B9492-0x0B9498 */
    if (flash > 0) {
        wr8(m, a6 + 0xEu, 0xB2u);                       /* 0x0B949A */
        wr16(m, a6 + 0x66u, (uint16_t)(flash - 1));      /* 0x0B94A0 */
    } else if (flash == 0) {
        wr8(m, a6 + 0xEu, rd8(m, a5 + 0x6E3Bu));        /* 0x0B94A6 */
    }
    uint8_t flags = rd8(m, a6 + 3u);
    wr8(m, a6 + 3u, flags & ~0x10u);                     /* 0x0B94AC */
    if (flags & 0x10u)
        return -1;                                     /* 0x0B94B6 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                      /* 0x0B94B4 */
    return 0;
}

int Bb_0B946E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t y, vy;

    wr32(m, a5 + 0x6E24u, 0x0B9478u);                   /* 0x0B946E */

    /* ROM 0x0B9404: initialize the launch animation and execute its first tick. */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);            /* 0x0B9404 via 0x0B9476 */
    wr32(m, a6 + 0x26u, 0x0B8A24u);                     /* 0x0B940A */
    wr32(m, a6 + 0x2Au, 0x0B8A24u);                     /* 0x0B9412 */
    wr16(m, a6 + 0x2Eu, 0u);                            /* 0x0B941A */
    wr16(m, a6 + 0x68u, rd16(m, a6 + 0xAu));             /* 0x0B941E */
    wr32(m, a6 + 0x6Cu, 0xFFFE0000u);                   /* 0x0B9424 */
    wr32(m, r->a[4], 0x0B9432u);                        /* 0x0B942C */
    push_long(m, r, 0x0B9436u);                         /* 0x0B9432 */
    if (boss_tick(m, r) < 0)
        return -1;

    vy = rd32(m, a6 + 0x6Cu) + 0x1000u;                 /* 0x0B9436 */
    wr32(m, a6 + 0x6Cu, vy);
    if ((int16_t)(vy >> 16) > 4) {                      /* 0x0B943E-0x0B9444 */
        vy = (vy & 0xFFFFu) | 0x00040000u;
        wr16(m, a6 + 0x6Cu, 4u);                        /* 0x0B9446 */
    }
    r->d[0] = vy;                                       /* 0x0B944C */
    y = rd32(m, a6 + 0xAu) + vy;
    wr32(m, a6 + 0xAu, y);                              /* 0x0B9450 */
    r->d[0] = set_word(r->d[0], (uint16_t)(y >> 16));   /* 0x0B9454 */
    if ((int16_t)(y >> 16) > (int16_t)rd16(m, a6 + 0x68u))
        return -1;                                     /* 0x0B924A (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                      /* 0x0B9460 */
    return 0;
}
