/* ROM 0x0BC000: advance the falling object and start its landing timer. */
#include "bb_auto.h"

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    /* Tests and constant sound-number comparisons at 0x0BC04A and 0x0BC0C4. */
    if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x21Cu) != 0u &&
        rd8(m, a5 - 0x326Bu) != 2u)
        return 0;
    wr16(m, a5 - 0x32B4u, sound);              /* 0x0BC06C / 0x0BC0E6 */
    push_word(m, r, sound);                   /* 0x0BC072 / 0x0BC0EC */
    push_long(m, r, ret);                     /* 0x0BC076 / 0x0BC0F0 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                            /* 0x0BC07C / 0x0BC0F6 */
    return 0;
}

int Bb_0BC000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr32(m, a6 + 0x68u, 0u - rd32(m, a6 + 0x68u)); /* 0x0BC000 */
    uint32_t speed = rd32(m, a6 + 0x6Cu) + 0x1000u; /* 0x0BC004 */
    wr32(m, a6 + 0x6Cu, speed);
    if ((int16_t)(speed >> 16) > 4) {           /* 0x0BC00C–0x0BC012 */
        wr16(m, a6 + 0x6Cu, 4u);              /* 0x0BC014 */
        speed = (speed & 0xFFFFu) | 0x40000u;
    }
    r->d[0] = speed;                          /* 0x0BC01A */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + speed); /* 0x0BC01E */
    if (!(rd8(m, a6 + 1u) & 1u)) {            /* 0x0BC022–0x0BC028 */
        r->a[7] += 4u;                        /* 0x0BC02A */
        return 0;
    }

    uint32_t counter = a5 - 0x7D60u;
    uint16_t value = rd16(m, counter);
    wr16(m, a5 + 0x6CB0u, value);              /* 0x0BC02C */
    wr16(m, counter, (uint16_t)(value + 2u));  /* 0x0BC032 */
    wr32(m, a6 + 0x26u, 0x0BB4E0u);          /* 0x0BC036 */
    wr32(m, a6 + 0x2Au, 0x0BB4E0u);          /* 0x0BC03E */
    wr16(m, a6 + 0x2Eu, 0u);                 /* 0x0BC046 */
    if (play_sound(m, r, 0x6Fu, 0x0BC07Cu) < 0)
        return -1;

    wr16(m, a6 + 0x64u, 0x1Du);              /* 0x0BC07E */
    wr32(m, r->a[4], 0x0BC08Au);              /* 0x0BC084 */
    /* 0x0BC08A–0x0BC09E: fall through to the timer's first tick.
     * The later timer ticks enter at 0x0BC08A directly. */
    wr16(m, a6 + 0x64u, 0x1Cu);
    r->a[7] += 4u;                            /* 0x0BC09E */
    return 0;
}
