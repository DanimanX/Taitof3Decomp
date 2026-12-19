/* ROM 0x034758: set the defensive input and poll the opponent's state and range. */
#include "kk_auto.h"

/* ROM 0x000A86: save the current task and resume the next runnable task.
 * The captured scheduler path resumes this same stack via the next slot. */
static int resume_task(const f3mem_t *m, f3regs_t *r)
{
    for (unsigned i = 7; i > 0; --i)         /* 0x000A86 movem.l d0-d7/a0-a6,-(sp) */
        push_long(m, r, r->a[i - 1]);
    for (unsigned i = 8; i > 0; --i)
        push_long(m, r, r->d[i - 1]);
    uint32_t saved_sp = r->a[7];
    uint32_t slot = rd32(m, 0x40E162u);      /* 0x000A8A */
    wr32(m, slot, saved_sp);                 /* 0x000A90 */
    if (rd8(m, r->a[5] - 0x1E92u))         /* 0x000A92, 0x000A96 */
        return -1;                          /* 0x000AFE (no capture reaches it yet, not counted) */
    for (;;) {
        slot += 0x1FEu;                     /* 0x000A9A */
        if (slot >= 0x40E162u)              /* 0x000A9E, 0x000AA4 */
            return -1;                      /* 0x000AA6 (no capture reaches it yet, not counted) */
        uint16_t flags = rd16(m, slot);     /* 0x000A52 */
        slot += 2u;
        if (!(flags & 0x8000u))             /* 0x000A54 */
            continue;
        uint32_t next_sp = rd32(m, slot);    /* 0x000A58 */
        if (flags != 0xFFFFu)               /* 0x000A5A, 0x000A5C */
            return -1;                      /* 0x000A72 (no capture reaches it yet, not counted) */
        uint16_t wait = (uint16_t)(rd16(m, next_sp + 0x40u) - 1u);
        wr16(m, next_sp + 0x40u, wait);      /* 0x000A5E */
        if (wait)                          /* 0x000A62 */
            continue;
        if (next_sp != saved_sp)
            return -1;                      /* The resumed task has a different continuation. */
        wr32(m, 0x40E162u, slot);           /* 0x000A66 */
        r->a[7] = next_sp + 60u;            /* 0x000A6C movem restores the saved registers */
        r->a[7] += 4u;                     /* 0x000A70 rts */
        return 0;
    }
}

/* ROM 0x02A8A2: run a fighter update and compute relative X and Y. */
static int poll_fighters(const f3mem_t *m, f3regs_t *r)
{
    do {
        push_word(m, r, 1u);                 /* 0x02A8A2 */
        push_long(m, r, 0x02A8AAu);         /* 0x02A8A6 */
        if (resume_task(m, r) != 0)
            return -1;
        r->a[7] += 2u;                     /* 0x02A8AA */
        uint32_t update = rd32(m, r->a[2] + 0x104u);
        push_long(m, r, 0x02A8B2u);         /* 0x02A8AC */
        if (update != 0x02A770u || Kk_02A770(m, r) != 0)
            return -1;
        push_long(m, r, 0x02A8B6u);         /* 0x02A8B2 */
        if (Kk_02A618(m, r) != 0)
            return -1;
        uint32_t a2 = r->a[2], a3 = r->a[3];
        r->d[7] = rd32(m, a2);             /* 0x02A8B6 */
        r->d[6] = rd32(m, a3);             /* 0x02A8BA */
        if (!(r->d[6] & 0x400u) && (r->d[7] & 0x1000u))
            return -1;                     /* 0x02A83C (no capture reaches it yet, not counted) */
        if (r->d[7] & 0x40000u)
            return -1;                     /* 0x02A7C4 / 0x02A7EE (no capture reaches them yet, not counted) */
        uint16_t dx = (uint16_t)(rd16(m, a3 + 4u) - rd16(m, a2 + 4u)); /* 0x02A8DE, 0x02A8E2 */
        if (rd8(m, a2 + 0xCu) & 1u)        /* 0x02A8E6, 0x02A8EC */
            dx = (uint16_t)-dx;             /* 0x02A8EE */
        r->d[2] = set_word(r->d[2], dx);
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a3 + 8u) - rd16(m, a2 + 8u))); /* 0x02A8F0, 0x02A8F4 */
    } while (r->d[7] & 0x10u);              /* 0x02A8F8, 0x02A8FC */
    r->d[0] = UINT32_MAX;                   /* 0x02A8FE */
    r->a[7] += 4u;                         /* 0x02A900 */
    return 0;
}

/* ROM 0x033A20: test for opponent states 6, 7, and 8. */
static int opponent_recovering(const f3mem_t *m, f3regs_t *r)
{
    uint16_t state = rd16(m, r->a[3] + 0x5Cu);
    r->a[7] += 4u;                         /* 0x033A38 */
    return state == 6u || state == 7u || state == 8u; /* 0x033A20, 0x033A2A, 0x033A32 */
}

int Kk_034758(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[2] + 0x134u, r->a[0]);      /* 0x034758 */
    do {
        push_long(m, r, 0x034762u);          /* 0x03475C */
        if (Kk_02A770(m, r) != 0)
            return -1;
        wr16(m, r->a[2] + 0x58u, 0u);        /* 0x034762 */
        push_long(m, r, 0x03476Cu);          /* 0x034766 */
        if (poll_fighters(m, r) != 0)
            return -1;
        uint16_t state = rd16(m, r->a[3] + 0x5Cu);
        if (rd16(m, r->a[3] + 0x5Au) == 0x37u || state == 0xBu) /* 0x03476C, 0x034772, 0x034780, 0x034786 */
            return -1;                      /* 0x035B8C (no capture reaches it yet, not counted) */
        if (state == 6u)                    /* 0x034776, 0x03477C */
            return -1;                      /* 0x034FC6 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x034790u);          /* 0x03478A */
        if (opponent_recovering(m, r) || !(r->d[6] & 0x80000000u)) /* 0x034790, 0x034792, 0x034796 */
            break;
        if (!(rd32(m, r->a[3] + 0x3Cu) & 0x80000000u)) /* 0x034798, 0x03479C */
            continue;
        r->a[0] = rd32(m, r->a[2] + 0x134u); /* 0x03479E */
        if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u) || /* 0x0347A2, 0x0347A6 */
            (uint16_t)r->d[3] > rd16(m, r->a[0] + 4u))    /* 0x0347A8, 0x0347AC */
            continue;
        r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));    /* 0x0347AE, 0x0347B0 */
        return -1;                                      /* 0x02A96A (no capture reaches it yet, not counted) */
    } while (1);
    r->a[7] += 4u;                         /* 0x0347B8 */
    return 0;
}
