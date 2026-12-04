/* ROM 0x0D9DBC: update dash speed, phase and animation and retain the dash handler. */
#include "bb_auto.h"

/* ROM 0x0D9DD0: load twice the indexed horizontal speed into d5. */
static int load_dash_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu); /* 0x0D9DD0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | index;
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)index * 4u); /* 0x0D9DD4 */
    r->d[5] <<= 1;                             /* 0x0D9DDC */
    r->a[7] += 4u;                             /* 0x0D9DDE */
    return 0;
}

/* ROM 0x0D9DE0: move horizontally and reverse facing upon hitting a wall. */
static int move_dash(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], x = rd32(m, a6 + 6u), speed = r->d[5];

    if (rd8(m, a6 + 0x66u) == 0u) {           /* 0x0D9DE0-0x0D9DE4 */
        wr32(m, a6 + 6u, x + speed);          /* 0x0D9DE6 */
        if (rd8(m, a6 + 1u) & 0x04u) {       /* 0x0D9DEA-0x0D9DF0 */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u); /* 0x0D9DF2 */
            wr8(m, a6 + 0x66u, 1u);           /* 0x0D9DF8 */
            wr32(m, a6 + 6u, x);              /* 0x0D9DFE */
        }
    } else {                                   /* 0x0D9E02 */
        wr32(m, a6 + 6u, x - speed);          /* 0x0D9E04 */
        if (rd8(m, a6 + 1u) & 0x08u) {       /* 0x0D9E08-0x0D9E0E */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~1u); /* 0x0D9E10 */
            wr8(m, a6 + 0x66u, 0u);           /* 0x0D9E16 */
            wr32(m, a6 + 6u, x);              /* 0x0D9E1A */
        }
    }
    r->a[7] += 4u;                             /* 0x0D9E1E */
    return 0;
}

/* ROM 0x0D9E6C: move in phase 0, then switch to phase 1 when the timer expires. */
static int dash_phase_zero(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x000D9E70u);              /* 0x0D9E6C */
    move_dash(m, r);
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u); /* 0x0D9E70 */
    wr16(m, a6 + 0x6Eu, timer);
    if (timer & 0x8000u) {                     /* 0x0D9E74 */
        uint8_t phase = (uint8_t)(rd8(m, a6 + 0x70u) + 1u); /* 0x0D9E76 */
        wr8(m, a6 + 0x70u, phase);
        r->d[0] = phase;                       /* 0x0D9E7A-0x0D9E7C */
        wr16(m, a6 + 0x6Eu, rd16(m, 0x000D9E66u + 2u * phase)); /* 0x0D9E80 */
        wr32(m, a6 + 0x26u, 0x000D981Cu);     /* 0x0D9E86 */
        wr32(m, a6 + 0x2Au, 0x000D981Cu);     /* 0x0D9E8E */
        wr16(m, a6 + 0x2Eu, 0u);              /* 0x0D9E94 */
    }
    r->a[7] += 4u;                             /* 0x0D9E98 */
    return 0;
}

/* ROM 0x0D9E9A: move during phase 1 and start phase 2 when the timer expires. */
static int dash_phase_one(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u); /* 0x0D9E9A */

    wr16(m, a6 + 0x6Eu, timer);
    if (timer & 0x8000u) {                     /* 0x0D9E9E */
        uint8_t phase = (uint8_t)(rd8(m, a6 + 0x70u) + 1u); /* 0x0D9EA0 */
        wr8(m, a6 + 0x70u, phase);
        r->d[0] = phase;                       /* 0x0D9EA4-0x0D9EA6 */
        wr16(m, a6 + 0x6Eu, rd16(m, 0x000D9E66u + 2u * phase)); /* 0x0D9EAA */
        wr32(m, a6 + 0x26u, 0x000D983Cu);     /* 0x0D9EB0 */
        wr32(m, a6 + 0x2Au, 0x000D983Cu);     /* 0x0D9EB8 */
        wr16(m, a6 + 0x2Eu, 0u);              /* 0x0D9EBE-0x0D9EC2 */
    } else {
        push_long(m, r, 0x000D9EC8u);          /* 0x0D9EC4 */
        move_dash(m, r);
    }
    r->a[7] += 4u;                             /* 0x0D9EC8 */
    return 0;
}

/* ROM 0x0D9ECA: end phase 2 once the timer expires and restore the normal animation. */
static int dash_phase_two(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u); /* 0x0D9ECA */

    wr16(m, a6 + 0x6Eu, timer);
    if (timer & 0x8000u) {                     /* 0x0D9ECE */
        wr8(m, a6 + 0x6Du, 0u);               /* 0x0D9ED0 */
        wr16(m, a6 + 0x6Eu, 0u);              /* 0x0D9ED4 */
        wr8(m, a6 + 0x70u, 0u);               /* 0x0D9ED8 */
        wr8(m, a6 + 0x71u, rd8(m, a6 + 0x71u) & ~1u); /* 0x0D9EDC */
        wr32(m, a6 + 0x26u, 0x000D97BCu);     /* 0x0D9EE2 */
        wr32(m, a6 + 0x2Au, 0x000D97BCu);     /* 0x0D9EEA */
        wr16(m, a6 + 0x2Eu, 0u);              /* 0x0D9EF0 */
    }
    r->a[7] += 4u;                             /* 0x0D9EF4 */
    return 0;
}

/* ROM 0x0D9E4A: dispatch one dash phase from the ROM function table. */
static int run_dash_phase(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[6] + 0x70u);       /* 0x0D9E4A-0x0D9E4C */
    uint32_t handler = rd32(m, 0x000D9E5Au + 4u * r->d[0]); /* 0x0D9E50 */
    push_long(m, r, 0x000D9E56u);
    switch (handler) {
    case 0x000D9E6Cu: dash_phase_zero(m, r); break;
    case 0x000D9E9Au: dash_phase_one(m, r); break;
    case 0x000D9ECAu: dash_phase_two(m, r); break;
    default: return -1;
    }
                                                /* 0x0D9E56: nop */
    r->a[7] += 4u;                             /* 0x0D9E58 */
    return 0;
}

/* ROM 0x0D9E20: reload the animation for the current dash phase when requested. */
static int reload_dash_animation(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t flags = rd8(m, a6 + 0x71u);

    if (flags & 1u) {                          /* 0x0D9E20-0x0D9E26 */
        r->d[0] = rd8(m, a6 + 0x70u);        /* 0x0D9E28-0x0D9E2A */
        uint32_t animation = rd32(m, 0x000D9F42u + 4u * r->d[0]); /* 0x0D9E2E */
        wr32(m, a6 + 0x26u, animation);
        wr32(m, a6 + 0x2Au, animation);       /* 0x0D9E38 */
        wr16(m, a6 + 0x2Eu, 0u);              /* 0x0D9E3E */
        wr8(m, a6 + 0x71u, flags & ~1u);      /* 0x0D9E42 */
    }
    r->a[7] += 4u;                             /* 0x0D9E48 */
    return 0;
}

int Bb_0D9DBC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000D9DC0u);              /* 0x0D9DBC */
    load_dash_speed(m, r);
    push_long(m, r, 0x000D9DC4u);              /* 0x0D9DC0 */
    if (run_dash_phase(m, r) < 0)
        return -1;
    push_long(m, r, 0x000D9DC8u);              /* 0x0D9DC4 */
    reload_dash_animation(m, r);
    wr32(m, r->a[4], 0x000D9DBCu);            /* 0x0D9DC8 */
    r->a[7] += 4u;                             /* 0x0D9DCE */
    return 0;
}
