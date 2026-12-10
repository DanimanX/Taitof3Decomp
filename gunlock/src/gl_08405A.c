/* ROM 0x08405A: Steer the enemy through two flight phases, handle hits and draw it. */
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

/* 0x03B370 (no capture reaches it yet, not counted): initialize the destruction effect. */
static int destruction_effect(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60u, 0x03B987u); /* 0x03B370 */
    wr32(m, r->a[4] + 0x64u, 0x0C4CA8u); /* 0x03B378 */
    return Gl_03B450(m, r); /* 0x03B380 */
}

int Gl_08405A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    uint16_t timer = (uint16_t)(rd16(m, obj + 0x68u) - 1u); /* 0x08405A */
    uint16_t turn_limit;
    uint32_t angle_return, turn_return;

    wr16(m, obj + 0x68u, timer);
    if ((int16_t)timer < 0) { /* 0x08405E */
        wr32(m, obj + 4u, 0x0840F0u); /* 0x084060 */
        /* 0x084068 / 0x08406A / 0x08406E / 0x084070 / 0x084076 / 0x08407A */
        r->d[0] = (uint16_t)(rd16(m, a5 - 0x5CF0u) << 4) + 0x180u;
        wr32(m, obj + 0x74u, r->d[0]);

        if ((int16_t)rd16(m, obj + 0x78u) < 0) /* 0x0840F0 / 0x0840F4 */
            goto advance;
        wr16(m, obj + 0x78u, (uint16_t)(rd16(m, obj + 0x78u) - 1u)); /* 0x0840F6 */
        r->d[0] = set_word(r->d[0], rd16(m, obj + 0x24u)); /* 0x0840FA */
        r->d[1] = set_word(r->d[1], rd16(m, obj + 0x26u)); /* 0x0840FE */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x68u)); /* 0x084102 */
        if ((uint16_t)r->d[0] <= 0xD0u) { /* 0x084106 / 0x08410A */
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x88u)); /* 0x08410C */
            if ((int16_t)r->d[1] <= 0x110) /* 0x084110 / 0x084114 */
                goto retarget;
        }
        wr16(m, obj + 0x78u, 0xFFFFu); /* 0x084116 / 0x08411C */
        goto advance;

    retarget:
        push_long(m, r, 0x084126u); /* 0x084120 */
        if (target_player(m, r) < 0)
            return -1;
        turn_limit = (uint16_t)((rd16(m, a5 - 0x5CF0u) << 6) + rd16(m, obj + 0x72u));
        angle_return = 0x08413Cu;
        turn_return = 0x084152u;
    } else {
        if (timer == 0x2Cu) { /* 0x08407E / 0x084084 */
            wr16(m, obj + 0x46u, 0x17u); /* 0x084086 */
            if (rd8(m, obj + 0x41u) != 0) /* 0x08408C / 0x084090 */
                wr16(m, obj + 0x46u, 0x21u); /* 0x084092 */
        }
        if (timer == 0x28u) { /* 0x084098 / 0x08409E */
            wr16(m, obj + 0x46u, 0x18u); /* 0x0840A0 */
            if (rd8(m, obj + 0x41u) != 0) /* 0x0840A6 / 0x0840AA */
                wr16(m, obj + 0x46u, 0x22u); /* 0x0840AC */
        }
        if ((int16_t)rd16(m, obj + 0x74u) > 0xC0) /* 0x0840B2 / 0x0840B8 */
            wr32(m, obj + 0x74u, rd32(m, obj + 0x74u) - 4u); /* 0x0840BA */
        r->a[1] = rd32(m, obj + 0x6Cu); /* 0x0840BE */
        turn_limit = 0x60u;
        angle_return = 0x0840D8u;
        turn_return = 0x0840E8u;
    }

    r->d[0] = rd32(m, obj + 8u); /* 0x0840C2 / 0x084126 */
    r->d[1] = rd32(m, obj + 0xCu); /* 0x0840C6 / 0x08412A */
    r->d[2] = rd32(m, r->a[1] + 8u); /* 0x0840CA / 0x08412E */
    r->d[3] = rd32(m, r->a[1] + 0xCu); /* 0x0840CE / 0x084132 */
    push_long(m, r, angle_return); /* 0x0840D2 / 0x084136 */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[0]; /* 0x0840D8 / 0x08413C */
    r->d[1] = set_word(r->d[1], turn_limit); /* 0x0840DA / 0x08413E / 0x084142 / 0x084144 */
    r->d[0] = set_word(r->d[0], rd16(m, obj + 0x70u)); /* 0x0840DE / 0x084148 */
    push_long(m, r, turn_return); /* 0x0840E2 / 0x08414C */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, obj + 0x70u, (uint16_t)r->d[0]); /* 0x0840E8 / 0x0840EC / 0x084152 */

advance:
    r->d[2] = rd32(m, obj + 0x74u); /* 0x084156 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, obj + 0x70u); /* 0x08415A */
    push_long(m, r, 0x084162u); /* 0x08415E */
    if (Gl_0845F6(m, r) < 0)
        return -1;
    if (rd16(m, a5 - 0x5CE4u) != 0) /* 0x084162 / 0x084166 / 0x084168 */
        return destruction_effect(m, r);
    push_long(m, r, 0x084174u); /* 0x08416E */
    if (Gl_025632(m, r) < 0)
        return -1;
    uint16_t damage = (uint16_t)(r->d[1] & 0x3FFFu); /* 0x084174 / 0x084176 */
    r->d[0] = set_word(r->d[0], damage);
    if (damage != 0u) { /* 0x08417A */
        uint16_t health = (uint16_t)(rd16(m, obj + 0x36u) - damage); /* 0x08417E */
        wr16(m, obj + 0x36u, health);
        if ((int16_t)health < 0) { /* 0x084182 */
            r->d[0] = 0x100u; /* 0x084186 */
            push_long(m, r, 0x084192u); /* 0x08418C */
            if (Gl_001F24(m, r) < 0)
                return -1;
            wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u)); /* 0x084192 */
            push_word(m, r, 0x31u); /* 0x084196 */
            push_long(m, r, 0x0841A0u); /* 0x08419A */
            /* 0x0B562A (no capture reaches it yet, not counted). */
            if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0 ||
                (rd8(m, a5 - 0x5D50u) != 0 && rd8(m, a5 - 0x5CF7u) != 0))
                return -1;
            r->a[7] += 4u; /* 0x0B563C */
            r->a[7] += 2u; /* 0x0841A0 */
            return destruction_effect(m, r); /* 0x0841A2 */
        }
        if ((int16_t)rd16(m, obj + 0x3Au) < 0) /* 0x0841A8 / 0x0841AC */
            wr16(m, obj + 0x3Au, 1u); /* 0x0841AE */
    }

    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u)); /* 0x0841B4 */
    uint16_t flash = rd16(m, obj + 0x3Au); /* 0x0841B8 / 0x0841BC */
    if ((int16_t)flash >= 0) {
        flash = (uint16_t)(flash - 1u); /* 0x0841BE */
        wr16(m, obj + 0x3Au, flash);
        if ((int16_t)flash >= 0) /* 0x0841C2 */
            r->d[3] = 2u; /* 0x0841C4 */
    }
    r->d[0] = rd32(m, obj + 8u); /* 0x0841C6 */
    r->d[1] = rd32(m, obj + 0xCu); /* 0x0841CA */
    uint16_t frame = (uint16_t)(rd16(m, obj + 0x60u) + 1u); /* 0x0841CE */
    wr16(m, obj + 0x60u, frame);
    r->d[5] = set_word(r->d[5], (frame >> 2) & 7u); /* 0x0841D2 / 0x0841D6 / 0x0841D8 */
    r->a[0] = 0x0C36ECu; /* 0x0841DC */
    push_long(m, r, 0x0841E8u); /* 0x0841E2 */
    if (Gl_02D784(m, r) < 0)
        return -1;
    wr16(m, obj + 0x24u, (uint16_t)r->d[0]); /* 0x0841E8 */
    wr16(m, obj + 0x26u, (uint16_t)r->d[1]); /* 0x0841EC */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x90u)); /* 0x0841F0 */
    if ((uint16_t)r->d[0] <= 0x120u) { /* 0x0841F4 / 0x0841F6 / 0x0841FA */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x120u)); /* 0x0841FC */
        if ((uint16_t)r->d[1] <= 0x240u) { /* 0x084200 / 0x084202 / 0x084206 */
            r->d[0] = rd32(m, obj + 8u); /* 0x084208 */
            r->d[1] = rd32(m, obj + 0xCu); /* 0x08420C */
            r->d[2] = 0u; /* 0x084210 */
            r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u)); /* 0x084212 */
            r->a[0] = 0x0C36ECu; /* 0x084216 */
            push_long(m, r, 0x084222u); /* 0x08421C */
            if (Gl_02AC5C(m, r) < 0)
                return -1;
            r->a[7] += 4u; /* 0x084222 */
            return 0;
        }
    }
    wr16(m, obj, 0u); /* 0x084224 */
    r->a[7] += 4u; /* 0x084226 */
    return 0;
}
