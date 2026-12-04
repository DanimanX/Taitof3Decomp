/* ROM 0x0DCC24: set up the approach state, move the boss and check its state transition. */
#include "bb_auto.h"

/* ROM 0x0DCCB6: load the current round's diagonal speed. */
static void round_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t round = rd16(m, r->a[5] + 0x1C8u);   /* 0x0DCCB6 */
    r->d[0] = set_word(r->d[0], round);
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int16_t)round * 4u); /* 0x0DCCBA */
    r->a[7] += 4u;                                /* 0x0DCCC2: RTS */
}

/* ROM 0x0DDAB8: calculate velocity toward the center and advance the approach phase. */
static int aim_at_center(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    wr8(m, a6, rd8(m, a6) | 4u);                 /* 0x0DDAB8 */
    r->d[0] = 0;                                  /* 0x0DDABC */
    push_long(m, r, 0xA00000u);                   /* 0x0DDABE */
    push_long(m, r, 0x700000u);                   /* 0x0DDAC4 */
    push_long(m, r, rd32(m, a6 + 6u));            /* 0x0DDACA */
    push_long(m, r, rd32(m, a6 + 0xAu));          /* 0x0DDACE */
    push_word(m, r, 0u);                          /* 0x0DDAD2 */
    push_long(m, r, 0u);                          /* 0x0DDAD6 */
    push_long(m, r, 0x0DDAE2u);                   /* 0x0DDADC */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    uint16_t angle = rd16(m, r->a[7] + 4u);       /* 0x0DDAE2 */
    r->a[7] += 0x16u;                             /* 0x0DDAE6 */
    r->d[0] = set_word(r->d[0], angle >> 8);       /* 0x0DDAEA-0x0DDAEC */
    push_word(m, r, (uint16_t)r->d[0]);           /* 0x0DDAF0 */
    push_word(m, r, 0x20u);                       /* 0x0DDAF2 */
    push_long(m, r, 0u);                          /* 0x0DDAF6 */
    push_long(m, r, 0u);                          /* 0x0DDAFC */
    push_long(m, r, 0x0DDB08u);                   /* 0x0DDB02 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u));  /* 0x0DDB08 */
    wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));       /* 0x0DDB0E */
    r->a[7] += 0xCu;                              /* 0x0DDB12 */
    wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DDB16 */
    wr32(m, a6 + 0x26u, 0x0DC668u);              /* 0x0DDB1A */
    wr32(m, a6 + 0x2Au, 0x0DC668u);              /* 0x0DDB22 */
    wr16(m, a6 + 0x2Eu, 0u);                     /* 0x0DDB2A */
    wr16(m, a5 - 0x7D60u, rd16(m, a5 + 0x6F40u)); /* 0x0DDB2E */
    r->a[7] += 4u;                               /* 0x0DDB34 */
    return 0;
}

/* ROM 0x0DDB36: move toward the center or start the arrival timer. */
static void approach_center(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - 0xA0u); /* 0x0DDB36-0x0DDB3A */
    if (dx & 0x8000u)
        dx = (uint16_t)-dx;                       /* 0x0DDB3E-0x0DDB40 */
    r->d[0] = set_word(r->d[0], dx);
    if ((int16_t)dx <= 0x10) {                    /* 0x0DDB42-0x0DDB46 */
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0xAu) - 0x70u); /* 0x0DDB48-0x0DDB4C */
        if (dy & 0x8000u)
            dy = (uint16_t)-dy;                   /* 0x0DDB50-0x0DDB52 */
        r->d[0] = set_word(r->d[0], dy);
        if ((int16_t)dy <= 0x10) {                /* 0x0DDB54-0x0DDB58 */
            wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DDB5A */
            wr16(m, a6 + 0x66u, 0x258u);         /* 0x0DDB5E */
            r->a[7] += 4u;                       /* 0x0DDB64 */
            return;
        }
    }
    r->d[0] = rd32(m, a6 + 0x68u);                /* 0x0DDB66 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0DDB6A */
    r->d[0] = rd32(m, a6 + 0x6Cu);                /* 0x0DDB6E */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + r->d[0]); /* 0x0DDB72 */
    r->a[7] += 4u;                               /* 0x0DDB76 */
}

/* ROM 0x0DDB78: move in a circle and blink near the end of the arrival timer. */
static int circle_center(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x66u) - 1u);
    wr16(m, a6 + 0x66u, timer);                   /* 0x0DDB78 */
    if (timer & 0x8000u) {                        /* 0x0DDB7C */
        /* 0x0DDB7E: 0x0DC7EE reaches Line-A at 0x0DC8E0. */
        return -1;
    }
    if (timer <= 0x78u)                           /* 0x0DDBB4-0x0DDBBA */
        wr8(m, a6, rd8(m, a6) ^ 4u);              /* 0x0DDBBC */
    r->d[0] = rd8(m, a6 + 0x68u);                 /* 0x0DDBC0-0x0DDBC2 */
    push_word(m, r, (uint16_t)r->d[0]);           /* 0x0DDBC6 */
    push_word(m, r, 0x18u);                       /* 0x0DDBC8 */
    push_long(m, r, 0u);                          /* 0x0DDBCC */
    push_long(m, r, 0u);                          /* 0x0DDBD2 */
    push_long(m, r, 0x0DDBDEu);                   /* 0x0DDBD8 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);              /* 0x0DDBDE */
    r->d[1] = rd32(m, r->a[7]);                   /* 0x0DDBE2 */
    r->a[7] += 0xCu;                              /* 0x0DDBE4 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0DDBE8 */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + r->d[1]); /* 0x0DDBEC */
    wr8(m, a6 + 0x68u, rd8(m, a6 + 0x68u) + 1u); /* 0x0DDBF0 */
    r->a[7] += 4u;                               /* 0x0DDBF4 */
    return 0;
}

int Bb_0DCC24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x18u);  /* 0x0DCC24-0x0DCC2A */
    wr16(m, a6 + 0x18u, 0x3535u);                /* 0x0DCC30 */
    wr32(m, r->a[4], 0x0DCC24u);                 /* 0x0DCC36 */
    wr16(m, a6 + 0x16u, 6u);                     /* 0x0DCC3C */
    wr8(m, a6 + 0xEu, 0xAAu);                    /* 0x0DCC42 */
    push_long(m, r, 0x0DCC4Cu);                   /* 0x0DCC48 */
    round_speed(m, r);
    r->d[0] = rd8(m, a6 + 0x70u);                /* 0x0DCC4C-0x0DCC4E */
    push_long(m, r, 0x0DCC58u);                   /* 0x0DCC52 */
    switch (rd32(m, 0x0DCC60u + 4u * r->d[0])) {
    case 0x0DDAB8u:
        if (aim_at_center(m, r) < 0)
            return -1;
        break;
    case 0x0DDB36u:
        approach_center(m, r);
        break;
    case 0x0DDB78u:
        if (circle_center(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    push_long(m, r, 0x0DCC5Eu);                   /* 0x0DCC5A */
    /* ROM 0x0DDBF6: return when the defeat flag is clear. */
    if (rd8(m, a6 + 3u) & 2u) {                  /* 0x0DDBF6-0x0DDBFC */
        /* 0x0DDC00-0x0DDCB6: uncaptured defeat transition. */
        return -1;
    }
    r->a[7] += 4u;                               /* 0x0DDCBA */
    r->a[7] += 4u;                               /* 0x0DCC5E */
    return 0;
}
