/* ROM 0x08B23A: Initialize the enemy, advance its initial movement, and process hits. */
#include "gl_auto.h"

/* ROM 0x03A8EA: Pick the active player or the closer of two active players. */
static int target_player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], player = r->a[5] - 0x34ECu;
    r->d[0] = rd32(m, obj + 8u); /* 0x03A8EA movem.l */
    r->d[1] = rd32(m, obj + 0xCu);
    uint8_t active = rd8(m, r->a[5] - 0x34EEu); /* 0x03A8F0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | active;
    if ((active & 2u) != 0) { /* 0x03A8F4–0x03A900 */
        if ((active & 1u) == 0) {
            player += 0x100u;
        } else {
            /* 0x03A902–0x03A912 */
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, player + 8u);
            r->d[3] = rd32(m, player + 0xCu);
            push_long(m, r, 0x03A912u);
            if (Gl_00B7B6(m, r) != 0)
                return -1;
            r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);

            /* 0x03A914–0x03A928 */
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[2] = rd32(m, player + 0x108u);
            r->d[3] = rd32(m, player + 0x10Cu);
            push_long(m, r, 0x03A924u);
            if (Gl_00B7B6(m, r) != 0)
                return -1;
            if ((uint16_t)r->d[1] <= (uint16_t)r->d[4])
                player += 0x100u;
            else
                r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
        }
    }
    r->a[1] = player; /* 0x03A92A / 0x03A930 */
    r->a[7] += 4u; /* 0x03A92E / 0x03A934 */
    return 0;
}

/* ROM 0x009E4E: Read the first signed trigonometric table. */
static int angle_lookup(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    r->a[0] = table; /* 0x009E4E / 0x009E5E */
    unsigned angle = r->d[0] & 0xFFu; /* 0x009E52 / 0x009E62 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, table + angle * 2u);
    /* 0x009E56 / 0x009E66 move.w, 0x009E5A / 0x009E6A ext.l */
    r->a[7] += 4u; /* 0x009E5C / 0x009E6C */
    return 0;
}

/* ROM 0x08B686: Test proximity and clear the firing gate. */
static int test_firing_gate(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    uint16_t players = rd8(m, a5 - 0x34EFu) & 3u; /* 0x08B686 / 0x08B68A */
    r->d[0] = set_word(r->d[0], players);
    if (players == 0u) { /* 0x08B68E */
        r->a[7] += 4u; /* 0x08B690 */
        return 0;
    }

    uint16_t choice = (uint16_t)(players - 1u); /* 0x08B692 */
    r->d[0] = set_word(r->d[0], choice);
    if (choice != 0u) { /* 0x08B694 / 0x08B6CE / 0x08B6D0 */
        push_long(m, r, 0x08B6E8u); /* 0x08B6E2 */
        if (target_player(m, r) != 0)
            return -1;
    } else {
        r->a[1] = a5 - 0x34ECu; /* 0x08B6D2 */
        if (rd16(m, r->a[1] + 2u) == 0) /* 0x08B6D6 / 0x08B6DA */
            r->a[1] += 0x100u; /* 0x08B6DC */
    }

    r->d[0] = rd32(m, r->a[1] + 8u); /* 0x08B6A4 */
    r->d[0] -= rd32(m, obj + 8u); /* 0x08B6A8 */
    if ((int32_t)r->d[0] < 0) /* 0x08B6AC */
        r->d[0] = 0u - r->d[0]; /* 0x08B6AE */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8); /* 0x08B6B0 */
    if ((int16_t)((uint16_t)r->d[0] - 0x10u) < 0) { /* 0x08B6B2 / 0x08B6B6 */
        wr8(m, obj + 0xA2u, 0); /* 0x08B6B8 */
        r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5CF0u)); /* 0x08B6BC */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] * 2u)); /* 0x08B6C0 */
        r->d[0] = set_word(r->d[0], 0x50u); /* 0x08B6C2 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[1])); /* 0x08B6C6 */
        wr16(m, obj + 0x68u, (uint16_t)r->d[0]); /* 0x08B6C8 */
    }
    r->a[7] += 4u; /* 0x08B6CC */
    return 0;
}

int Gl_08B23A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    uint16_t rank = rd16(m, a5 - 0x5CF0u);
    uint32_t seed = a5 - 0x7F0Au;
    uint32_t center = a5 - 0x2968u;

    /* 0x08B23A–0x08B268: initial life and lateral drift. */
    r->d[0] = (uint16_t)(((int16_t)rank >> 2) + 6) * 6u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
    wr16(m, obj + 0x36u, (uint16_t)r->d[0]);
    r->d[1] = rd32(m, seed) & 0xFFFu;
    r->d[0] = r->d[1] - 0x800u;
    wr32(m, obj + 0x84u, r->d[0]);
    r->d[1] >>= 1;
    wr32(m, obj + 0x8Cu, r->d[1]);
    wr8(m, obj + 0x88u, 0);

    /* 0x08B26C–0x08B2BA: initial facing, horizontal speed and sprite. */
    r->d[0] = set_word(r->d[0], rank);
    r->d[1] = set_word(r->d[1], rank);
    wr16(m, obj + 0x46u, 0x1Eu);
    if (rd8(m, obj + 0x40u) != 0)
        wr16(m, obj + 0x46u, 0x38u);
    wr16(m, obj + 0x7Cu, 0);
    r->d[3] = (uint16_t)(rank * 4u + 0x200u);
    r->d[0] = rd32(m, obj + 8u) - rd32(m, center);
    if ((int32_t)r->d[0] >= 0) {
        r->d[3] = 0u - r->d[3];
        wr8(m, obj + 0x7Cu, 0xFFu);
    }
    wr8(m, obj + 0x90u, rd8(m, obj + 0x7Cu));
    wr8(m, obj + 0x91u, 0);
    wr32(m, obj + 0x64u, r->d[3]);
    wr32(m, obj + 0x78u, r->d[3]);
    wr32(m, obj + 0x18u, r->d[3]);
    wr32(m, obj + 0x10u, 0);

    /* 0x08B2BE–0x08B2FA: clamp Y relative to the active player. */
    r->d[0] = rd32(m, obj + 0xCu);
    r->d[1] = rd32(m, a5 - 0x34E0u);
    r->d[2] = rd32(m, a5 - 0x33E0u);
    uint8_t players = rd8(m, a5 - 0x34EFu);
    unsigned player_y = (players == 3u ? (int32_t)(r->d[1] - r->d[2]) >= 0 : (players & 1u) != 0) ? 1u : 2u;
    r->d[player_y] += 0x4000u;
    r->d[0] -= r->d[player_y];
    if ((int32_t)r->d[0] < 0)
        wr32(m, obj + 0xCu, r->d[player_y]);
    wr16(m, obj + 0x38u, 0); /* 0x08B2FE */
    push_long(m, r, 0x08B308u); /* 0x08B302 */
    if (target_player(m, r) != 0)
        return -1;

    /* 0x08B308–0x08B336: initialize collision fields and load the aim vector. */
    wr32(m, obj + 0x70u, r->a[1]);
    wr16(m, obj + 0x3Au, 0xFFFFu);
    wr32(m, obj + 0x3Cu, 0);
    r->d[0] = 0x1000u;
    r->d[1] = 0xC00u;
    wr32(m, obj + 0x28u, r->d[0]);
    wr32(m, obj + 0x2Cu, r->d[1]);
    r->d[0] = rd32(m, obj + 8u);
    r->d[1] = rd32(m, obj + 0xCu);
    r->d[2] = rd32(m, r->a[1] + 8u);
    r->d[3] = rd32(m, r->a[1] + 0xCu);
    push_long(m, r, 0x08B340u); /* 0x08B33A */
    if (Gl_00A6C2(m, r) != 0)
        return -1;
    push_long(m, r, 0x08B346u); /* 0x08B340 */
    angle_lookup(m, r, 0x9EF6u);

    /* 0x08B346–0x08B394: install the entry movement and shot timing. */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);
    r->d[1] = (uint32_t)((int32_t)r->d[0] >> 1);
    r->d[0] += r->d[1] - 0x220u;
    wr32(m, obj + 0x1Cu, r->d[0]);
    wr32(m, obj + 0x80u, 0x80u);
    wr32(m, obj + 0x20u, 0);
    wr16(m, obj + 0x6Eu, 0);
    wr32(m, obj + 4u, 0x08B398u);
    uint16_t delay = rd16(m, obj + 0x68u);
    r->d[0] = set_word(r->d[0], rd16(m, seed) & 7u);
    if ((int16_t)((uint16_t)r->d[0] - delay) < 0)
        wr16(m, obj + 0x68u, (uint16_t)(delay - r->d[0]));
    r->d[0] = set_word(r->d[0], rd16(m, obj + 0xA0u));
    wr8(m, obj + 0xA2u, (uint16_t)r->d[0] == rd16(m, obj + 0xA2u) ? 0xFFu : 0u);
    wr16(m, obj + 0x92u, 0x100u);
    wr16(m, obj + 0x94u, 0);

    /* 0x08B398–0x08B3F6: start the turn if already beyond its entry boundary. */
    int facing_left = rd8(m, obj + 0x7Cu) != 0;
    uint32_t offset = 0x2800u - rd32(m, obj + 0x8Cu);
    r->d[1] = rd32(m, center) + (facing_left ? 0u - offset : offset);
    r->d[0] = rd32(m, obj + 8u) - r->d[1];
    if (facing_left == ((int32_t)r->d[0] < 0)) {
        wr16(m, obj + 0x62u, 0x58u);
        wr32(m, obj + 0x64u, 0);
        wr32(m, obj + 4u, 0x08B3FAu);
        r->d[0] = (uint32_t)-(int32_t)(int16_t)((int32_t)rd32(m, obj + 0x78u) >> 2);
        wr32(m, obj + 0x64u, r->d[0]);
        wr32(m, obj + 0x80u, 0x1C0u);
        wr8(m, obj + 0x91u, 0xFFu);
    }

    /* 0x08B4DC–0x08B50A: approach the target velocities and integrate. */
    r->d[0] = (uint32_t)((int32_t)(rd32(m, obj + 0x64u) - rd32(m, obj + 0x18u)) >> 5);
    r->d[3] = (uint32_t)((int32_t)r->d[0] >> 2);
    r->d[0] -= r->d[3];
    wr32(m, obj + 0x18u, rd32(m, obj + 0x18u) + r->d[0]);
    r->d[0] = rd32(m, obj + 0x18u);
    wr32(m, obj + 8u, rd32(m, obj + 8u) + r->d[0]);
    r->d[0] = (uint32_t)((int32_t)(rd32(m, obj + 0x80u) - rd32(m, obj + 0x1Cu)) >> 6);
    wr32(m, obj + 0x1Cu, rd32(m, obj + 0x1Cu) + r->d[0]);
    r->d[0] = rd32(m, obj + 0x1Cu);
    wr32(m, obj + 0xCu, rd32(m, obj + 0xCu) + r->d[0]);
    push_long(m, r, 0x08B514u); /* 0x08B50E */
    if (Gl_025632(m, r) != 0)
        return -1;

    /* 0x08B514–0x08B542: damage and hit flash. */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[0] != 0) {
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
        uint16_t life = (uint16_t)(rd16(m, obj + 0x36u) - r->d[0]);
        wr16(m, obj + 0x36u, life);
        if ((int16_t)life < 0)
            return -1; /* 0x08B664 death sequence through 0x03AD90 */
        if ((int16_t)rd16(m, obj + 0x3Au) < 0)
            wr16(m, obj + 0x3Au, 2);
    }
    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u));
    uint16_t flash = rd16(m, obj + 0x3Au);
    r->d[0] = set_word(r->d[0], flash);
    if ((int16_t)flash >= 0) {
        --flash;
        r->d[0] = set_word(r->d[0], flash);
        wr16(m, obj + 0x3Au, flash);
        if ((int16_t)flash >= 0)
            r->d[3] = 2;
    }

    /* 0x08B544–0x08B590: update rotation and emit the sprite. */
    r->d[0] = rd32(m, obj + 8u);
    r->d[1] = rd32(m, obj + 0xCu);
    r->d[5] = 0;
    if (rd8(m, obj + 0x91u) != 0 && ((rd16(m, obj + 0x6Eu) >> 2) & 3u) == 0) {
        wr8(m, obj + 0x94u, 0xFFu);
    } else {
        uint8_t step = rd8(m, obj + 0x92u);
        uint8_t angle = rd8(m, obj + 0x6Fu);
        wr8(m, obj + 0x6Fu, (uint8_t)(rd8(m, obj + 0x90u) != 0 ? angle - step : angle + step));
    }
    r->d[5] = (rd16(m, obj + 0x6Eu) >> 2) & 3u;
    r->a[0] = 0x0C0E4Au;
    push_long(m, r, 0x08B590u);
    if (Gl_02DA84(m, r) != 0)
        return -1;

    /* 0x08B590–0x08B5AA, 0x08B682: remove departed objects. */
    if (rd8(m, obj + 0x88u) != 0) {
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x100u));
        if ((uint16_t)r->d[1] > 0x200u)
            goto clear;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xD8u));
        if ((uint16_t)r->d[0] > 0x1B0u)
            goto clear;
    }
    /* 0x08B5AE–0x08B5CC */
    r->d[0] = rd32(m, obj + 8u);
    r->d[1] = rd32(m, obj + 0xCu);
    r->d[2] = 0;
    push_long(m, r, 0x08B5BEu);
    if (Gl_02B28C(m, r) != 0)
        return -1;
    if (rd8(m, obj + 0xA2u) != 0) {
        push_long(m, r, 0x08B5C8u); /* 0x08B5C4 */
        if (test_firing_gate(m, r) != 0)
            return -1;
        if (rd8(m, obj + 0xA2u) != 0) { /* 0x08B5C8 / 0x08B5CC */
            r->a[7] += 4u; /* 0x08B662 */
            return 0;
        }
    }

    /* 0x08B5D0–0x08B5F6: countdown to a paired shot. */
    delay = (uint16_t)(rd16(m, obj + 0x68u) + 1u);
    wr16(m, obj + 0x68u, delay);
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a5 - 0x5CF0u) * 2u));
    r->d[0] = set_word(r->d[0], (uint16_t)(0x50u - r->d[1]));
    if ((int16_t)((uint16_t)r->d[0] - delay) < 0) {
        r->d[0] = set_word(r->d[0], (rd16(m, obj + 0x6Eu) >> 2) & 3u);
        if ((uint16_t)r->d[0] == 0)
            return -1; /* 0x08B5F6–0x08B65C projectile allocation at 0x0424AE */
    }
    r->a[7] += 4u; /* 0x08B662 */
    return 0;

clear:
    wr16(m, obj, 0); /* 0x08B682 */
    r->a[7] += 4u; /* 0x08B684 */
    return 0;
}
