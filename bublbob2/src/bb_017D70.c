/* ROM 0x017D70: check player contact with the four hazard slots.
 * Fixed (stack check): write missing movem.l d0/a0,-(a7) save in h_0C97C8. */
#include "bb_auto.h"

static int overlap(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[0]);
    push_long(m, r, r->a[1]);
    push_word(m, r, 0u);
    push_long(m, r, ret);
    if (Bb_016ADE(m, r) < 0)
        return -1;
    int hit = rd16(m, r->a[7]);
    r->a[7] += 10u;
    return hit;
}

static int set_mode(const f3mem_t *m, f3regs_t *r, uint32_t obj, uint32_t ret)
{
    push_long(m, r, obj);
    push_word(m, r, 0u);
    push_long(m, r, ret);
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return 0;
}

static int sound(const f3mem_t *m, f3regs_t *r, uint16_t command, uint32_t ret)
{
    push_word(m, r, command);
    push_long(m, r, ret);
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return 0;
}

static int counter(const f3mem_t *m, f3regs_t *r, uint32_t ptr, uint32_t ret)
{
    push_long(m, r, ptr);
    push_long(m, r, ret);
    if (Bb_005FC6(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    return 0;
}

static int player_audio(const f3mem_t *m, uint32_t a5)
{
    return rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u;
}

static void record_death(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t player = rd16(m, r->a[0] + 0x7Au);
    uint32_t index = (uint32_t)(int32_t)(int16_t)player;

    r->d[3] = set_word(r->d[3], player);
    wr8(m, a5 + 0x27Au + index, rd8(m, a5 + 0x27Au + index) + 1u);
    wr16(m, a5 + 0x6D47u + index * 2u, rd16(m, a5 + 0xF4u));
}

/* ROM 0x017868: copy the pending music words. */
static void h_017868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    wr16(m, a5 + 0x1B8u, rd16(m, a5 + 0x1BAu)); /* 0x017868 */
    wr16(m, a5 + 0x1BCu, rd16(m, a5 + 0x1BEu)); /* 0x01786E */
    r->a[7] += 4u;                              /* 0x017874 */
}

/* ROM 0x0C97C8: mark active hazards for removal. */
static void h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0101u);                  /* 0x0C97C8 movem.l d0/a0,-(a7) */
    uint32_t hazard = r->a[5] - 0x43B8u;        /* 0x0C97CC */
    for (unsigned i = 0; i < 4; ++i, hazard += 0x40u) { /* 0x0C97D0-0x0C97EE */
        if (rd8(m, hazard) & 0x80u) {           /* 0x0C97D4 */
            wr8(m, hazard + 0x36u, 0u);         /* 0x0C97DA */
            wr8(m, hazard + 0x31u, 1u);         /* 0x0C97DE */
            wr8(m, hazard + 1u, rd8(m, hazard + 1u) | 0x80u); /* 0x0C97E4 */
        }
    }
    r->a[7] += 8u;                              /* 0x0C97F2 movem.l (a7)+,d0/a0 */
    r->a[7] += 4u;                              /* 0x0C97F6 rts */
}

static void restore_collision_regs(const f3mem_t *m, f3regs_t *r,
                                   unsigned data_count, unsigned addr_count)
{
    for (unsigned i = 0; i < data_count; ++i, r->a[7] += 4u)
        r->d[i] = rd32(m, r->a[7]);
    for (unsigned i = 0; i < addr_count; ++i, r->a[7] += 4u)
        r->a[i] = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* ROM 0x0C97B4: mark the collided hazard in A1 for removal. */
static void h_0C97B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t hazard = r->a[1];
    wr8(m, hazard + 0x30u, 1u);                /* 0x0C97B4 */
    wr8(m, hazard + 0x31u, 1u);                /* 0x0C97BA */
    wr8(m, hazard + 1u, rd8(m, hazard + 1u) | 0x80u); /* 0x0C97C0 */
    r->a[7] += 4u;                             /* 0x0C97C6 */
}

int Bb_017D70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_movem(m, r, 0x070Fu);                 /* 0x017D70 */
    r->a[0] = a5 - 0x36B8u;                    /* 0x017D74 */
    r->a[2] = a5 - 0x3280u;                    /* 0x017D78 */
    r->d[1] = set_word(r->d[1], 1u);            /* 0x017D7C */
    for (unsigned p = 0; p < 2; ++p) {
        uint32_t player = r->a[0];
        if (rd8(m, r->a[2]++) == 2u && !(rd8(m, player + 1u) & 0x80u)) { /* 0x017D80-0x017D8E */
            r->a[1] = a5 - 0x43B8u;            /* 0x017D92 */
            for (unsigned i = 0; i < 4; ++i, r->a[1] += 0x40u) { /* 0x017D96, 0x017E32 */
                uint32_t hazard = r->a[1];
                r->d[2] = set_word(r->d[2], 3u - i);
                if (!(rd8(m, hazard) & 0x80u) || (rd8(m, hazard + 1u) & 0x80u)) /* 0x017D9A-0x017DA8 */
                    continue;
                int hit = overlap(m, r, 0x017DBAu);  /* 0x017DAC-0x017DBE */
                if (hit < 0)
                    return -1;
                if (!hit)
                    continue;
                wr16(m, player + 0x58u, 1u);   /* 0x017DC4 */
                if (set_mode(m, r, player, 0x017DD6u) < 0) /* 0x017DCA-0x017DD6 */
                    return -1;
                push_long(m, r, 0x017DE0u);    /* 0x017DDA */
                h_0C97B4(m, r);
                record_death(m, r);            /* 0x017DE0-0x017DEA */
                if (counter(m, r, a5 + 0x6A83u, 0x017DFCu) < 0) /* 0x017DF2-0x017DFC */
                    return -1;
                if (player_audio(m, a5) && sound(m, r, rd16(m, player + 0x7Au) ? 0x30u : 0x10u, 0x017E24u) < 0) /* 0x017E00-0x017E24 */
                    return -1;
                push_long(m, r, 0x017E2Au);    /* 0x017E26 */
                h_017868(m, r);
                push_long(m, r, 0x017E30u);    /* 0x017E2A */
                h_0C97C8(m, r);
                break;                         /* 0x017E30 */
            }
        }
        r->a[0] += 0x80u;                      /* 0x017E3A */
        r->d[1] = set_word(r->d[1], (uint16_t)(0u - p)); /* 0x017E3E */
    }
    restore_collision_regs(m, r, 4u, 3u);      /* 0x017E42-0x017E46 */
    return 0;
}
