/* ROM 0x0DD732: move horizontally until the attack timer expires. 
 * Fixed: restore the bsr $dd368 return address on the stack (0x0DD736).
 */
#include "bb_auto.h"

/* ROM 0x0DD368: move horizontally and turn on contact with the corresponding wall. */
static void move_horizontal(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    uint8_t facing = rd8(m, boss + 3u);
    uint8_t walls = rd8(m, boss + 1u);

    if (rd8(m, boss + 0x62u) == 0u) { /* 0x0DD368–0x0DD36C */
        wr32(m, boss + 6u, rd32(m, boss + 6u) + r->d[5]); /* 0x0DD36E */
        wr8(m, boss + 3u, facing & ~1u); /* 0x0DD372 */
        if (walls & 4u) { /* 0x0DD378–0x0DD37E */
            wr8(m, boss + 0x62u, 1u); /* 0x0DD380 */
            wr8(m, boss + 3u, facing | 1u); /* 0x0DD386 */
        }
    } else { /* 0x0DD38E */
        wr32(m, boss + 6u, rd32(m, boss + 6u) - r->d[5]); /* 0x0DD38E */
        wr8(m, boss + 3u, facing | 1u); /* 0x0DD392 */
        if (walls & 8u) { /* 0x0DD398–0x0DD39E */
            wr8(m, boss + 0x62u, 0u); /* 0x0DD3A0 */
            wr8(m, boss + 3u, facing & ~1u); /* 0x0DD3A4 */
        }
    }
    r->a[7] += 4u; /* 0x0DD3AA rts */
}

int Bb_0DD732(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    push_long(m, r, 0x0DD736u); /* 0x0DD732 bsr.w $dd368 */
    move_horizontal(m, r);
    uint16_t timer = rd16(m, boss + 0x64u) - 1u; /* 0x0DD736 */
    wr16(m, boss + 0x64u, timer);
    if (timer & 0x8000u) { /* 0x0DD73A */
        uint16_t duration = rd16(m, boss + 0x78u) >> 3; /* 0x0DD73C–0x0DD740 */
        r->d[0] = set_word(r->d[0], duration);
        wr16(m, boss + 0x64u, duration); /* 0x0DD742 */
        wr8(m, boss + 0x76u, rd8(m, boss + 0x76u) | 0x40u); /* 0x0DD746 */
        wr8(m, boss + 0x74u, 0u); /* 0x0DD74C */
    }
    r->a[7] += 4u; /* 0x0DD750 */
    return 0;
}

