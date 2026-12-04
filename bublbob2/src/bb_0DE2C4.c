/* ROM 0x0DE2C4: tail branch to the shot and cooldown state handler. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch shot descriptor 0 with no optional words. */
static int spawn_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu);                       /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                      /* 0x042698 */
    r->d[0] = set_word(r->d[0], rd16(m, sp + 4u));   /* 0x04269C */
    uint32_t descriptor = 0x0426DEu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u; /* 0x0426A0 */
    r->a[0] = descriptor + 4u;                       /* 0x0426A4 */
    r->a[1] = rd32(m, descriptor);
    r->d[1] = rd32(m, sp + 14u);                     /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                     /* 0x0426AA */
    r->a[2] = sp + 20u;                              /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);             /* 0x0426B2 */
    uint16_t extras = rd16(m, sp + 18u);            /* 0x0426B6 */
    r->d[3] = set_word(r->d[3], extras - 1u);        /* 0x0426B8 */
    if (extras != 0u || rd32(m, r->a[0]) != 0x0C3C58u) /* 0x0426BA, 0x0426D2 */
        return -1;
    push_long(m, r, r->a[6]);                        /* 0x0426C8 */
    push_long(m, r, r->a[1]);                        /* 0x0426CA */
    push_long(m, r, r->d[1]);                        /* 0x0426CC */
    push_long(m, r, r->d[2]);                        /* 0x0426CE */
    push_word(m, r, (uint16_t)r->d[0]);              /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                      /* 0x0426D2 */
    if (Bb_0C3C58(m, r) < 0)
        return -1;
    r->a[7] += 0x12u;                                /* 0x0426D6 */
    for (unsigned i = 0; i < 5u; ++i)                /* 0x0426D8 */
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = rd32(m, r->a[7] + 20u + 4u * i);
    r->a[6] = rd32(m, r->a[7] + 32u);
    r->a[7] = sp + 4u;                               /* 0x0426DC */
    return 0;
}

/* ROM 0x0DE44C: check the cooldown and target position, then start a shot. */
static int try_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x61u) & 4u)                 /* 0x0DE44C-0x0DE452 */
        goto out;
    uint16_t cooldown = rd16(m, enemy + 0x62u) - 1u;
    wr16(m, enemy + 0x62u, cooldown);               /* 0x0DE456 */
    if ((int16_t)cooldown >= 0)                     /* 0x0DE45A */
        goto out;
    r->d[0] = set_word(r->d[0], rd16(m, enemy + 0x78u)); /* 0x0DE45C */
    wr16(m, enemy + 0x62u, (uint16_t)r->d[0]);      /* 0x0DE460 */
    r->a[0] = rd32(m, enemy + 0x7Cu);               /* 0x0DE464 */
    uint16_t dx = rd16(m, r->a[0] + 6u) - rd16(m, enemy + 6u); /* 0x0DE468-0x0DE46C */
    uint16_t dy = rd16(m, r->a[0] + 0xAu) - rd16(m, enemy + 0xAu); /* 0x0DE470-0x0DE474 */
    r->d[0] = set_word(r->d[0], dx);
    r->d[1] = set_word(r->d[1], dy);
    if ((int16_t)dy < 0 || dy > 0x50u)              /* 0x0DE478-0x0DE480 */
        goto out;
    if (rd8(m, enemy + 3u) & 1u) {                  /* 0x0DE482-0x0DE488 */
        dx = (uint16_t)(0u - dx);                    /* 0x0DE48A */
        r->d[0] = set_word(r->d[0], dx);
    }
    if ((int16_t)dx < 0x50 || (int16_t)dx > 0xF0)   /* 0x0DE48C-0x0DE496 */
        goto out;
    wr8(m, enemy, rd8(m, enemy) | 4u);              /* 0x0DE498 */
    push_word(m, r, 0u);                             /* 0x0DE49C */
    push_long(m, r, rd32(m, enemy + 6u));           /* 0x0DE4A0 */
    push_long(m, r, rd32(m, enemy + 0xAu));         /* 0x0DE4A4 */
    push_long(m, r, enemy);                          /* 0x0DE4A8 */
    push_word(m, r, 0u);                             /* 0x0DE4AA */
    push_long(m, r, 0x0DE4B4u);                     /* 0x0DE4AE */
    if (spawn_shot(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                                /* 0x0DE4B4 */
    wr8(m, enemy + 0x61u, rd8(m, enemy + 0x61u) | 4u); /* 0x0DE4B8 */
    uint8_t duration = rd8(m, enemy + 0xEu) == 0x98u ? 0x0Cu : 0x19u; /* 0x0DE4BE-0x0DE4CA */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | duration;
    wr8(m, enemy + 0x68u, duration);                /* 0x0DE4CC */
out:
    r->a[7] += 4u;                                   /* 0x0DE4D0 */
    return 0;
}

/* ROM 0x0DE4D2: tick the shot state and clear it when its timer underflows. */
static void tick_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t state = rd8(m, enemy + 0x61u);           /* 0x0DE4D2-0x0DE4D8 */
    if (state & 4u) {
        uint8_t duration = rd8(m, enemy + 0x68u) - 1u;
        wr8(m, enemy + 0x68u, duration);            /* 0x0DE4DA */
        if (duration & 0x80u)                       /* 0x0DE4DE */
            wr8(m, enemy + 0x61u, state & ~4u);      /* 0x0DE4E0 */
    }
    r->a[7] += 4u;                                   /* 0x0DE4E6 */
}

/* ROM 0x0DE294: update shot timers and reinstall the state handler. */
static int update_shot(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0DE298u);                     /* 0x0DE294 */
    if (try_shot(m, r) < 0)
        return -1;
    push_long(m, r, 0x0DE29Cu);                     /* 0x0DE298 */
    tick_shot(m, r);
    wr32(m, r->a[4], 0x0DE270u);                   /* 0x0DE29C */
    r->a[7] += 4u;                                   /* 0x0DE2A2 */
    return 0;
}


int Bb_0DE2C4(const f3mem_t *m, f3regs_t *r)
{
    return update_shot(m, r);                       /* 0x0DE2C4 */
}
