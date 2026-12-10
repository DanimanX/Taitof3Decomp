/* ROM 0x046B26: Ease the shadow's vertical offset back to its resting value. */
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

int Gl_046B26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x1ACu) - 1u); /* 0x046B26 */
    wr16(m, a4 + 0x1ACu, timer);
    if ((int16_t)timer < 0) { /* 0x046B2A */
        wr32(m, a4 + 0x184u, 0x46B56u); /* 0x046B40 */
        wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & ~0x40u)); /* 0x046B48 */
        wr32(m, a4 + 0x2D0u, 0x1000u); /* 0x046B4E */
        return shadow_frame(m, r, false); /* 0x046B56 */
    }

    uint32_t y = rd32(m, a4 + 0x2D0u); /* 0x046B2C */
    r->d[0] = y - 0x1000u; /* 0x046B30 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3); /* 0x046B36 */
    wr32(m, a4 + 0x2D0u, y - r->d[0]); /* 0x046B38 */
    return shadow_frame(m, r, false); /* 0x046B3C */
}
