/* ROM 0x08DCF2: Update lock-on hitboxes for the body and articulated components. */
#include "gl_auto.h"

/* ROM 0x03043A: Dispatch a hitbox update or clear its state. */
static int update_hitbox(const f3mem_t *m, f3regs_t *r, uint32_t return_pc)
{
    push_long(m, r, return_pc);
    if ((int8_t)rd8(m, r->a[5] + 0x45ECu) < 0) /* 0x03043A / 0x03043E */
        return Gl_030884(m, r); /* 0x030440 jmp */
    return Gl_030446(m, r); /* 0x030446 fallthrough */
}

/* Preserve the upper bytes of D1 and the scan's final register values. */
static int update_locked_slots(const f3mem_t *m, f3regs_t *r, uint32_t return_pc)
{
    uint32_t d1_high = r->d[1] & 0xFFFFFF00u;
    uint8_t first = rd8(m, r->a[0]), second = rd8(m, r->a[0] + 2u);
    push_long(m, r, return_pc);
    int status = Gl_0306E6(m, r);
    if (status != 0)
        return status;

    r->d[1] = d1_high | second; /* 0x03070E move.b */
    if (first != 0 || second != 0) {
        r->d[0] = 8u; /* 0x0306F4 / 0x03071A */
        r->d[4] = 8u; /* 0x030708 / 0x03072E */
        r->a[1] = r->a[5] + (second != 0 ? 0x6200u : 0x5400u); /* 0x030704 / 0x03072A */
    }
    return 0;
}

/* Swap the health word to the high half of D2, then select hitbox size 3. */
static void set_hitbox_size(const f3mem_t *m, f3regs_t *r, uint32_t obj, uint16_t health)
{
    r->d[2] = ((uint32_t)health << 16) | 3u;
    r->d[3] = set_word(r->d[3], 3u);
    r->d[4] = set_word(r->d[4], rd16(m, obj + 0x44u));
}

int Gl_08DCF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t health = rd16(m, obj + 0x1B8u); /* 0x08DCF2 / 0x08DCF6 */
    if ((int16_t)health >= 0) {
        /* 0x08DCF8–0x08DD42: central component. */
        uint16_t height = rd16(m, obj + 0x1EEu);
        int32_t scale = (int16_t)rd16(m, obj + 0x236u);
        int32_t y = ((int16_t)(height - 0x50u) * scale) >> 8;
        r->a[0] = obj + 0x120u;
        r->d[0] = set_word(r->d[0], rd16(m, obj + 0x24u));
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, obj + 0x26u) + y));
        set_hitbox_size(m, r, obj, health);
        r->d[5] = rd32(m, obj + 8u);
        r->d[6] = rd32(m, obj + 0xCu) + (uint32_t)((int16_t)height * 256) - 0x6400u;
        r->d[7] = rd32(m, obj + 0x10u);
        if (update_hitbox(m, r, 0x08DD48u) != 0)
            return -1;
    }

    int16_t state = (int16_t)rd16(m, obj + 0x22Eu); /* 0x08DD48 / 0x08DD4E */
    if (state >= 5) {
        /* 0x08DD50–0x08DD8E: body hitbox. */
        int32_t scale = (int16_t)rd16(m, obj + 0x236u);
        r->a[0] = obj + 0x3Cu;
        r->d[0] = set_word(r->d[0], rd16(m, obj + 0x24u));
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, obj + 0x26u) + ((16 * scale) >> 8)));
        set_hitbox_size(m, r, obj, rd16(m, obj + 0x36u));
        r->d[5] = rd32(m, obj + 8u);
        r->d[6] = rd32(m, obj + 0xCu) + 0x1400u;
        r->d[7] = rd32(m, obj + 0x10u);
        if (update_hitbox(m, r, 0x08DD94u) != 0)
            return -1;
    }

    static const uint32_t side_returns[2][2][2] = {
        {{0x08DDF0u, 0x08DE4Cu}, {0x08DE92u, 0x08DED0u}},
        {{0x08DF2Cu, 0x08DF88u}, {0x08DFCEu, 0x08E00Cu}}
    };
    /* 0x08DD94–0x08DED0 / 0x08DED0–0x08E00C: left and right sides. */
    for (unsigned side = 0; side < 2u; ++side) {
        unsigned locked = (int16_t)rd16(m, obj + 0x21Au) >= 0;
        health = rd16(m, obj + 0x1BAu + side * 2u);
        unsigned inner = (int16_t)health < 0;
        if (!locked && inner && (int16_t)rd16(m, obj + 0x22Eu) <= 2)
            continue;

        uint32_t coords = obj + (locked ? 0x19Cu + side * 4u : 0x24u);
        uint32_t world = obj + (locked ? 0x84u + side * 0xCu : 8u);
        int32_t scale = (int16_t)rd16(m, obj + 0x236u);
        int direction = side == 0u ? -1 : 1;
        int32_t x = ((inner ? 0x30 : 0x29) * scale) >> 8;
        int32_t y = ((inner ? 8 : 0x21) * scale) >> 8;
        r->a[0] = obj + 0x124u + side * 4u + inner * 8u;
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, coords) + direction * x));
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, coords + 2u) - y));
        r->d[5] = rd32(m, world) + (uint32_t)(direction * (inner ? 0x3C00 : 0x3340));
        r->d[6] = rd32(m, world + 4u) - (inner ? 0xA00u : 0x2940u);
        r->d[7] = rd32(m, world + 8u);
        uint32_t return_pc = side_returns[side][locked][inner];
        if (locked) {
            if (update_locked_slots(m, r, return_pc) != 0)
                return -1;
        } else {
            if (inner)
                health = rd16(m, obj + 0x1C0u + side * 2u);
            set_hitbox_size(m, r, obj, health);
            if (update_hitbox(m, r, return_pc) != 0)
                return -1;
        }
    }
    r->a[7] += 4u; /* 0x08E00C */
    return 0;
}
