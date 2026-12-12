/* ROM 0x08729A: Toggle the spawn side and allocate a type 19 object in range. */
#include "gl_auto.h"
/* ROM 0x03A3B8: allocate an object from alternating ends of the slot pool. */
static int spawn_object(const f3mem_t *m, f3regs_t *r)
{
    uint32_t toggle = r->a[5] + 0x6209u;
    uint8_t direction = (uint8_t)~rd8(m, toggle);
    uint32_t slot = (direction & 0x80u) ? 0x418888u : 0x414208u;
    uint32_t step = (direction & 0x80u) ? -0x180u : 0x180u;

    /* 0x03A3B8 0x03A3BA 0x03A3BE */
    push_long(m, r, r->d[7]);
    wr8(m, toggle, direction);
    /* 0x03A3C0 0x03A3C6 0x03A3CA 0x03A3CC 0x03A3CE 0x03A3D2
     * 0x03A3DE 0x03A3E4 0x03A3E8 0x03A3EC 0x03A3EE 0x03A3F0 */
    for (unsigned i = 0; i < 48; ++i, slot += step) {
        if (rd16(m, slot))
            continue;
        /* 0x03A3FC 0x03A3FE 0x03A406 0x03A40C 0x03A410 0x03A414
         * 0x03A418 0x03A41C 0x03A422 0x03A428 0x03A42A 0x03A42C */
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x03904Cu + (int16_t)r->d[3] * 4));
        wr32(m, slot + 8u, r->d[0]);
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0);
        wr16(m, slot + 0x34u, 0);
        wr16(m, slot + 0x3Au, 0);
        wr16(m, slot + 0x24u, 0x7FFu);
        wr16(m, slot + 0x26u, 0x7FFu);
        r->a[1] = slot;
        r->a[7] += 8u;
        return 0;
    }
    /* 0x03A3D6 0x03A3D8 0x03A3DA 0x03A3DC
     * 0x03A3F4 0x03A3F6 0x03A3F8 0x03A3FA */
    r->a[1] = 0;
    r->a[7] += 8u;
    return 0;
}

int Gl_08729A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd32(m, a5 - 0x2964u) > 0x11C000u) { /* 0x08729A, 0x0872A2 */
        r->a[7] += 4u; /* 0x0872D4 */
        return 0;
    }
    /* 0x0872A4, 0x0872A8, 0x0872AA, 0x0872AC */
    r->d[0] = (uint32_t)(0x5000 + 16 * (int8_t)rd8(m, a5 - 0x7F0Au));
    uint32_t flag = r->a[4] + 0x41u;
    uint8_t side = (uint8_t)~rd8(m, flag);
    wr8(m, flag, side); /* 0x0872B2 */
    if (!side) r->d[0] = 0u - r->d[0]; /* 0x0872B6, 0x0872B8 */
    /* 0x0872BA, 0x0872BC, 0x0872C0, 0x0872C2, 0x0872C6, 0x0872C8 */
    r->d[4] = ((uint32_t)side << 16) | (uint16_t)(16u - rd16(m, a5 - 0x5CF0u));
    r->d[3] = 19u; /* 0x0872CC */
    return spawn_object(m, r); /* 0x0872CE */
}
