/* ROM 0x05B32C: Spawn a sequence of type-0x12 objects, then free the parent slot. */
#include "gl_auto.h"

/* ROM 0x03A3B8: Allocate an object, alternating between forward and reverse scans. */
static void spawn_object(const f3mem_t *m, f3regs_t *r)
{
    uint32_t direction_addr = r->a[5] + 0x6209u;
    push_long(m, r, r->d[7]); /* 0x03A3B8 */
    uint8_t direction = (uint8_t)~rd8(m, direction_addr); /* 0x03A3BA */
    wr8(m, direction_addr, direction);

    /* 0x03A3BE..0x03A3D2 / 0x03A3DE..0x03A3F0: Search at most 48 slots. */
    int reverse = (direction & 0x80u) != 0u;
    uint32_t slot = reverse ? 0x418888u : 0x414208u;
    int32_t stride = reverse ? -0x180 : 0x180;
    unsigned remaining = 48u;
    while (remaining != 0u && rd16(m, slot) != 0u) {
        slot += (uint32_t)stride;
        --remaining;
    }

    if (remaining == 0u) {
        slot = 0u; /* 0x03A3D8 / 0x03A3F6 */
    } else {
        uint16_t type = (uint16_t)r->d[3];
        wr16(m, slot, type); /* 0x03A3FC */
        wr32(m, slot + 4u, rd32(m, 0x03904Cu + (uint32_t)((int16_t)type * 4))); /* 0x03A3FE */
        wr32(m, slot + 0x08u, r->d[0]); /* 0x03A406 */
        wr32(m, slot + 0x0Cu, r->d[1]);
        wr32(m, slot + 0x10u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]); /* 0x03A40C */
        wr32(m, slot + 0x3Cu, 0u); /* 0x03A410 */
        wr16(m, slot + 0x34u, 0u); /* 0x03A414 */
        wr16(m, slot + 0x3Au, 0u); /* 0x03A418 */
        wr16(m, slot + 0x24u, 0x7FFu); /* 0x03A41C */
        wr16(m, slot + 0x26u, 0x7FFu); /* 0x03A422 */
    }

    r->a[1] = slot;
    r->d[7] = rd32(m, r->a[7]); /* 0x03A3D6 / 0x03A3F4 / 0x03A428 */
    r->a[7] += 8u; /* 0x03A3DC / 0x03A3FA / 0x03A42C */
}

int Gl_05B32C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 8u); /* 0x05B32C */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], 0x12u); /* 0x05B332 */
    r->d[4] = (uint32_t)rd8(m, a4 + 0x41u) << 16; /* 0x05B336..0x05B33C */
    r->d[4] |= (uint32_t)rd8(m, a4 + 0x40u) << 8; /* 0x05B33E..0x05B342 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u); /* 0x05B344 */
    r->d[5] = (uint8_t)(rd8(m, a4 + 0x42u) - 1u); /* 0x05B348..0x05B34E */
    if (r->d[5] != 0xFFu) { /* 0x05B350..0x05B354 */
        do {
            push_long(m, r, 0x05B35Cu); /* 0x05B356 */
            spawn_object(m, r);
            uint8_t next = (uint8_t)((r->d[4] >> 16) + r->d[6]);
            r->d[4] = (r->d[4] & 0xFF00FFFFu) | ((uint32_t)next << 16); /* 0x05B35C..0x05B360 */
            r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u)); /* 0x05B362 */
        } while ((uint16_t)r->d[5] != 0xFFFFu);
    }
    wr16(m, a4, 0u); /* 0x05B366 */
    r->a[7] += 4u; /* 0x05B368 */
    return 0;
}
