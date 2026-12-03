/* ROM 0x0C232C: update the enemy's tracking, movement and attack state. */
#include "bb_auto.h"

/* ROM 0x0C2380: load the horizontal speed selected by the enemy's index. */
static void load_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu);                /* 0x0C2380 */
    r->d[0] = set_word(r->d[0], index);
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)((int16_t)index * 4)); /* 0x0C2384 */
    r->a[7] += 4u;                                           /* 0x0C238C */
}

/* ROM 0x0C23FE: turn away from a wall and undo one step into it. */
static void back_away_from_wall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t flags = rd8(m, enemy + 1u);
    if (flags & 4u) {                                        /* 0x0C23FE-0x0C2404 */
        wr32(m, enemy + 6u, rd32(m, enemy + 6u) - r->d[5]);  /* 0x0C2406 */
    } else if (flags & 8u) {                                 /* 0x0C2416-0x0C241C */
        wr32(m, enemy + 6u, rd32(m, enemy + 6u) + r->d[5]);  /* 0x0C241E */
    }
    if (flags & 0xCu) {
        wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) ^ 1u);  /* 0x0C240A / 0x0C2422 */
        wr8(m, enemy + 0x6Cu, rd8(m, enemy + 0x6Cu) + 1u);  /* 0x0C2410 / 0x0C2428 */
    }
    r->a[7] += 4u;                                           /* 0x0C2414 / 0x0C242C */
}

/* ROM 0x0C2436: enter the wall and map checks directly, bypassing 0x0C242E. */
static void probe_floor(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t facing = rd8(m, enemy + 0x68u);                   /* 0x0C2436-0x0C243A */
    if (rd8(m, enemy + 1u) & (facing ? 8u : 4u)) {           /* 0x0C243E / 0x0C24A0 */
        wr8(m, enemy + 0x68u, facing ^ 1u);                  /* 0x0C2446 / 0x0C24A8 */
        wr8(m, enemy + 0x6Cu, rd8(m, enemy + 0x6Cu) + 1u);  /* 0x0C244C / 0x0C24AE */
    } else {
        uint8_t cooldown = rd8(m, enemy + 0x6Eu);             /* 0x0C2452 / 0x0C24B4 */
        if (cooldown != 0u) {
            wr8(m, enemy + 0x6Eu, cooldown - 1u);            /* 0x0C2500 */
        } else {
            uint16_t column = (rd16(m, enemy + 6u) >> 3) - 2u; /* 0x0C245A-0x0C2462 / 0x0C24BA-0x0C24C2 */
            uint16_t row = (rd16(m, enemy + 0xAu) >> 3) - 1u;  /* 0x0C2464-0x0C246C / 0x0C24C4-0x0C24CC */
            uint16_t index = row * 0x24u + column;
            /* 0x0C246E-0x0C2484 / 0x0C24CE-0x0C24E4: inline map lookup via 0x002160. */
            uint8_t cell = rd8(m, r->a[5] - 0xAD8u + (uint32_t)(int32_t)(int16_t)index);
            r->d[0] = set_word(r->d[0], cell);
            if (cell != 0u || !(rd8(m, enemy + 2u) & 2u)) {  /* 0x0C2486-0x0C2490 / 0x0C24E6-0x0C24F0 */
                wr8(m, enemy + 0x70u, 1u);                  /* 0x0C2492 / 0x0C24F2 */
                wr8(m, enemy + 0x6Eu, 10u);                 /* 0x0C2498 / 0x0C24F8 */
            }
        }
    }
    r->a[7] += 4u;                                           /* 0x0C2450 / 0x0C2490 / 0x0C249E / 0x0C24B2 / 0x0C24F0 / 0x0C24FE / 0x0C2504 */
}

/* ROM 0x0C2714: clear the active attack when the enemy's hit flag is set. */
static void clear_interrupted_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Du) && (rd8(m, enemy + 2u) & 0x80u)) /* 0x0C2714-0x0C2720 */
        wr8(m, enemy + 0x6Du, 0u);                            /* 0x0C2722 */
    r->a[7] += 4u;                                            /* 0x0C2726 */
}

int Bb_0C232C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) & ~0x18u);          /* 0x0C232C / 0x0C2332 */
    if (rd8(m, enemy + 0x6Du) != 0u) {                        /* 0x0C2338-0x0C233C */
        push_long(m, r, 0x000C236Eu);                        /* 0x0C236A */
        if (Bb_0C269E(m, r) < 0)
            return -1;
        push_long(m, r, 0x000C2372u);                        /* 0x0C236E */
        clear_interrupted_attack(m, r);
        r->a[7] += 4u;                                       /* 0x0C2372 */
        return 0;
    }

    push_long(m, r, 0x000C2342u);                            /* 0x0C233E */
    if (Bb_0C23B2(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C2346u);                            /* 0x0C2342 */
    load_speed(m, r);
    r->d[0] = rd8(m, enemy + 0x6Fu);                         /* 0x0C2346-0x0C2348 */
    push_long(m, r, 0x000C2352u);                            /* 0x0C234C */
    switch (rd32(m, 0x000C2374u + r->d[0] * 4u)) {
    case 0x000C242Eu:
        if (Bb_0C242E(m, r) < 0)
            return -1;
        break;
    case 0x000C23FEu:
        back_away_from_wall(m, r);
        break;
    case 0x000C2436u:
        probe_floor(m, r);
        break;
    default:
        return -1;
    }
    /* 0x0C2352 nop */
    push_long(m, r, 0x000C2358u);                            /* 0x0C2354 */
    if (Bb_0C238E(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x000C232Cu);                           /* 0x0C2358 */
    push_long(m, r, 0x000C2362u);                            /* 0x0C235E */
    if (Bb_0C2756(m, r) < 0)
        return -1;
    return Bb_0C260A(m, r);                                  /* 0x0C2362 */
}
