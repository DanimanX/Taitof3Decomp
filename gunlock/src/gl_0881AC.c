/* ROM 0x0881AC: admit an enemy by difficulty, initialize its entry, and run its first tick. */
#include "gl_auto.h"

/* ROM 0x047DEA: initialize an animation descriptor from the ROM tables. */
static void init_animation(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t animation = r->a[3];
    /* 0x047DEA 0x047DEE 0x047DF6 0x047DFC 0x047E00 0x047E04 0x047E08 */
    wr16(m, animation, 0xFFFFu);
    wr32(m, animation + 12u, rd32(m, 0x047ECCu + (int16_t)r->d[1] * 4));
    r->a[0] = rd32(m, 0x047EECu + (int16_t)r->d[0] * 4);
    wr32(m, animation + 8u, rd32(m, r->a[0]));
    wr16(m, animation + 2u, rd16(m, r->a[0] + 4u));
    r->a[0] += 6u;
    wr32(m, animation + 4u, r->a[0]);
    r->a[7] += 4u;
}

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


/* 0x04B58A (no normal capture reaches it yet, not counted): aim at the closest active player. */
static int aim_at_player(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t player1 = r->a[5] - 0x34ECu;
    const uint32_t player2 = r->a[5] - 0x33ECu;
    uint8_t active = rd8(m, r->a[5] - 0x34EFu);
    uint32_t player = (active & 2u) ? player2 : player1;

    /* 0x04B58A 0x04B590 0x04B594 0x04B598 0x04B59A 0x04B59E */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 12u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | active;
    if ((active & 3u) == 3u) {
        /* 0x04B5A0 through 0x04B5EA */
        uint32_t x = r->d[0];
        uint32_t y = r->d[1];
        r->d[4] = x;
        r->d[5] = y;
        r->d[2] = (rd32(m, player1 + 0x18u) << 3) + rd32(m, player1 + 8u);
        r->d[3] = (rd32(m, player1 + 0x1Cu) << 3) + rd32(m, player1 + 12u);
        push_long(m, r, 0x04B5BCu);
        if (Gl_00A6C2(m, r))
            return -1;
        r->d[4] = r->d[0];
        r->d[5] = r->d[1];
        r->d[0] = x;
        r->d[1] = y;
        r->d[2] = (rd32(m, player2 + 0x18u) << 3) + rd32(m, player2 + 8u);
        r->d[3] = (rd32(m, player2 + 0x1Cu) << 3) + rd32(m, player2 + 12u);
        push_long(m, r, 0x04B5D8u);
        if (Gl_00A6C2(m, r))
            return -1;
        if (r->d[1] > r->d[5]) {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[4];
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[5]);
            player = player1;
        }
        r->a[1] = player;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x04B5EC through 0x04B602 / 0x04B608 through 0x04B61E */
    r->a[1] = player;
    r->d[2] = (rd32(m, player + 0x18u) << 3) + rd32(m, player + 8u);
    r->d[3] = (rd32(m, player + 0x1Cu) << 3) + rd32(m, player + 12u);
    return Gl_00A6C2(m, r);
}

int Gl_0881AC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    const uint32_t globals = r->a[5];
    uint8_t direction;
    uint16_t timer;
    uint16_t flash;
    uint16_t x;
    uint16_t y;

    /* 0x0881AC 0x0881AE 0x0881B2 0x0881B6 0x0881B8 0x0881BA */
    r->d[0] = rd8(m, object + 0x40u);
    if (r->d[0] > rd16(m, globals - 0x5CF0u)) {
        wr16(m, object, 0);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0881BC 0x0881C2 0x0881C8 0x0881CE 0x0881D2 0x0881D6 0x0881D8 0x0881DA 0x0881DE */
    wr16(m, object + 0x46u, 0x2Eu);
    wr16(m, object + 0x36u, 0x3Cu);
    wr32(m, object + 0x28u, 0x1000u);
    wr32(m, object + 0x2Cu, 0x1000u);
    r->d[0] = 3u;
    r->d[1] = 7u;
    r->a[3] = object + 0x90u;
    push_long(m, r, 0x0881E4u);
    init_animation(m, r);
    /* 0x0881E4 0x0881E8 0x0881F0 0x0881F2 0x0881F6 0x0881F8 0x0881FE 0x088200
     * 0x088204 0x088206 0x08820A 0x08820C 0x08820E 0x088210 0x088216 */
    wr8(m, object + 0x64u, 0);
    wr32(m, object + 16u, 0x1800u);
    r->d[0] = 0x200u + (rd8(m, globals - 0x7F0Au) >> 1);
    r->d[2] = (uint32_t)((int8_t)rd8(m, object + 0x42u) * 16);
    r->d[1] = (rd8(m, globals - 0x7F09u) >> 1) + r->d[2];
    wr32(m, object + 0x18u, r->d[0]);
    wr32(m, object + 0x1Cu, r->d[1]);
    wr32(m, object + 0x20u, 0x100u);
    /* 0x08821E 0x088222 0x088224 0x088226 0x08822C 0x088230 */
    direction = rd8(m, object + 0x41u);
    if (direction & 0x80u) {
        push_long(m, r, 0x08822Cu);
        if (aim_at_player(m, r))
            return -1;
        direction = (rd32(m, r->a[1] + 8u) & 0x80000000u) != 0;
    }
    if (direction) {
        /* 0x08824C 0x088250 0x088256 0x08825A 0x08825E 0x088264 */
        wr8(m, object + 0x78u, 0xFFu);
        wr16(m, object + 0x76u, 14u);
        wr32(m, object + 0x18u, 0u - rd32(m, object + 0x18u));
        wr32(m, object + 8u, rd32(m, globals - 0x2968u) + 0x9000u);
    } else {
        /* 0x088232 0x088236 0x08823C 0x088240 0x088246 0x08824A */
        wr8(m, object + 0x78u, 0);
        wr16(m, object + 0x76u, 2u);
        wr32(m, object + 8u, rd32(m, globals - 0x2968u) - 0x9000u);
    }
    /* 0x088268 0x088270 0x088272 0x088276 0x08827A 0x08827E */
    wr32(m, object + 4u, 0x08827Au);
    timer = rd8(m, object + 0x43u) - 1u;
    wr16(m, object + 0x60u, timer);
    if (timer & 0x8000u) {
        /* 0x08829A through 0x088332 */
        uint32_t table = direction ? 0x088380u : 0x088336u;
        uint32_t delta;
        int32_t height_step;

        wr32(m, object + 4u, 0x0882C0u);
        wr8(m, object + 0x64u, 0xFFu);
        wr32(m, object + 0x70u, table);
        timer = rd16(m, table);
        wr16(m, object + 0x74u, timer);
        r->a[0] = table + 2u;
        if (!(timer & 0x8000u)) {
            wr16(m, object + 0x76u, rd16(m, table + 2u));
            r->a[0] = table + 4u;
            wr32(m, object + 0x70u, r->a[0]);
        }
        delta = (uint32_t)((int32_t)((direction ? 0x1A8u : 0xFFFFFE60u) - rd32(m, object + 0x18u)) >> 6);
        wr32(m, object + 0x18u, rd32(m, object + 0x18u) + delta);
        delta = (uint32_t)((int32_t)(delta - rd32(m, object + 0x1Cu)) >> 4);
        wr32(m, object + 0x1Cu, rd32(m, object + 0x1Cu) + delta);
        height_step = (int32_t)rd32(m, object + 16u) >> 5;
        if (height_step < 0x60)
            height_step = 0x60;
        delta = (uint32_t)((int32_t)(0u - (uint32_t)height_step - rd32(m, object + 0x20u)) >> 4);
        wr32(m, object + 0x20u, rd32(m, object + 0x20u) + delta);
    } else {
        /* 0x088280 0x088286 0x08828A 0x08828C 0x088290 0x088292 0x088296 */
        uint32_t delta = (uint32_t)((int32_t)(0x3800u - rd32(m, object + 16u)) >> 4);
        delta = (uint32_t)((int32_t)(delta - rd32(m, object + 0x20u)) >> 3);
        wr32(m, object + 0x20u, rd32(m, object + 0x20u) + delta);
    }

    /* 0x0886A8 0x0886AE 0x0886B2 0x0886B6 0x0886BA 0x0886BC 0x0886C0 */
    for (unsigned i = 0; i < 3; ++i) {
        r->d[i] = rd32(m, object + 0x18u + i * 4u);
        wr32(m, object + 8u + i * 4u, rd32(m, object + 8u + i * 4u) + r->d[i]);
    }
    if (rd32(m, object + 16u) & 0x80000000u) {
        wr32(m, object + 0x20u, 0);
        wr32(m, object + 16u, 0);
    }

    /* 0x0886C4 through 0x0886E6: initial height and acceleration keep the enemy airborne. */
    /* 0x0886EC 0x0886F2 0x0886F4 0x0886F8 0x0886FC 0x088700 0x088702 */
    push_long(m, r, 0x0886F2u);
    if (Gl_030798(m, r))
        return -1;
    if ((uint16_t)r->d[1]) {
        uint16_t health = rd16(m, object + 0x36u) - (uint16_t)r->d[1];
        wr16(m, object + 0x36u, health);
        if (health & 0x8000u)
            return -1; /* 0x0887CC (no capture reaches it yet, not counted) */
        if (rd16(m, object + 0x3Au) & 0x8000u)
            wr16(m, object + 0x3Au, 1u);
    }
    /* 0x088708 0x08870C 0x088710 0x088712 0x088716 0x088718 */
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u));
    flash = rd16(m, object + 0x3Au);
    if (!(flash & 0x8000u)) {
        wr16(m, object + 0x3Au, --flash);
        if (!(flash & 0x8000u))
            r->d[3] = 2u;
    }
    /* 0x08871A 0x088720 0x088724 0x088726 0x08872C 0x088732 0x088734 0x08873A 0x08873E 0x08874A */
    r->a[0] = 0x0C1AFEu;
    r->d[5] = set_word(r->d[5], rd16(m, object + 0x76u));
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[3]);
    for (unsigned i = 0; i < 3; ++i)
        r->d[i] = rd32(m, object + 8u + i * 4u);
    push_long(m, r, 0x088732u);
    if (Gl_02AEF0(m, r))
        return -1;
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    for (unsigned i = 0; i < 3; ++i)
        r->d[i] = rd32(m, object + 8u + i * 4u);
    push_long(m, r, 0x088750u);
    if (Gl_029BD8(m, r))
        return -1;
    /* 0x088750 0x088756 0x08875A 0x08875E */
    wr16(m, object + 0x24u, (uint16_t)r->d[0]);
    wr16(m, object + 0x26u, (uint16_t)r->d[1]);
    wr8(m, object + 0x44u, (uint8_t)r->d[4]);
    if (rd8(m, object + 0x64u)) {
        /* 0x088760 through 0x08878A */
        for (unsigned i = 0; i < 3; ++i)
            r->d[i] = rd32(m, object + 8u + i * 4u);
        r->d[1] -= 0x1800u;
        r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u));
        r->d[4] = rd8(m, object + 0x44u) + 0x20u;
        if (r->d[4] > 0xFFu)
            r->d[4] = 0xFFu;
        r->d[5] = 0;
        r->a[3] = object + 0x90u;
        push_long(m, r, 0x088790u);
        if (Gl_047E32(m, r))
            return -1;
    }
    /* 0x088790 0x088796 0x08879A 0x08879E 0x0887A0 0x0887A4 0x0887A8 */
    x = rd16(m, object + 0x24u) + 0xD0u;
    y = rd16(m, object + 0x26u);
    r->d[0] = set_word(r->d[0], x);
    if (x <= 0x1A0u)
        y += 0xF0u;
    r->d[1] = set_word(r->d[1], y);
    if (x > 0x1A0u || y > 0x1E0u) {
        /* 0x0887AA 0x0887B0 0x0887B2 */
        push_long(m, r, 0x0887B0u);
        release_collision_slots(m, r);
        wr16(m, object, 0);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0887B4 0x0887B8 0x0887BE 0x0887C2 0x0887C6 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, object + 0x44u);
    r->d[2] = set_word(r->d[2], 4u);
    return Gl_03058A(m, r);
}
