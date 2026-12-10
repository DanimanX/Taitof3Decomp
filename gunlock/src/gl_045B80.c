/* ROM 0x045B80: Advance the shadow's motion script and update its position. */
#include "gl_auto.h"

int Gl_045B80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x128u) - 1u); /* 0x045B80 */
    wr16(m, a4 + 0x128u, timer);

    if ((int16_t)timer < 0) { /* 0x045B84 */
        r->a[0] = rd32(m, a4 + 0x134u); /* 0x045B86 */
        uint16_t command;
        for (;;) {
            command = rd16(m, r->a[0]); /* 0x045B8A */
            r->a[0] += 2u;
            r->d[0] = set_word(r->d[0], command);
            if ((int16_t)command >= 0) /* 0x045B8C */
                break;
            if ((int8_t)command < 0) { /* 0x045B8E */ /* 0x045B90 */
                wr32(m, a4 + 0xF4u, 0x45CF8u); /* 0x045C5A */
                wr16(m, a4 + 0xF0u, 1u); /* 0x045C62 */
                wr32(m, a4 + 0x10Cu, 0u); /* 0x045C68 */
                wr32(m, a4 + 0x110u, 0u); /* 0x045C6C */
                wr32(m, a4 + 0x114u, 0u); /* 0x045C70 */
                wr32(m, a4 + 0x118u, 0xFFFFB400u); /* 0x045C74 */
                wr32(m, a4 + 0x11Cu, 0xFFFFB000u); /* 0x045C7C */
                wr32(m, a4 + 0x120u, 0xFFFFE000u); /* 0x045C84 */
                return Gl_045CF8(m, r); /* 0x045C8C */
            }
            /* 0x0B562A (sound dispatch, no capture reaches it yet, not counted). */
            return -1; /* 0x045B94 */ /* 0x045B98 */ /* 0x045B9A */ /* 0x045BA0 */ /* 0x045BA2 */
        }

        wr16(m, a4 + 0x128u, command); /* 0x045BA4 */
        wr16(m, a4 + 0x130u, rd16(m, r->a[0])); /* 0x045BA8 */
        r->a[0] += 2u;
        uint16_t angle = rd16(m, r->a[0]); /* 0x045BAC */
        r->a[0] += 2u;
        uint16_t even_angle = angle & 0xFFFEu; /* 0x045BAE */
        if (angle & 1u) /* 0x045BB2 */
            wr16(m, a4 + 0x12Eu, even_angle); /* 0x045BB4 */
        wr8(m, a4 + 0x12Du, (uint8_t)(even_angle >> 8)); /* 0x045BB8 */ /* 0x045BBA */
        wr16(m, a4 + 0x132u, rd16(m, r->a[0])); /* 0x045BBE */
        r->a[0] += 2u;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]); /* 0x045BC2 */ /* 0x045BC4 */
        r->a[0] += 2u;
        wr32(m, a4 + 0x114u, r->d[0]); /* 0x045BC6 */
        wr32(m, a4 + 0x134u, r->a[0]); /* 0x045BCA */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x12Eu)); /* 0x045BCE */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x130u)); /* 0x045BD2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x12Du); /* 0x045BD6 */
    push_long(m, r, 0x45BE0u); /* 0x045BDA */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x12Eu, (uint16_t)r->d[0]); /* 0x045BE0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x12Eu); /* 0x045BE4 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x132u)); /* 0x045BE8 */
    push_long(m, r, 0x45BF2u); /* 0x045BEC */
    if (Gl_04B638(m, r) < 0)
        return -1;

    r->d[0] -= rd32(m, a4 + 0x10Cu); /* 0x045BF2 */
    r->d[1] -= rd32(m, a4 + 0x110u); /* 0x045BF6 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4); /* 0x045BFA */ /* 0x045BFC */
    wr32(m, a4 + 0x10Cu, rd32(m, a4 + 0x10Cu) + r->d[0]); /* 0x045BFE */
    wr32(m, a4 + 0x110u, rd32(m, a4 + 0x110u) + r->d[1]); /* 0x045C02 */
    r->d[0] = rd32(m, a4 + 0x10Cu); /* 0x045C06 */
    r->d[1] = rd32(m, a4 + 0x110u);
    r->d[2] = rd32(m, a4 + 0x114u);
    uint32_t x = rd32(m, a4 + 0x118u) + r->d[0]; /* 0x045C0C */
    wr32(m, a4 + 0x118u, x);
    wr32(m, a4 + 0x11Cu, rd32(m, a4 + 0x11Cu) + r->d[1]); /* 0x045C10 */
    if ((int32_t)x >= -0x4C00) { /* 0x045C14 */ /* 0x045C1C */
        wr32(m, a4 + 0x118u, 0xFFFFB400u); /* 0x045C1E */
        if ((int32_t)rd32(m, a4 + 0x110u) < 0 && /* 0x045C26 */ /* 0x045C2A */
            (int32_t)rd32(m, a4 + 0x11Cu) < -0x5000) /* 0x045C2C */ /* 0x045C34 */
            wr32(m, a4 + 0x11Cu, 0xFFFFB000u); /* 0x045C36 */
    }
    uint32_t z = rd32(m, a4 + 0x120u) + r->d[2]; /* 0x045C3E */
    wr32(m, a4 + 0x120u, z);
    if ((int32_t)z < -0x2000) /* 0x045C42 */ /* 0x045C4A */
        wr32(m, a4 + 0x120u, 0xFFFFE000u); /* 0x045C4E */
    return Gl_045CF8(m, r); /* 0x045C56 */
}
