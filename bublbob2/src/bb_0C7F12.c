/* ROM 0x0C7F12: Follow the parent with the offset and animation selected by its state. */
#include "bb_auto.h"

/* ROM 0x0C7F6E: Place the effect twelve pixels below its parent. */
static int offset_below(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[6] + 6u, rd16(m, r->a[6] + 6u) + 0u); /* 0x0C7F6E */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) + 0xCu); /* 0x0C7F74 */
    r->a[7] += 4u; /* 0x0C7F7A */
    return 0;
}

/* 0x0C7F7C: Offset the effect ten pixels sideways and seven pixels down. */
static int offset_near(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0xFFF6u); /* 0x0C7F7C */
    r->d[1] = set_word(r->d[1], 7u); /* 0x0C7F80 */
    wr8(m, r->a[6] + 3u, rd8(m, r->a[6] + 3u) & ~1u); /* 0x0C7F84 */
    if (rd8(m, r->a[0] + 0x60u) != 0u) { /* 0x0C7F8A–0x0C7F8E */
        wr8(m, r->a[6] + 3u, rd8(m, r->a[6] + 3u) | 1u); /* 0x0C7F90 */
        r->d[0] = set_word(r->d[0], 0u - (uint16_t)r->d[0]); /* 0x0C7F96 */
    }
    wr16(m, r->a[6] + 6u, rd16(m, r->a[6] + 6u) + (uint16_t)r->d[0]); /* 0x0C7F98 */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) + (uint16_t)r->d[1]); /* 0x0C7F9C */
    r->a[7] += 4u; /* 0x0C7FA0 */
    return 0;
}

/* 0x0C7FA2: Offset the effect nineteen pixels sideways. */
static int offset_far(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0xFFEDu); /* 0x0C7FA2 */
    r->d[1] = set_word(r->d[1], 0u); /* 0x0C7FA6 */
    wr8(m, r->a[6] + 3u, rd8(m, r->a[6] + 3u) & ~1u); /* 0x0C7FAA */
    if (rd8(m, r->a[0] + 0x60u) != 0u) { /* 0x0C7FB0–0x0C7FB4 */
        wr8(m, r->a[6] + 3u, rd8(m, r->a[6] + 3u) | 1u); /* 0x0C7FB6 */
        r->d[0] = set_word(r->d[0], 0u - (uint16_t)r->d[0]); /* 0x0C7FBC */
    }
    wr16(m, r->a[6] + 6u, rd16(m, r->a[6] + 6u) + (uint16_t)r->d[0]); /* 0x0C7FBE */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) + (uint16_t)r->d[1]); /* 0x0C7FC2 */
    r->a[7] += 4u; /* 0x0C7FC6 */
    return 0;
}

/* 0x0C7FC8: Clear the effect visibility bit. */
static int hide_effect(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[6], rd8(m, r->a[6]) & ~4u); /* 0x0C7FC8 */
    r->a[7] += 4u; /* 0x0C7FCC */
    return 0;
}

/* ROM 0x0C7FCE: Reset the following effect animation when the parent changes state. */
static int update_animation(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], parent = r->a[0];
    uint8_t state = rd8(m, parent + 0x61u);
    r->d[0] = rd8(m, effect + 0x23u); /* 0x0C7FCE–0x0C7FD0 */
    if (r->d[0] != state) { /* 0x0C7FD4–0x0C7FD8 */
        wr8(m, effect + 0x23u, state); /* 0x0C7FDA */
        r->d[0] = rd8(m, parent + 0x61u); /* 0x0C7FE0–0x0C7FE2 */
        wr32(m, effect + 0x38u, rd32(m, 0x0C7FFCu + r->d[0] * 4u)); /* 0x0C7FE6–0x0C7FEE */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C7FF0 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C7FF6 */
    }
    r->a[7] += 4u; /* 0x0C7FFA */
    return 0;
}

int Bb_0C7F12(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0107u); /* 0x0C7F12 */
    wr8(m, r->a[6], rd8(m, r->a[6]) | 4u); /* 0x0C7F16 */
    r->a[0] = rd32(m, r->a[6] + 0x30u); /* 0x0C7F1A */
    wr16(m, r->a[6] + 6u, rd16(m, r->a[0] + 6u)); /* 0x0C7F1E */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[0] + 0xAu)); /* 0x0C7F24 */
    r->d[0] = 0u; /* 0x0C7F2A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0] + 0x61u)); /* 0x0C7F2C */
    push_long(m, r, 0x0C7F36u); /* 0x0C7F30 */
    switch (rd32(m, 0x0C7F5Eu + r->d[0] * 4u)) {
    case 0x0C7F6Eu:
        offset_below(m, r);
        break;
    case 0x0C7F7Cu:
        offset_near(m, r);
        break;
    case 0x0C7FA2u:
        offset_far(m, r);
        break;
    case 0x0C7FC8u:
        hide_effect(m, r);
        break;
    default:
        return -1;
    }
    /* 0x0C7F36 nop */
    push_long(m, r, 0x0C7F3Cu); /* 0x0C7F38 */
    if (update_animation(m, r) < 0)
        return -1;
    push_long(m, r, r->a[6]); /* 0x0C7F3C */
    push_long(m, r, 0x0C7F44u); /* 0x0C7F3E */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C7F44 */
    if ((rd8(m, r->a[0]) & 0x80u) != 0u) { /* 0x0C7F48–0x0C7F4C */
        if (rd16(m, r->a[0] + 0x3Eu) != 0u) /* 0x0C7F4E–0x0C7F54 */
            goto out;
    }
    wr32(m, r->a[6], 0u); /* 0x0C7F56 */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C7F58 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C7F5C */
    return 0;
}
