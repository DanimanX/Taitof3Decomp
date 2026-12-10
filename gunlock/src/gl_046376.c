/* ROM 0x046376: Advance the shadow's motion script and update its position. */
#include "gl_auto.h"
#include <stdbool.h>
/* ROM 0x0464F4: Integrate shadow motion, test collisions and draw the object. */
static int shadow_frame(const f3mem_t *m, f3regs_t *r, bool integrate_velocity)
{
    uint32_t a4 = r->a[4];
    if (!integrate_velocity && rd8(m, a4 + 0x174u) == 0u) { /* 0x0464F4 */ /* 0x0464F8 */
        r->d[0] = rd32(m, a4 + 0x8u) + rd32(m, a4 + 0x160u);
        r->d[1] = rd32(m, a4 + 0xCu) + rd32(m, a4 + 0x164u);
        r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u);
        wr32(m, a4 + 0x148u, r->d[0]);
        wr32(m, a4 + 0x14Cu, r->d[1]);
        wr32(m, a4 + 0x150u, r->d[2]); /* 0x0464FA–0x046512 */
    } else {
        /* 0x04652C: Add velocity to the three position components. */
        for (unsigned i = 0; i < 3; ++i) {
            r->d[i] = rd32(m, a4 + 0x154u + 4u * i);
            uint32_t component = a4 + 0x148u + 4u * i;
            wr32(m, component, rd32(m, component) + r->d[i]);
        }
    }
    if ((int16_t)rd16(m, a4 + 0x13Au) < 0) /* 0x04653E */ /* 0x046542 */
        goto draw;
    if (rd32(m, a4 + 0x150u) != 0u) /* 0x046546 */ /* 0x04654A */
        goto check_collision;
    if (rd8(m, a4 + 0x142u) != 0u) /* 0x04654E */ /* 0x046552 */
        goto second_hitbox;
    r->d[2] = rd32(m, a4 + 0x148u); /* 0x046554 */
    r->d[4] = rd32(m, a4 + 0x14Cu); /* 0x046558 */
    r->d[3] = r->d[2]; /* 0x04655C */
    r->d[5] = r->d[4]; /* 0x04655E */
    r->d[2] -= 0x1200u; /* 0x046560 */
    r->d[3] += 0x800u; /* 0x046566 */
    r->d[4] -= 0x2800u; /* 0x04656C */
    r->d[5] -= 0x1000u; /* 0x046572 */
    push_long(m, r, 0x4657Eu); /* 0x046578 */
    push_long(m, r, 0x02567Au); /* 0x025676 */
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) /* 0x02567A */
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04657E */
    if ((uint16_t)r->d[1] == 0u) /* 0x046580 */
        goto second_hitbox;
    if (rd8(m, a4 + 0x6Fu) == 0u) { /* 0x046582 */ /* 0x046586 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046588 */
        uint16_t remaining = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x13Au, remaining); /* 0x04658C */
        if ((int16_t)remaining < 0) /* 0x046590 */
            return -1; /* 0x0466E6 (breakup, no capture reaches it yet, not counted). */
        if ((int16_t)remaining <= 0x27)
            return -1; /* 0x0466BE (damage effect, no capture reaches it yet, not counted). */
    }
    if ((int16_t)rd16(m, a4 + 0x140u) < 0) /* 0x0465A0 */ /* 0x0465A4 */
        wr16(m, a4 + 0x140u, 1u); /* 0x0465A6 */

    second_hitbox:
r->d[2] = rd32(m, a4 + 0x148u); /* 0x0465AC */
    r->d[4] = rd32(m, a4 + 0x14Cu); /* 0x0465B0 */
    r->d[3] = r->d[2]; /* 0x0465B4 */
    r->d[5] = r->d[4]; /* 0x0465B6 */
    r->d[2] -= 0x1000u; /* 0x0465B8 */
    r->d[3] += 0x1000u; /* 0x0465BE */
    r->d[4] -= 0x1000u; /* 0x0465C4 */
    r->d[5] += 0x2600u; /* 0x0465CA */
    push_long(m, r, 0x465D6u); /* 0x0465D0 */
    push_long(m, r, 0x02567Au); /* 0x025676 */
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) /* 0x02567A */
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x0465D6 */
    if ((uint16_t)r->d[1] == 0u) /* 0x0465D8 */
        goto check_collision;
    if (rd8(m, a4 + 0x6Fu) == 0u) { /* 0x0465DA */ /* 0x0465DE */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x0465E0 */
        uint16_t remaining = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x13Au, remaining); /* 0x0465E4 */
        if ((int16_t)remaining < 0) /* 0x0465E8 */
            return -1; /* 0x0466E6 (breakup, no capture reaches it yet, not counted). */
        if (rd8(m, a4 + 0x142u) == 0u && (int16_t)remaining <= 0x27)
            return -1; /* 0x0466BE (damage effect, no capture reaches it yet, not counted). */
    }
    if ((int16_t)rd16(m, a4 + 0x140u) < 0) /* 0x0465FE */ /* 0x046602 */
        wr16(m, a4 + 0x140u, 1u); /* 0x046604 */

check_collision:
    r->a[0] = a4 + 0x16Cu; /* 0x04660A */
    push_long(m, r, 0x46614u);
    if (Gl_0307F8(m, r) < 0)
        return -1; /* 0x04660E */
    if ((uint16_t)r->d[1] != 0u) { /* 0x046614 */
        if (rd8(m, a4 + 0x6Fu) == 0u) { /* 0x046616 */ /* 0x04661A */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x04661C */ /* 0x04661E */
            uint16_t remaining = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, remaining); /* 0x046622 */
            if ((int16_t)remaining < 0) /* 0x046626 */
                return -1; /* 0x0466E6 (breakup, no capture reaches it yet, not counted). */
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0) /* 0x04662A */ /* 0x04662E */
            wr16(m, a4 + 0x140u, 1u); /* 0x046630 */
    }

draw:
    r->a[0] = 0xC144Au; /* 0x046636 */
    r->d[3] = 0x2Au; /* 0x04663C */
    if (rd32(m, a4 + 0x150u) != 0u)
        r->d[3] = 0x30u; /* 0x046644 */
    uint16_t timer = rd16(m, a4 + 0x140u); /* 0x046646 */
    if ((int16_t)timer >= 0) {
        timer = (uint16_t)(timer - 1u);
        wr16(m, a4 + 0x140u, timer); /* 0x04664C */
        if ((int16_t)timer >= 0)
            r->d[3] = 2u; /* 0x046652 */
    }

    r->d[5] = rd8(m, a4 + 0x142u) != 0u; /* 0x046654 */ /* 0x046656 */
    r->d[0] = rd32(m, a4 + 0x148u);
    r->d[1] = rd32(m, a4 + 0x14Cu);
    r->d[2] = rd32(m, a4 + 0x150u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x46670u);
        if (Gl_02DB44(m, r) < 0)
            return -1; /* 0x04666A */
    } else {
        push_long(m, r, 0x4667Eu);
        if (Gl_029BD8(m, r) < 0)
            return -1; /* 0x046678 */
    }
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]); /* 0x04667E */
    wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]); /* 0x046684 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x13Au)); /* 0x046688 */
    if ((int16_t)r->d[2] < 0) { /* 0x04668C */
        r->a[7] += 4u; /* 0x0466BC */
        return 0;
    }

    r->a[0] = a4 + 0x16Cu; /* 0x04668E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u); /* 0x046692 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[5] = rd32(m, a4 + 0x148u);
    r->d[6] = rd32(m, a4 + 0x14Cu);
    r->d[7] = rd32(m, a4 + 0x150u); /* 0x046698 */
    if (r->d[7] == 0u) /* 0x04669E */ /* 0x0466A0 */
        return Gl_0306E6(m, r); /* 0x0466A2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16); /* 0x0466A8 */
    r->d[2] = set_word(r->d[2], 2u); /* 0x0466AA */
    r->d[3] = set_word(r->d[3], 6u); /* 0x0466AE */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x143u); /* 0x0466B2 */
    return Gl_030446(m, r); /* 0x0466B6 */
}


int Gl_046376(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x170u) - 1u); /* 0x046376 */
    wr16(m, a4 + 0x170u, timer);

    if ((int16_t)timer < 0) { /* 0x04637A */
        r->a[0] = rd32(m, a4 + 0x17Cu); /* 0x04637C */
        uint16_t command;
        for (;;) {
            command = rd16(m, r->a[0]); /* 0x046380 */
            r->a[0] += 2u;
            r->d[0] = set_word(r->d[0], command);
            if ((int16_t)command >= 0) /* 0x046382 */
                break;
            if ((int8_t)command < 0) { /* 0x046384 */ /* 0x046386 */
                wr32(m, a4 + 0x13Cu, 0x464F4u); /* 0x046456 */
                wr16(m, a4 + 0x138u, 1u); /* 0x04645E */
                wr32(m, a4 + 0x154u, 0u); /* 0x046464 */
                wr32(m, a4 + 0x158u, 0u); /* 0x046468 */
                wr32(m, a4 + 0x15Cu, 0u); /* 0x04646C */
                wr32(m, a4 + 0x160u, 0x4C00u); /* 0x046470 */
                wr32(m, a4 + 0x164u, 0xFFFFB000u); /* 0x046478 */
                wr32(m, a4 + 0x168u, 0xFFFFE000u); /* 0x046480 */
                return shadow_frame(m, r, false); /* 0x046488 */
            }
            if ((int16_t)rd16(m, a4 + 0xF2u) >= 0) { /* 0x04638A / 0x04638E */
                continue;
            }
            /* 0x0B562A (sound dispatch, no capture reaches it yet, not counted). */
            return -1; /* 0x046390 */ /* 0x046394 */ /* 0x046396 */ /* 0x04639C */ /* 0x04639E */
        }

        wr16(m, a4 + 0x170u, command); /* 0x0463A0 */
        wr16(m, a4 + 0x178u, rd16(m, r->a[0])); /* 0x0463A4 */
        r->a[0] += 2u;
        uint16_t angle = rd16(m, r->a[0]); /* 0x0463A8 */
        r->a[0] += 2u;
        uint16_t even_angle = angle & 0xFFFEu; /* 0x0463AA */
        if (angle & 1u) /* 0x0463AE */
            wr16(m, a4 + 0x176u, even_angle); /* 0x0463B0 */
        wr8(m, a4 + 0x175u, (uint8_t)(even_angle >> 8)); /* 0x0463B4 */ /* 0x0463B6 */
        wr16(m, a4 + 0x17Au, rd16(m, r->a[0])); /* 0x0463BA */
        r->a[0] += 2u;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]); /* 0x0463BE */ /* 0x0463C0 */
        r->a[0] += 2u;
        wr32(m, a4 + 0x15Cu, r->d[0]); /* 0x0463C2 */
        wr32(m, a4 + 0x17Cu, r->a[0]); /* 0x0463C6 */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x176u)); /* 0x0463CA */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x178u)); /* 0x0463CE */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x175u); /* 0x0463D2 */
    push_long(m, r, 0x463DCu); /* 0x0463D6 */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x176u, (uint16_t)r->d[0]); /* 0x0463DC */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x176u); /* 0x0463E0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x17Au)); /* 0x0463E4 */
    push_long(m, r, 0x463EEu); /* 0x0463E8 */
    if (Gl_04B638(m, r) < 0)
        return -1;

    r->d[0] -= rd32(m, a4 + 0x154u); /* 0x0463EE */
    r->d[1] -= rd32(m, a4 + 0x158u); /* 0x0463F2 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4); /* 0x0463F6 */ /* 0x0463F8 */
    wr32(m, a4 + 0x154u, rd32(m, a4 + 0x154u) + r->d[0]); /* 0x0463FA */
    wr32(m, a4 + 0x158u, rd32(m, a4 + 0x158u) + r->d[1]); /* 0x0463FE */
    r->d[0] = rd32(m, a4 + 0x154u); /* 0x046402 */
    r->d[1] = rd32(m, a4 + 0x158u);
    r->d[2] = rd32(m, a4 + 0x15Cu);
    uint32_t x = rd32(m, a4 + 0x160u) + r->d[0]; /* 0x046408 */
    wr32(m, a4 + 0x160u, x);
    wr32(m, a4 + 0x164u, rd32(m, a4 + 0x164u) + r->d[1]); /* 0x04640C */
    if ((int32_t)x <= 0x4C00) { /* 0x046410 */ /* 0x046418 */
        wr32(m, a4 + 0x160u, 0x4C00u); /* 0x04641A */
        if ((int32_t)rd32(m, a4 + 0x158u) < 0 && /* 0x046422 */ /* 0x046426 */
            (int32_t)rd32(m, a4 + 0x164u) < -0x5000) /* 0x046428 */ /* 0x046430 */
            wr32(m, a4 + 0x164u, 0xFFFFB000u); /* 0x046432 */
    }
    uint32_t z = rd32(m, a4 + 0x168u) + r->d[2]; /* 0x04643A */
    wr32(m, a4 + 0x168u, z);
    if ((int32_t)z < -0x2000) /* 0x04643E */ /* 0x046446 */
        wr32(m, a4 + 0x168u, 0xFFFFE000u); /* 0x04644A */
    return shadow_frame(m, r, false); /* 0x046452 */
}
