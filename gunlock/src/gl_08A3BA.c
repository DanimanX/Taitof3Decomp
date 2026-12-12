/* ROM 0x08A3BA: initialize a paired-pod enemy, aim its entry and draw its first tick. */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: sign-extend a cosine or sine table entry. */
static void lookup_trig(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    /* 0x009E4E 0x009E52 0x009E56 0x009E5A 0x009E5C
     * 0x009E5E 0x009E62 0x009E66 0x009E6A 0x009E6C */
    r->a[0] = table;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, table + 2u * (uint8_t)r->d[0]);
    r->a[7] += 4u;
}

/* ROM 0x03A8EA: select the active player closest to the object. */
static int select_player(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t player1 = r->a[5] - 0x34ECu;
    const uint32_t player2 = r->a[5] - 0x33ECu;
    uint8_t active = rd8(m, r->a[5] - 0x34EEu);

    /* 0x03A8EA 0x03A8F0 0x03A8F4 0x03A8F6 0x03A8FA 0x03A8FC 0x03A900 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 12u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | active;
    r->a[1] = (active & 2u) ? player2 : player1;
    if ((active & 3u) == 3u) {
        /* 0x03A902 0x03A906 0x03A90C 0x03A912 0x03A914 0x03A918 0x03A91E 0x03A924 0x03A926 0x03A928 */
        uint32_t x = r->d[0];
        uint32_t y = r->d[1];
        push_long(m, r, y);
        push_long(m, r, x);
        r->d[2] = rd32(m, player1 + 8u);
        r->d[3] = rd32(m, player1 + 12u);
        push_long(m, r, 0x03A912u);
        if (Gl_00B7B6(m, r))
            return -1;
        r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
        r->d[0] = x;
        r->d[1] = y;
        r->a[7] += 8u;
        r->d[2] = rd32(m, player2 + 8u);
        r->d[3] = rd32(m, player2 + 12u);
        push_long(m, r, 0x03A924u);
        if (Gl_00B7B6(m, r))
            return -1;
        if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
            r->a[1] = player1;
        } else {
            r->a[1] = player2;
        }
    }
    /* 0x03A92A 0x03A92E 0x03A930 0x03A934 */
    r->a[7] += 4u;
    return 0;
}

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

static int finish_tick(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08ACB2 0x08ACB6 0x08ACBA 0x08ACBE 0x08ACC2 0x08ACC6 0x08ACCA
     * 0x08AD24 0x08AD26 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x90u);
    if ((uint16_t)r->d[0] > 0x120u) {
        wr16(m, r->a[4], 0);
    } else {
        r->d[1] = set_word(r->d[1], r->d[1] + 0xF0u);
        if ((uint16_t)r->d[1] > 0x1E0u)
            wr16(m, r->a[4], 0);
    }
    r->a[7] += 4u;
    return 0;
}


/* ROM 0x08B162: choose the player closest to the object's horizontal coordinate. */
static int select_horizontal_player(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t player1 = r->a[5] - 0x34ECu;
    const uint32_t player2 = r->a[5] - 0x33ECu;
    uint8_t active = rd8(m, r->a[5] - 0x34EFu);

    /* 0x08B162 0x08B166 0x08B168 0x08B16C 0x08B16E 0x08B172 0x08B174 0x08B178 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = 0;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | active;
    r->a[1] = (active & 2u) ? player2 : player1;
    if ((active & 3u) == 3u) {
        /* 0x08B17A through 0x08B1A0 */
        uint32_t x = r->d[0];
        push_long(m, r, 0);
        push_long(m, r, x);
        r->d[2] = rd32(m, player1 + 8u);
        r->d[3] = 0;
        push_long(m, r, 0x08B18Au);
        if (Gl_00B7B6(m, r))
            return -1;
        r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
        r->d[0] = x;
        r->d[1] = 0;
        r->a[7] += 8u;
        r->d[2] = rd32(m, player2 + 8u);
        r->d[3] = 0;
        push_long(m, r, 0x08B19Cu);
        if (Gl_00B7B6(m, r))
            return -1;
        if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
            r->a[1] = player1;
        } else {
            r->a[1] = player2;
        }
    }
    /* 0x08B1A2 0x08B1A6 0x08B1A8 0x08B1AC */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08B1AE: calculate distance from the object to the nearest active player. */
static int player_distance(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08B1AE 0x08B1B4 0x08B1B8 0x08B1BC 0x08B1C0 0x08B1C4 0x08B1CA */
    push_long(m, r, 0x08B1B4u);
    if (select_player(m, r))
        return -1;
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 12u);
    r->d[2] = rd32(m, r->a[1] + 8u);
    r->d[3] = rd32(m, r->a[1] + 12u);
    push_long(m, r, 0x08B1CAu);
    if (Gl_00B7B6(m, r))
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Gl_08A3BA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    const uint32_t globals = r->a[5];
    const int16_t difficulty = (int16_t)rd16(m, globals - 0x5CF0u);
    const int direct_entry = (rd8(m, object + 0x41u) & 0x80u) != 0;
    int release_pods = 0;
    uint16_t timer;
    uint16_t flash;
    int32_t speed;
    static const uint32_t pod_return[] = {0x08A868u, 0x08A88Eu};

    /* 0x08A3BA 0x08A3C0 0x08A3C4 0x08A3C6 0x08A3CC 0x08A3D4 0x08A3DC
     * 0x08A3E2 0x08A3E6 0x08A3EA 0x08A3EE 0x08A3F2 0x08A3F6 0x08A3FA 0x08A3FE */
    wr16(m, object + 0x46u, rd8(m, object + 0x40u) ? 0x38u : 0x1Cu);
    wr32(m, object + 0x28u, 0x1800u);
    wr32(m, object + 0x2Cu, 0x1000u);
    wr16(m, object + 0x36u, 0x3Eu);
    for (unsigned offset = 0x10u; offset <= 0x20u; offset += 4u)
        if (offset != 0x14u)
            wr32(m, object + offset, 0);
    wr32(m, object + 0x6Cu, 0);
    wr16(m, object + 0x38u, 0);
    speed = (int32_t)rd32(m, 0x08B1CCu + difficulty * 4);

    if (direct_entry) {
        /* 0x08A61A through 0x08A680 */
        wr16(m, object + 0x3Au, 0xFFFFu);
        wr8(m, object + 0x38u, 0xC0u);
        r->d[0] = set_word(r->d[0], 0xC0u);
        push_long(m, r, 0x08A62Eu);
        lookup_trig(m, r, 0x009EF6u);
        r->a[0] = 0x08B1CCu;
        r->d[1] = set_word(r->d[1], (uint16_t)difficulty);
        r->d[7] = (uint32_t)speed;
        r->d[0] = (uint32_t)((int32_t)r->d[0] / speed);
        wr32(m, object + 0x1Cu, r->d[0]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, globals - 0x34EFu);
        if ((uint8_t)r->d[0]) {
            push_long(m, r, 0x08A650u);
            if (select_player(m, r))
                return -1;
            r->d[0] = 0u - (uint32_t)((int32_t)(rd32(m, object + 8u) - rd32(m, r->a[1] + 8u)) >> 7);
            wr32(m, object + 0x18u, r->d[0]);
        }
        wr32(m, object + 4u, 0x08A67Cu);
        r->d[7] = set_word(r->d[7], (uint16_t)((int16_t)speed >> 1));
    } else {
        /* 0x08A402 through 0x08A43A */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, globals - 0x34EFu);
        if ((uint8_t)r->d[0]) {
            push_long(m, r, 0x08A40Cu);
            if (select_horizontal_player(m, r))
                return -1;
            r->d[2] = rd32(m, r->a[1] + 8u);
            r->d[3] = rd32(m, r->a[1] + 12u);
            if (!(r->d[3] & 0x80000000u))
                r->d[2] += (int32_t)r->d[2] < (int32_t)rd32(m, object + 8u) ? 0x4800u : -0x4800u;
        } else {
            r->d[2] = 0;
            r->d[3] = 0;
        }
        r->d[0] = rd32(m, object + 8u);
        r->d[1] = rd32(m, object + 12u);
        push_long(m, r, 0x08A440u);
        if (Gl_00A6C2(m, r))
            return -1;
        /* 0x08A440 through 0x08A496 */
        wr8(m, object + 0x38u, (uint8_t)r->d[0]);
        push_long(m, r, 0x08A44Eu);
        lookup_trig(m, r, 0x009EF6u);
        r->d[7] = r->d[0];
        r->d[0] = rd8(m, object + 0x38u);
        push_long(m, r, 0x08A45Cu);
        lookup_trig(m, r, 0x009F76u);
        r->a[0] = 0x08B1CCu;
        r->d[1] = set_word(r->d[1], (uint16_t)difficulty);
        r->d[2] = set_word((uint32_t)speed, (uint16_t)((int16_t)speed >> 1));
        r->d[0] = (uint32_t)((int32_t)r->d[0] / speed);
        r->d[7] = (uint32_t)((int32_t)r->d[7] / speed);
        wr32(m, object + 0x1Cu, r->d[7]);
        wr32(m, object + 0x18u, r->d[0]);
        wr16(m, object + 0x3Au, 0xFFFFu);
        wr32(m, object + 4u, 0x08A492u);
    }
    timer = (uint16_t)(speed + ((int16_t)speed >> 1) - 1);
    wr16(m, object + 0x64u, timer);

    /* 0x08A498 through 0x08A4B6 / 0x08A682 through 0x08A69A */
    if (timer & 0x8000u) {
        release_pods = 1;
    } else {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, globals - 0x34EFu);
        if ((uint8_t)r->d[0]) {
            push_long(m, r, direct_entry ? 0x08A68Cu : 0x08A4A2u);
            if (player_distance(m, r))
                return -1;
            if (!direct_entry)
                r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 12u));
            if (direct_entry || (r->d[0] & 0x8000u)) {
                uint8_t threshold = (direct_entry ? 0x60u : 0xB0u) - 2u * rd8(m, globals - 0x5CF0u);
                r->d[0] = set_word(r->d[0], threshold);
                release_pods = (uint16_t)r->d[1] < threshold;
            }
        }
    }

    if (release_pods && direct_entry) {
        /* 0x08A6B0 through 0x08A6E8 */
        wr32(m, object + 4u, 0x08A6C6u);
        wr16(m, object + 0x64u, 15u);
        wr32(m, object + 0x28u, 0x1000u);
    }
    /* 0x08A4B8 through 0x08A4C8 / 0x08A69C through 0x08A6AC */
    for (unsigned i = 0; i < 2; ++i) {
        r->d[0] = rd32(m, object + 0x18u + i * 4u);
        wr32(m, object + 8u + i * 4u, rd32(m, object + 8u + i * 4u) + r->d[0]);
        if (release_pods && direct_entry) {
            r->d[0] = (uint32_t)((int32_t)r->d[0] >> (i ? 4 : 8));
            wr32(m, object + 0x18u + i * 4u, rd32(m, object + 0x18u + i * 4u) - r->d[0]);
        }
    }
    if (release_pods && !direct_entry) {
        /* 0x08A4CC through 0x08A548 */
        wr32(m, object + 4u, 0x08A54Cu);
        for (unsigned i = 0; i < 2; ++i) {
            r->d[0] = rd32(m, object + 8u) + (i ? 0x1000u : -0x1000u);
            r->d[1] = rd32(m, object + 12u) + 0x400u;
            r->d[2] = 0;
            r->d[3] = set_word(r->d[3], 0x5Bu);
            r->d[4] = (rd32(m, object + 0x40u) & 0xFF0000u)
                     | (uint16_t)(rd16(m, object + 0x38u) + (i ? 0x500u : -0x500u));
            push_long(m, r, i ? 0x08A548u : 0x08A516u);
            if (spawn_object(m, r))
                return -1;
        }
    }

    /* 0x08A806 0x08A80C 0x08A80E 0x08A810 0x08A814 0x08A818 0x08A81C 0x08A820 0x08A822 */
    push_long(m, r, 0x08A80Cu);
    if (Gl_025632(m, r))
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[0]) {
        uint16_t damage = r->d[0] & 0x3FFFu;
        uint16_t health = rd16(m, object + 0x36u) - damage;
        r->d[0] = set_word(r->d[0], damage);
        wr16(m, object + 0x36u, health);
        if (health & 0x8000u)
            return -1; /* 0x08A90E (no capture reaches it yet, not counted) */
        if (rd16(m, object + 0x3Au) & 0x8000u)
            wr16(m, object + 0x3Au, 1u);
    }
    /* 0x08A828 0x08A82C 0x08A830 0x08A834 0x08A836 0x08A838 0x08A83C 0x08A83E 0x08A840 */
    r->d[6] = set_word(r->d[6], rd16(m, object + 0x46u));
    r->d[7] = set_word(r->d[7], 0x1Cu);
    flash = rd16(m, object + 0x3Au);
    if (!(flash & 0x8000u)) {
        wr16(m, object + 0x3Au, --flash);
        if (!(flash & 0x8000u))
            r->d[6] = r->d[7] = 2u;
    }
    for (unsigned i = 0; i < 2; ++i) {
        /* 0x08A842 through 0x08A862 / 0x08A868 through 0x08A888 */
        r->d[0] = rd32(m, object + 8u) + (i ? 0x1000u : -0x1000u);
        r->d[1] = rd32(m, object + 12u) + 0x400u;
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
        r->d[5] = set_word(r->d[5], 0x18u);
        r->a[0] = 0x0C1758u;
        push_long(m, r, pod_return[i]);
        if (Gl_02DB44(m, r))
            return -1;
    }
    /* 0x08A88E 0x08A892 0x08A896 0x08A898 0x08A89C 0x08A8A2 0x08A8A8 0x08A8AC 0x08A8B0 */
    r->d[0] = rd32(m, object + 8u);
    r->d[1] = rd32(m, object + 12u);
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    r->d[5] = set_word(r->d[5], rd16(m, object + 0x6Cu));
    r->a[0] = 0x0C36C2u;
    push_long(m, r, 0x08A8A8u);
    if (Gl_02DB44(m, r))
        return -1;
    wr16(m, object + 0x24u, (uint16_t)r->d[0]);
    wr16(m, object + 0x26u, (uint16_t)r->d[1]);
    return finish_tick(m, r);
}

/* Exported entry for the differential test of 0x08B162 (its own capture). */
int Gl_08B162(const f3mem_t *m, f3regs_t *r)
{
    return select_horizontal_player(m, r);
}
