/* ROM 0x046A5A: Start a projectile burst when the object's firing flag is set. */
#include "gl_auto.h"
#include <stdbool.h>

/* ROM 0x046B56: Integrate shadow motion, test collisions and draw the object. */
static int shadow_frame(const f3mem_t *m, f3regs_t *r, bool integrate_velocity)
{
    uint32_t a4 = r->a[4];
    if (!integrate_velocity && rd8(m, a4 + 0x20Fu) == 0u) { /* 0x046B56 */ /* 0x046B5A */
        r->d[0] = rd32(m, a4 + 0x8u) + 0xFFFFBC00u;
        r->d[1] = rd32(m, a4 + 0xCu) + rd32(m, a4 + 0x2D0u);
        r->d[2] = rd32(m, a4 + 0x10u) + 0xFFFFE000u;
        wr32(m, a4 + 0x190u, r->d[0]);
        wr32(m, a4 + 0x194u, r->d[1]);
        wr32(m, a4 + 0x198u, r->d[2]); /* 0x046B5C–0x046B78 */
    } else {
        /* 0x046B92: Add velocity to the three position components. */
        for (unsigned i = 0; i < 3; ++i) {
            r->d[i] = rd32(m, a4 + 0x19Cu + 4u * i);
            uint32_t component = a4 + 0x190u + 4u * i;
            wr32(m, component, rd32(m, component) + r->d[i]);
        }
    }
    if ((int16_t)rd16(m, a4 + 0x182u) < 0) /* 0x046BA4 */ /* 0x046BA8 */
        goto draw;
    if (rd32(m, a4 + 0x198u) != 0u) /* 0x046BAC */ /* 0x046BB0 */
        goto check_collision;
    if (rd8(m, a4 + 0x18Au) != 0u) /* 0x046BB4 */ /* 0x046BB8 */
        goto second_hitbox;
    r->d[2] = rd32(m, a4 + 0x190u); /* 0x046BBA */
    r->d[4] = rd32(m, a4 + 0x194u); /* 0x046BBE */
    r->d[3] = r->d[2]; /* 0x046BC2 */
    r->d[5] = r->d[4]; /* 0x046BC4 */
    r->d[2] -= 0x800u; /* 0x046BC6 */
    r->d[3] += 0x800u; /* 0x046BCC */
    r->d[4] -= 0x4800u; /* 0x046BD2 */
    r->d[5] -= 0x2000u; /* 0x046BD8 */
    push_long(m, r, 0x46BE4u); /* 0x046BDE */
    push_long(m, r, 0x02567Au); /* 0x025676 */
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) /* 0x02567A */
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x046BE4 */
    if ((uint16_t)r->d[1] == 0u) /* 0x046BE6 */
        goto second_hitbox;
    if (rd8(m, a4 + 0x6Fu) == 0u) { /* 0x046BE8 */ /* 0x046BEC */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046BEE */
        uint16_t remaining = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x182u, remaining); /* 0x046BF2 */
        if ((int16_t)remaining < 0) /* 0x046BF6 */
            return -1; /* 0x046D6C (breakup, no capture reaches it yet, not counted). */
        if ((int16_t)remaining <= 0x23)
            return -1; /* 0x046D44 (damage effect, no capture reaches it yet, not counted). */
    }
    if ((int16_t)rd16(m, a4 + 0x188u) < 0) /* 0x046C06 */ /* 0x046C0A */
        wr16(m, a4 + 0x188u, 1u); /* 0x046C0C */

    second_hitbox:
r->d[2] = rd32(m, a4 + 0x190u); /* 0x046C12 */
    r->d[4] = rd32(m, a4 + 0x194u); /* 0x046C16 */
    r->d[3] = r->d[2]; /* 0x046C1A */
    r->d[5] = r->d[4]; /* 0x046C1C */
    r->d[2] -= 0x1000u; /* 0x046C1E */
    r->d[3] += 0x1000u; /* 0x046C24 */
    r->d[4] -= 0x2000u; /* 0x046C2A */
    r->d[5] += 0x3800u; /* 0x046C30 */
    push_long(m, r, 0x46C3Cu); /* 0x046C36 */
    push_long(m, r, 0x02567Au); /* 0x025676 */
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) /* 0x02567A */
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x046C3C */
    if ((uint16_t)r->d[1] == 0u) /* 0x046C3E */
        goto check_collision;
    if (rd8(m, a4 + 0x6Fu) == 0u) { /* 0x046C40 */ /* 0x046C44 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046C46 */
        uint16_t remaining = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x182u, remaining); /* 0x046C4A */
        if ((int16_t)remaining < 0) /* 0x046C4E */
            return -1; /* 0x046D6C (breakup, no capture reaches it yet, not counted). */
        if (rd8(m, a4 + 0x18Au) == 0u && (int16_t)remaining <= 0x23)
            return -1; /* 0x046D44 (damage effect, no capture reaches it yet, not counted). */
    }
    if ((int16_t)rd16(m, a4 + 0x188u) < 0) /* 0x046C64 */ /* 0x046C68 */
        wr16(m, a4 + 0x188u, 1u); /* 0x046C6A */

check_collision:
    r->a[0] = a4 + 0x1A8u; /* 0x046C70 */
    push_long(m, r, 0x46C7Au);
    if (Gl_0307F8(m, r) < 0)
        return -1; /* 0x046C74 */
    if ((uint16_t)r->d[1] != 0u) { /* 0x046C7A */
        if (rd8(m, a4 + 0x6Fu) == 0u) { /* 0x046C7C */ /* 0x046C80 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x046C82 */ /* 0x046C84 */
            uint16_t remaining = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x182u, remaining); /* 0x046C88 */
            if ((int16_t)remaining < 0) /* 0x046C8C */
                return -1; /* 0x046D6C (breakup, no capture reaches it yet, not counted). */
        }
        if ((int16_t)rd16(m, a4 + 0x188u) < 0) /* 0x046C90 */ /* 0x046C94 */
            wr16(m, a4 + 0x188u, 1u); /* 0x046C96 */
    }

draw:
    r->d[3] = 0x2Au; /* 0x046C9C */
    if (rd32(m, a4 + 0x198u) != 0u)
        r->d[3] = 0x30u; /* 0x046CA4 */
    uint16_t timer = rd16(m, a4 + 0x188u); /* 0x046CA6 */
    if ((int16_t)timer >= 0) {
        timer = (uint16_t)(timer - 1u);
        wr16(m, a4 + 0x188u, timer); /* 0x046CAC */
        if ((int16_t)timer >= 0)
            r->d[3] = 2u; /* 0x046CB2 */
    }

    r->a[0] = 0xC1432u; /* 0x046CB4 */
    r->d[0] = rd32(m, a4 + 0x190u);
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[2] = rd32(m, a4 + 0x198u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x46CCCu);
        if (Gl_02D904(m, r) < 0)
            return -1; /* 0x046CC6 */
    } else {
        push_long(m, r, 0x46CD4u);
        if (Gl_029AB2(m, r) < 0)
            return -1; /* 0x046CCE */
    }
    r->a[0] = 0xC141Au; /* 0x046CD4 */
    r->d[5] = rd8(m, a4 + 0x18Au) != 0u; /* 0x046CDA */ /* 0x046CDC */
    r->d[0] = rd32(m, a4 + 0x190u);
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[2] = rd32(m, a4 + 0x198u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x46CF6u);
        if (Gl_02DB44(m, r) < 0)
            return -1; /* 0x046CF0 */
    } else {
        r->d[2] += 0x100u; /* 0x046CF8 */
        push_long(m, r, 0x46D04u);
        if (Gl_029BD8(m, r) < 0)
            return -1; /* 0x046CFE */
    }
    wr16(m, a4 + 0x18Cu, (uint16_t)r->d[0]); /* 0x046D04 */
    wr16(m, a4 + 0x18Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x18Bu, (uint8_t)r->d[4]); /* 0x046D0A */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x182u)); /* 0x046D0E */
    if ((int16_t)r->d[2] < 0) { /* 0x046D12 */
        r->a[7] += 4u; /* 0x046D42 */
        return 0;
    }

    r->a[0] = a4 + 0x1A8u; /* 0x046D14 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Cu); /* 0x046D18 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Eu);
    r->d[5] = rd32(m, a4 + 0x190u);
    r->d[6] = rd32(m, a4 + 0x194u);
    r->d[7] = rd32(m, a4 + 0x198u); /* 0x046D1E */
    if (r->d[7] == 0u) /* 0x046D24 */ /* 0x046D26 */
        return Gl_0306E6(m, r); /* 0x046D28 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16); /* 0x046D2E */
    r->d[2] = set_word(r->d[2], 2u); /* 0x046D30 */
    r->d[3] = set_word(r->d[3], 6u); /* 0x046D34 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x18Bu); /* 0x046D38 */
    return Gl_030446(m, r); /* 0x046D3C */
}

/* ROM 0x009E5E: Load the signed sine component for the low byte of D0. */
static void load_sine(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9F76u; /* 0x009E5E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + 2u * (uint8_t)r->d[0]); /* 0x009E62, 0x009E66, 0x009E6A */
    r->a[7] += 4u; /* 0x009E6C */
}

/* ROM 0x009E4E: Load the signed cosine component for the low byte of D0. */
static void load_cosine(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9EF6u; /* 0x009E4E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + 2u * (uint8_t)r->d[0]); /* 0x009E52, 0x009E56, 0x009E5A */
    r->a[7] += 4u; /* 0x009E5C */
}

/* ROM 0x03C830: Spawn a projectile and set its velocity from the aim angle. */
static int spawn_projectile(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x03C834u); /* 0x03C830 */
    if (Gl_03C61C(m, r) < 0)
        return -1;
    if (r->a[1] == 0u) {
        /* 0x03C642–0x03C648: allocation failure returns straight to our caller. */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a5 = r->a[5];
    int16_t speed_index = (int16_t)(((r->d[4] & 3u) << 4) + rd16(m, a5 - 0x5CF0u)); /* 0x03C834, 0x03C838, 0x03C83A */
    r->d[4] = set_word(r->d[4], rd16(m, 0x03C59Cu + 2u * (uint32_t)(int32_t)speed_index)); /* 0x03C83E */
    if (rd8(m, a5 - 0x34EFu) == 0u) { /* 0x03C844, 0x03C848 */
        wr32(m, r->a[1], 0xFFFFFFFFu); /* 0x03C87A */
        r->a[1] = 0u; /* 0x03C880, 0x03C882 */
    } else {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5]; /* 0x03C84C */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0]; /* 0x03C84E */
        push_long(m, r, 0x03C856u); /* 0x03C850 */
        load_sine(m, r);
        uint32_t x = (uint32_t)((int16_t)r->d[0] * (int16_t)r->d[4]) << 6; /* 0x03C856, 0x03C858 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)(x >> 16); /* 0x03C85A, 0x03C85C */
        wr32(m, r->a[1] + 0x14u, r->d[0]); /* 0x03C85E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1]; /* 0x03C862 */
        push_long(m, r, 0x03C86Au); /* 0x03C864 */
        load_cosine(m, r);
        uint32_t y = (uint32_t)((int16_t)r->d[0] * (int16_t)r->d[4]) << 6; /* 0x03C86A, 0x03C86C */
        r->d[0] = (uint32_t)(int32_t)(int16_t)(y >> 16); /* 0x03C86E, 0x03C870 */
        wr32(m, r->a[1] + 0x18u, r->d[0]); /* 0x03C872, 0x03C876 */
    }
    r->a[7] += 4u; /* 0x03C878 or 0x03C884 */
    return 0;
}

/* ROM 0x046A82: Count down the burst and emit its next projectile. */
static int tick_burst(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x1ACu) - 1u); /* 0x046A82 */
    wr16(m, a4 + 0x1ACu, timer);
    if ((int16_t)timer >= 0) /* 0x046A86 */
        return shadow_frame(m, r, false);

    uint16_t shots = (uint16_t)(rd16(m, a4 + 0x1AEu) - 1u); /* 0x046A8A */
    wr16(m, a4 + 0x1AEu, shots);
    if ((int16_t)shots < 0) { /* 0x046A8E */
        wr32(m, a4 + 0x184u, 0x46B56u); /* 0x046AD2 */
        wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & ~0x10u)); /* 0x046ADA */
        return shadow_frame(m, r, false); /* 0x046AE0 */
    }

    uint16_t delay = rd16(m, r->a[5] - 0x5CF0u); /* 0x046A90 */
    delay >>= 2; /* 0x046A94 */
    delay = (uint16_t)(0u - delay); /* 0x046A96 */
    delay = (uint16_t)(delay + 8u); /* 0x046A98 */
    r->d[0] = set_word(r->d[0], delay);
    wr16(m, a4 + 0x1ACu, delay); /* 0x046A9C */
    r->d[0] = rd32(m, a4 + 0x190u); /* 0x046AA0 */
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[0] += 0x200u; /* 0x046AA6 */
    r->d[1] -= 0x1200u; /* 0x046AAC */
    r->d[4] = 0x70001u; /* 0x046AB2 */
    r->d[5] = set_word(r->d[5], shots); /* 0x046AB8 */
    r->d[5] = set_word(r->d[5], (uint16_t)(shots - 2u)); /* 0x046ABC */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] << 4); /* 0x046ABE */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 0xC0u); /* 0x046AC0 */
    r->a[0] = a4 + 8u; /* 0x046AC4 */
    push_long(m, r, 0x46ACEu); /* 0x046AC8 */
    if (spawn_projectile(m, r) < 0)
        return -1;
    return shadow_frame(m, r, false); /* 0x046ACE */
}

int Gl_046A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if ((rd8(m, a4 + 0x6Cu) & 0x10u) == 0u) /* 0x046A5A */ /* 0x046A60 */
        return shadow_frame(m, r, false);

    wr32(m, a4 + 0x184u, 0x46A82u); /* 0x046A64 */
    wr16(m, a4 + 0x1AEu, 5u); /* 0x046A6C */
    uint16_t delay = rd16(m, r->a[5] - 0x5CF0u); /* 0x046A72 */
    delay >>= 2; /* 0x046A76 */
    delay = (uint16_t)(0u - delay); /* 0x046A78 */
    delay = (uint16_t)(delay + 8u); /* 0x046A7A */
    r->d[0] = set_word(r->d[0], delay);
    wr16(m, a4 + 0x1ACu, delay); /* 0x046A7E */
    return tick_burst(m, r); /* 0x046A82 */
}
