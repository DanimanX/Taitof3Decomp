/* ROM 0x0904E0: Pick a target for each of two offset positions and store both pointers. */
#include "gl_auto.h"

/* ROM 0x03A8F0: Select the active target, using distance when both targets are active. */
static int select_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t mode = rd8(m, a5 - 0x34EEu); /* 0x03A8F0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | mode;
    if ((mode & 2u) == 0u) { /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu; /* 0x03A92A */
        r->a[7] += 4u; /* 0x03A92E */
        return 0;
    }
    if ((mode & 1u) == 0u) { /* 0x03A8FC..0x03A900 */
        r->a[1] = a5 - 0x33ECu; /* 0x03A930 */
        r->a[7] += 4u; /* 0x03A934 */
        return 0;
    }

    push_long(m, r, r->d[1]); /* 0x03A902 */
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u); /* 0x03A906 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x03A912u); /* 0x03A90C */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]); /* 0x03A912 */
    r->d[0] = rd32(m, r->a[7]); /* 0x03A914 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u); /* 0x03A918 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x03A924u); /* 0x03A91E */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) { /* 0x03A924..0x03A926 */
        r->a[1] = a5 - 0x33ECu; /* 0x03A930 */
    } else {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]); /* 0x03A928 */
        r->a[1] = a5 - 0x34ECu; /* 0x03A92A */
    }
    r->a[7] += 4u; /* 0x03A92E / 0x03A934 */
    return 0;
}

int Gl_0904E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 8u) - 0x3700u; /* 0x0904E0 / 0x0904E8 */
    r->d[1] = rd32(m, a4 + 0xCu) + 0x1900u; /* 0x0904E4 / 0x0904EE */
    push_long(m, r, 0x0904FAu); /* 0x0904F4 */
    if (select_target(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x160u, r->a[1]); /* 0x0904FA */

    r->d[0] = rd32(m, a4 + 8u) + 0x3700u; /* 0x0904FE / 0x090506 */
    r->d[1] = rd32(m, a4 + 0xCu) + 0x1900u; /* 0x090502 / 0x09050C */
    push_long(m, r, 0x090518u); /* 0x090512 */
    if (select_target(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x164u, r->a[1]); /* 0x090518 */
    r->a[7] += 4u; /* 0x09051C */
    return 0;
}
