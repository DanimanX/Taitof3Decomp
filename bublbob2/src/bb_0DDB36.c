/* ROM 0x0DDB36: move the boss until it reaches the 16-pixel window around (0xA0, 0x70). */
#include "bb_auto.h"

int Bb_0DDB36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    uint16_t distance = rd16(m, boss + 6u) - 0xA0u; /* 0x0DDB36–0x0DDB3A */
    if (distance & 0x8000u) /* 0x0DDB3E–0x0DDB40 */
        distance = -distance;
    if ((int16_t)distance <= 0x10) { /* 0x0DDB42–0x0DDB46 */
        distance = rd16(m, boss + 0xAu) - 0x70u; /* 0x0DDB48–0x0DDB4C */
        if (distance & 0x8000u) /* 0x0DDB50–0x0DDB52 */
            distance = -distance;
        if ((int16_t)distance <= 0x10) { /* 0x0DDB54–0x0DDB58 */
            r->d[0] = set_word(r->d[0], distance);
            wr8(m, boss + 0x70u, rd8(m, boss + 0x70u) + 1u); /* 0x0DDB5A */
            wr16(m, boss + 0x66u, 0x258u); /* 0x0DDB5E */
            r->a[7] += 4u; /* 0x0DDB64 */
            return 0;
        }
    }
    r->d[0] = rd32(m, boss + 0x68u); /* 0x0DDB66 */
    wr32(m, boss + 6u, rd32(m, boss + 6u) + r->d[0]); /* 0x0DDB6A */
    r->d[0] = rd32(m, boss + 0x6Cu); /* 0x0DDB6E */
    wr32(m, boss + 0xAu, rd32(m, boss + 0xAu) + r->d[0]); /* 0x0DDB72 */
    r->a[7] += 4u; /* 0x0DDB76 */
    return 0;
}
