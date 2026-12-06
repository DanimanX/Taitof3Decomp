/* ROM 0x017B9C: check contact between active players and enemies.
 * Fixed (stack check): push/pop movem.l d0/a0 in h_0C97C8. */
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
    uint32_t hazard = r->a[5] - 0x43B8u;        /* 0x0C97CC */
    push_movem(m, r, 0x0101u);                  /* 0x0C97C8 movem.l d0/a0,-(a7) */
    for (unsigned i = 0; i < 4; ++i, hazard += 0x40u) { /* 0x0C97D0-0x0C97EE */
        if (rd8(m, hazard) & 0x80u) {           /* 0x0C97D4 */
            wr8(m, hazard + 0x36u, 0u);         /* 0x0C97DA */
            wr8(m, hazard + 0x31u, 1u);         /* 0x0C97DE */
            wr8(m, hazard + 1u, rd8(m, hazard + 1u) | 0x80u); /* 0x0C97E4 */
        }
    }
    r->a[7] += 8u;                              /* 0x0C97F2 movem.l (a7)+,d0/a0 */
    r->a[7] += 4u;                              /* 0x0C97F6 */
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

int Bb_017B9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], enemies = a5 - 0x3EB8u;
    int hit;

    push_movem(m, r, 0x0F0Fu);                 /* 0x017B9C */
    for (unsigned i = 0; i < 16; ++i) {         /* 0x017BA0-0x017BC6 */
        uint32_t enemy = enemies + i * 0x80u;
        uint8_t flags = rd8(m, enemy + 3u);
        if ((rd8(m, enemy) & 0x80u) && (flags & 0x80u))
            wr8(m, enemy + 3u, flags & ~2u);   /* 0x017BBA */
    }
    r->d[0] = 0x800u;                          /* 0x017BC2 */
    r->a[0] = a5 - 0x36B8u;                    /* 0x017BCA */
    r->a[2] = a5 - 0x3280u;                    /* 0x017BCE */
    r->d[1] = set_word(r->d[1], 1u);            /* 0x017BD2 */
    for (unsigned p = 0; p < 2; ++p) {
        uint32_t player = r->a[0];
        if (rd8(m, r->a[2]++) == 2u) {         /* 0x017BD6 */
            r->a[1] = enemies;                 /* 0x017BDE */
            for (unsigned i = 0; i < 16; ++i, r->a[1] += 0x80u) { /* 0x017BE2, 0x017D52 */
                uint32_t enemy = r->a[1];
                r->d[2] = set_word(r->d[2], 15u - i);
                if (!(rd8(m, enemy) & 0x80u) || (rd8(m, enemy + 1u) & 0xC0u)) /* 0x017BE6-0x017BFE */
                    continue;
                wr16(m, player + 0x18u, 0x2E00u); /* 0x017C02 */
                hit = overlap(m, r, 0x017C16u);  /* 0x017C08-0x017C18 */
                if (hit < 0)
                    return -1;
                r->d[3] = set_word(r->d[3], (uint16_t)hit);
                wr16(m, player + 0x18u, 0x191Fu); /* 0x017C1C */
                if (!hit)                       /* 0x017C22 */
                    continue;

                if ((rd8(m, enemy + 3u) & 0x80u) &&
                    ((uint16_t)(rd16(m, enemy + 0x60u) - 1u) & 0x8000u)) { /* 0x017C28, 0x017C9E */
                    wr8(m, enemy + 3u, rd8(m, enemy + 3u) | 2u); /* 0x017CA6 */
                    wr16(m, a5 + 0x1E0u, rd16(m, player + 0x7Au) + 1u); /* 0x017CAC */
                    push_long(m, r, 0x017CBAu); /* 0x017CB6 */
                    h_017868(m, r);
                    push_long(m, r, 0x017CC0u); /* 0x017CBA */
                    h_0C97C8(m, r);
                    if (player_audio(m, a5)) { /* 0x017CC0-0x017CCC */
                        wr16(m, a5 + 0x20C8u, 0xFFFFu); /* 0x017CCE */
                        push_long(m, r, 0x017CDAu); /* 0x017CD4 */
                        if (Bb_045B5C(m, r) < 0)
                            return -1;
                    }
                    wr16(m, a5 + 0x20D2u, 0x5Au); /* 0x017CDA */
                    r->a[3] = rd32(m, rd16(m, a5 + 0x6F0Cu) ? 0x017D6Cu : 0x017D68u); /* 0x017CE0-0x017CE8 */
                    uint16_t music = rd16(m, r->a[3] + (uint32_t)((int32_t)(int16_t)rd16(m, a5 + 0xF6u) * 2)); /* 0x017CEE-0x017CF2 */
                    r->d[0] = set_word(r->d[0], music);
                    for (unsigned j = 0; j < 4; ++j) /* 0x017CF6-0x017D02 */
                        wr16(m, a5 + 0x1B8u + j * 2u, music);
                    continue;
                }
                if (!(rd8(m, enemy + 3u) & 0x80u) && rd16(m, a5 + 0x1B0u) != 0u) { /* 0x017C30 */
                    uint16_t index = rd16(m, r->a[6] + 0x4Eu); /* 0x017D08 */
                    r->d[3] = set_word(r->d[3], index);
                    wr16(m, enemy + 0x5Cu, rd16(m, 0x0AB834u + (uint32_t)((int32_t)(int16_t)index * 2))); /* 0x017D0C */
                    wr16(m, enemy + 0x58u, 2u); /* 0x017D16 */
                    if (set_mode(m, r, enemy, 0x017D28u) < 0) /* 0x017D1C-0x017D28 */
                        return -1;
                    if (player_audio(m, a5) && sound(m, r, rd16(m, player + 0x7Au) ? 0x23u : 3u, 0x017D50u) < 0) /* 0x017D2C-0x017D50 */
                        return -1;
                    continue;
                }
                if (!(rd8(m, player + 1u) & 0x80u)) { /* 0x017C38 */
                    wr16(m, player + 0x58u, 1u);       /* 0x017C42 */
                    if (set_mode(m, r, player, 0x017C54u) < 0) /* 0x017C48-0x017C54 */
                        return -1;
                    record_death(m, r);              /* 0x017C58-0x017C62 */
                    if (player_audio(m, a5) && sound(m, r, rd16(m, player + 0x7Au) ? 0x30u : 0x10u, 0x017C8Eu) < 0) /* 0x017C6A-0x017C8E */
                        return -1;
                    push_long(m, r, 0x017C94u); /* 0x017C90 */
                    h_017868(m, r);
                    push_long(m, r, 0x017C9Au); /* 0x017C94 */
                    h_0C97C8(m, r);
                }
                break;                         /* 0x017C3E, 0x017C9A */
            }
        }
        r->a[0] += 0x80u;                     /* 0x017D5A */
        r->d[1] = set_word(r->d[1], (uint16_t)(0u - p)); /* 0x017D5E */
    }
    restore_collision_regs(m, r, 4u, 4u);     /* 0x017D62-0x017D66 */
    return 0;
}
