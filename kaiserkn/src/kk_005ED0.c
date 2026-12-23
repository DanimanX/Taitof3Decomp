/* ROM 0x005ED0: on hit frames 2 and 3 of a throw script, spawn the impact effect once and apply the damage. */
#include "kk_auto.h"

/* Play sound `id` through 0x007C16, preserving D0 (movem.l d0 around the call). */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], id);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x04D7D6: play sound 0x1ED, then fall into the effect spawner 0x04D7E2. */
static int impact_effect(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x01EDu);                                   /* 0x04D7D6 */
    push_long(m, r, 0x04D7E0u);                                 /* 0x04D7DA */
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u)                     /* 0x096D0A..0x096D0E */
        || (rd8(m, r->a[5] + 0x3156u) & 0x40u)) {               /* 0x096D10..0x096D16 */
        if (Kk_096D1A(m, r) < 0)
            return -1;
    } else {
        r->a[7] += 4u;                                          /* 0x096D18 */
    }
    r->a[7] += 2u;                                              /* 0x04D7E0 */
    return Kk_04D7E2(m, r);                                     /* 0x04D7E2 */
}

int Kk_005ED0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5];
    uint16_t dx;

    if (rd8(m, r->a[2] + 3u) & 1u)                                   /* 0x005ED0..0x005ED6: already done */
        goto done;
    if ((int8_t)rd8(m, a4 + 6u) < 2 || (int8_t)rd8(m, a4 + 6u) >= 4) /* 0x005EDA..0x005EEA */
        goto done;

    r->d[0] = set_word(r->d[0], rd8(m, a3 + 0x84u) & 1u);       /* 0x005EEE..0x005EF2 */
    r->d[0] = (r->d[0] << 16)                                   /* 0x005EF6 */
            | (uint16_t)(rd16(m, a3 + 0x14u) - 6u + 0x10u);     /* 0x005EF8..0x005EFE */
    dx = rd16(m, r->a[2] + 0xB0u);                                   /* 0x005F02 */
    if (dx == 0u) {                                             /* 0x005F06 */
        dx = rd16(m, r->a[2] + 0xAEu);                               /* 0x005F08..0x005F0C */
    } else {
        if (!(rd8(m, r->a[2] + 0xCu) & 1u))                          /* 0x005F0E..0x005F14 */
            dx = (uint16_t)-dx;                                 /* 0x005F16 */
        dx = (uint16_t)(dx + rd16(m, r->a[2] + 4u));                 /* 0x005F18 */
    }
    r->d[2] = set_word(r->d[2], dx);
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0xB2u));           /* 0x005F1C */
    push_long(m, r, r->a[1]);                                   /* 0x005F20 */
    push_long(m, r, 0x005F2Au);                                 /* 0x005F24 */
    if (Kk_03D3EE(m, r) < 0)
        return -1;
    r->a[1] = rd32(m, r->a[7]);                                 /* 0x005F2A */
    r->a[7] += 4u;
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 1u);                      /* 0x005F2E */
    if (play_sound(m, r, 0x00D6u, 0x005F42u) < 0)               /* 0x005F34..0x005F42 */
        return -1;
    push_long(m, r, 0x005F4Au);                                 /* 0x005F46 */
    if (Kk_007BC2(m, r) < 0)
        return -1;

    if (rd8(m, a4 + 6u) == 3u) {                                /* 0x005F4A..0x005F50: heavy impact */
        wr16(m, a5 + 0x6166u, 0x20u);                           /* 0x005F52 */
        r->d[0] = 0u;                                           /* 0x005F58 */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0xAEu));       /* 0x005F5A */
        push_long(m, r, r->a[1]);                               /* 0x005F5E */
        push_long(m, r, 0x005F68u);                             /* 0x005F62 */
        if (impact_effect(m, r) < 0)
            return -1;
        r->a[1] = rd32(m, r->a[7]);                             /* 0x005F68 */
        r->a[7] += 4u;
        if (play_sound(m, r, 0x00B4u, 0x005F7Au) < 0)           /* 0x005F6C..0x005F7A */
            return -1;
    }

    r->a[0] = a4;                                               /* 0x005F7E */
    push_long(m, r, r->a[1]);                                   /* 0x005F80 */
    r->a[1] = rd32(m, r->a[2] + 0x6Cu);                              /* 0x005F84 */
    push_long(m, r, 0x005F8Eu);                                 /* 0x005F88 */
    if (Kk_03CF3E(m, r) < 0)
        return -1;
    r->a[1] = rd32(m, r->a[7]);                                 /* 0x005F8E */
    r->a[7] += 4u;
    if (rd16(m, a3 + 0x60u) & 0x8000u) {                        /* 0x005F92..0x005F96: opponent is out */
        wr8(m, a5 + 0x139Au, 0xFFu);                            /* 0x005F98 */
        wr16(m, r->a[2] + 0x64u, 0x1Eu);                             /* 0x005F9C */
    }
done:
    r->a[7] += 4u;                                              /* 0x005FA2 */
    return 0;
}
