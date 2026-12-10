/* ROM 0x089AB8: handle ground collisions, draw the enemy and remove it off-screen. */
#include "gl_auto.h"

/* ROM 0x030880: release this object's linked collision slots. */
static void release_collision_slots(const f3mem_t *m, f3regs_t *r)
{
    /* 0x030880 0x030884 */
    r->a[0] = r->a[4] + 0x3Cu;
    r->d[2] = 8u;
    for (unsigned layer = 0; layer < 2; ++layer) {
        /* 0x030886 0x030888 0x03088A 0x03088E / 0x030892 0x030896 0x030898 0x03089C */
        uint8_t mask = rd8(m, r->a[0] + 2u * layer);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | mask;
        if (!mask)
            continue;
        r->a[1] = r->a[5] + 0x464Au + layer * 0xE00u;
        push_long(m, r, layer ? 0x0308A0u : 0x030892u);
        /* 0x0308A4 0x0308A6 0x0308A8 0x0308AA 0x0308AC 0x0308B0 0x0308B2 0x0308B4 0x0308B6 */
        for (r->d[1] = 0; r->d[1] < 8u; ++r->d[1], r->a[1] += 0x1C0u) {
            if (mask & (1u << r->d[1]))
                wr8(m, r->a[1], 0xFFu);
        }
        r->a[7] += 4u;
    }
    /* 0x0308A0 0x0308A2 */
    wr32(m, r->a[0], 0);
    r->a[7] += 4u;
}


int Gl_089AB8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    uint16_t damage;
    uint16_t health;
    uint16_t sprite;

    /* 0x089AB8 0x089ABC 0x089AC0 0x089AC6 0x089AC8 0x089ACC 0x089AD0 */
    wr16(m, object + 0x60u, rd16(m, object + 0x60u) + 1u);
    wr8(m, object + 0x3Bu, 0);
    push_long(m, r, 0x089AC6u);
    if (Gl_030798(m, r))
        return -1;
    if ((uint16_t)r->d[1]) {
        health = rd16(m, object + 0x36u) - (uint16_t)r->d[1];
        wr16(m, object + 0x36u, health);
        if (health & 0x8000u)
            return -1; /* 0x089B52 (no capture reaches it yet, not counted) */
        wr8(m, object + 0x3Bu, 0xFFu);
    }
    /* 0x089AD4 0x089ADA 0x089ADC 0x089ADE 0x089AE2 0x089AE6 0x089AEA */
    push_long(m, r, 0x089ADAu);
    if (Gl_025632(m, r))
        return -1;
    damage = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], damage);
    if (damage) {
        damage &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], damage);
        health = rd16(m, object + 0x36u) - damage;
        wr16(m, object + 0x36u, health);
        if (health & 0x8000u)
            return -1; /* 0x089B70 (no capture reaches it yet, not counted) */
        wr8(m, object + 0x3Bu, 0xFFu);
    }
    /* 0x089AEE 0x089AF2 0x089AF4 0x089AF8 0x089AFA 0x089AFE 0x089B02
     * 0x089B06 0x089B08 0x089B0A 0x089B0E */
    sprite = rd16(m, object + 0x46u);
    if (!rd8(m, object + 0x3Au) && rd8(m, object + 0x3Bu)) {
        wr8(m, object + 0x3Au, 0xFFu);
        sprite = (sprite & 0xC0u) + 2u;
    } else {
        wr8(m, object + 0x3Au, 0);
    }
    r->d[3] = set_word(r->d[3], sprite);
    /* 0x089B12 0x089B18 0x089B1C 0x089B20 0x089B26 */
    r->d[0] = rd32(m, object + 8u);
    r->d[1] = rd32(m, object + 12u);
    r->d[5] = set_word(r->d[5], rd16(m, object + 0x84u));
    r->a[0] = rd32(m, object + 0x80u);
    push_long(m, r, 0x089B26u);
    if (Gl_02DB44(m, r))
        return -1;
    wr16(m, object + 0x24u, (uint16_t)r->d[0]);
    wr16(m, object + 0x26u, (uint16_t)r->d[1]);
    /* 0x089B2C 0x089B30 0x089B34 0x089B38 0x089B3C 0x089B40 0x089B44 0x089B48 0x089B4C */
    r->d[0] = set_word(r->d[0], rd16(m, object + 0x24u) + 0x88u);
    if ((uint16_t)r->d[0] <= 0x110u) {
        r->d[0] = set_word(r->d[0], rd16(m, object + 0x26u) + 0xB8u);
        if ((uint16_t)r->d[0] <= 0x170u)
            return Gl_030738(m, r);
    }
    /* 0x089B98 0x089B9E 0x089BA0 */
    push_long(m, r, 0x089B9Eu);
    release_collision_slots(m, r);
    wr16(m, object, 0);
    r->a[7] += 4u;
    return 0;
}
