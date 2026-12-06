/* ROM 0x017E48: handle player contact with floating bubbles. */ /* Fixed (stack pass 2): 0x0180BC / 0x005FE6 movem frames written and popped. */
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

static void restore_collision_regs(const f3mem_t *m, f3regs_t *r,
                                   unsigned data_count, unsigned addr_count)
{
    for (unsigned i = 0; i < data_count; ++i, r->a[7] += 4u)
        r->d[i] = rd32(m, r->a[7]);
    for (unsigned i = 0; i < addr_count; ++i, r->a[7] += 4u)
        r->a[i] = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* ROM 0x01C1A6: initialize the vertical movement state. */
static int set_vertical_motion(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a6 = r->a[6], saved_d0 = r->d[0];
    push_movem(m, r, 0x4001u);                              /* 0x01C1A6 */
    uint32_t enemy = rd32(m, sp + 10u);                      /* 0x01C1AA */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x20u);        /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));               /* 0x01C1B4 */
    push_long(m, r, enemy);                                 /* 0x01C1BA */
    push_word(m, r, 2u);                                    /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                             /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                          /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0xAu));          /* 0x01C1C8 */
    uint16_t direction = rd16(m, sp + 8u);                  /* 0x01C1CE */
    wr8(m, enemy + 0x52u, direction);                       /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, direction);                       /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                             /* 0x01C1DA */
    r->d[0] = saved_d0;                                     /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                      /* 0x01C1E4 */
    return 0;
}

/* ROM 0x005FE6: award points for a player. */
static int h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    /* Whalefix: write the 0x005FE6 movem.l d0-d1,-(a7) frame. */
    push_movem(m, r, 0x0003u);                 /* 0x005FE6 */
    if (rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x005FEA */
        uint32_t p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u); /* 0x005FF2 */
        uint32_t score = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
        if (!((score - 0x05F5E0FFu) & 0x80000000u)) /* 0x006000 */
            score = 0x05F5E0FFu;                /* 0x006008 */
        wr32(m, a5 + 0x230u + p * 4u, score);   /* 0x00600E */
        uint32_t previous = rd32(m, a5 + 0x220u);
        if (!((score - previous) & 0x80000000u)) { /* 0x006014-0x006018 */
            uint16_t level = rd16(m, a5 + 0x242u + p * 2u);
            if (score == previous) {            /* 0x00601A */
                r->d[2] = set_word(r->d[2], level); /* 0x00601C */
                if ((uint16_t)(level - rd16(m, a5 + 0x240u)) & 0x8000u) /* 0x006022 */
                    goto done;
            }
            wr32(m, a5 + 0x220u, score);        /* 0x006028 */
            wr16(m, a5 + 0x240u, level);        /* 0x00602C */
        }
    }
done:
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x006034 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                          /* 0x006038 rts */
    return 0;
}

static void award(const f3mem_t *m, f3regs_t *r, uint16_t player, uint32_t score, uint32_t ret)
{
    push_word(m, r, player);
    push_long(m, r, score);
    push_long(m, r, ret);
    h_005FE6(m, r);
    r->a[7] += 6u;
}

/* ROM 0x01C132: prepare the launch and select mode 2. */
static int h_01C132(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a6 = r->a[6], saved_d0 = r->d[0], saved_d1 = r->d[1];
    push_movem(m, r, 0x4003u);                 /* 0x01C132 */
    uint32_t a6 = rd32(m, sp + 6u);            /* 0x01C136 */
    uint16_t direction = rd16(m, sp + 4u);      /* 0x01C13A */
    uint32_t index = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x4Cu); /* 0x01C13E */
    uint32_t speed = rd32(m, 0x01BD68u + index * 4u); /* 0x01C142 */

    r->a[6] = a6;
    r->d[0] = set_word(r->d[0], direction);
    r->d[1] = speed;
    push_long(m, r, a6);                       /* 0x01C14A */
    push_word(m, r, direction);                /* 0x01C14C */
    push_long(m, r, speed);                    /* 0x01C14E */
    push_long(m, r, 0x01C154u);                /* 0x01C150 */
    if (set_vertical_motion(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* 0x01C154 */
    push_long(m, r, a6);                       /* 0x01C158 */
    push_word(m, r, 2u);                       /* 0x01C15A */
    push_long(m, r, 0x01C162u);                /* 0x01C15E */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->d[0] = saved_d0;                        /* 0x01C166 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C16A */
    return 0;
}

/* ROM 0x0180BC: set the two high bits of byte +0x2A in all 24 bubble slots. */
static int h_0180BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t bubble = r->a[5] - 0x66B8u;       /* 0x0180C0 */
    /* Whalefix: write the 0x0180BC movem.l d0-d1/a0,-(a7) frame. */
    push_movem(m, r, 0x0103u);                 /* 0x0180BC */
    for (unsigned i = 0; i < 24; ++i, bubble += 0x40u) { /* 0x0180C4-0x0180D4 */
        wr8(m, bubble + 0x2Au, rd8(m, bubble + 0x2Au) | 0xC0u); /* 0x0180CA */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0180D8 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                             /* 0x0180DC rts */
    return 0;
}

static uint16_t distance_word(uint16_t a, uint16_t b)
{
    uint16_t delta = a - b;
    return (delta & 0x8000u) ? (uint16_t)(0u - delta) : delta;
}

static int bubble_overlap(const f3mem_t *m, f3regs_t *r, uint16_t box, uint32_t ret)
{
    wr16(m, r->a[0] + 0x18u, box);
    int hit = overlap(m, r, ret);
    if (hit >= 0)
        r->d[3] = set_word(r->d[3], (uint16_t)hit);
    wr16(m, r->a[0] + 0x18u, 0x191Fu);
    return hit;
}

int Bb_017E48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_movem(m, r, 0x0F3Fu);                 /* 0x017E48 */
    push_long(m, r, 0x017E50u);                /* 0x017E4C */
    h_0180BC(m, r);
    if (rd8(m, a5 + 0x6CE5u))                 /* 0x017E50-0x017E54 */
        goto done;

    r->a[0] = a5 - 0x36B8u;                    /* 0x017E58 */
    r->a[2] = a5 - 0x3280u;                    /* 0x017E5C */
    r->d[1] = set_word(r->d[1], 1u);            /* 0x017E60 */
    for (unsigned p = 0; p < 2; ++p) {
        uint32_t player = r->a[0];
        uint16_t mode = rd16(m, player + 0x3Eu);
        if (rd8(m, r->a[2]++) == 2u && (mode != 0u || rd16(m, player + 0x58u) == 3u)) { /* 0x017E64-0x017E7A */
            uint32_t input = rd32(m, player + 0x7Cu); /* 0x017E7E */
            r->a[3] = input;
            r->a[1] = a5 - 0x66B8u;             /* 0x017E82 */
            for (unsigned i = 0; i < 24; ++i, r->a[1] += 0x40u) { /* 0x017E86-0x017E8A, 0x0180A4-0x0180AA */
                uint32_t bubble = r->a[1];
                r->d[2] = set_word(r->d[2], 23u - i);
                r->d[5] = i;
                if (!(rd8(m, bubble) & 0x80u) || !(rd8(m, bubble + 1u) & 0x20u)) /* 0x017E8C-0x017E9A */
                    continue;
                uint16_t distance = distance_word(rd16(m, player + 6u), rd16(m, bubble + 6u));
                r->d[0] = set_word(r->d[0], distance); /* 0x017E9E-0x017EAA */
                if (!((uint16_t)(distance - 0x2Cu) & 0x8000u))
                    continue;
                distance = distance_word(rd16(m, player + 0xAu), rd16(m, bubble + 0xAu));
                r->d[0] = set_word(r->d[0], distance); /* 0x017EB2-0x017EBE */
                if (!((uint16_t)(distance - 0x2Cu) & 0x8000u))
                    continue;

                mode = rd16(m, player + 0x3Eu); /* 0x017EC6 */
                int hit = 0;
                if (mode == 3u || (mode == 2u && !(rd32(m, player + 0x40u) & 0x80000000u))) { /* 0x017ED0-0x017EE2 */
                    hit = bubble_overlap(m, r, 0x1A00u, 0x017EFAu); /* 0x017EE6-0x017F08 */
                    if (hit < 0)
                        return -1;
                    if (hit && (rd8(m, input) & 0x20u)) { /* 0x017F0C */
                        if (counter(m, r, a5 + 0x6A71u, 0x017F1Eu) < 0) /* 0x017F14-0x017F1E */
                            return -1;
                        push_long(m, r, player); /* 0x017F22 */
                        uint8_t right = (rd8(m, input) & 8u) ? 0xFFu : 0u; /* 0x017F24 */
                        uint8_t left = (rd8(m, input) & 4u) ? 0xFFu : 0u; /* 0x017F2A */
                        r->d[4] = (r->d[4] & 0xFFFFFF00u) | right;
                        uint16_t dir = (uint16_t)(int16_t)(int8_t)(left - right);
                        r->d[0] = set_word(r->d[0], dir); /* 0x017F30-0x017F32 */
                        push_word(m, r, dir);   /* 0x017F34 */
                        push_long(m, r, 0x017F3Cu); /* 0x017F36 */
                        if (h_01C132(m, r) < 0)
                            return -1;
                        r->a[7] += 6u;          /* 0x017F3C */
                        uint16_t player_no = rd16(m, player + 0x7Au);
                        if (player_audio(m, a5) && sound(m, r, player_no ? 0x26u : 6u, 0x017F64u) < 0) /* 0x017F40-0x017F64 */
                            return -1;
                        wr8(m, a5 + 0x44Au + i, 0xAu); /* 0x017F66 */
                        r->d[0] = set_word(r->d[0], player_no); /* 0x017F6E */
                        if (rd8(m, a5 + 0x276u + (uint32_t)(int32_t)(int16_t)player_no) & 0x40u) /* 0x017F74 */
                            award(m, r, player_no, 5u, 0x017F9Au);
                        else
                            award(m, r, player_no, 1u, 0x017F88u);
                        break;                  /* 0x017F8C/0x017F9E */
                    }
                }
                if (!hit) {
                    hit = bubble_overlap(m, r, 0x2900u, 0x017FB6u); /* 0x017FA2-0x017FC4 */
                    if (hit < 0)
                        return -1;
                }
                if (hit) {
                    wr8(m, bubble + 0x2Bu, 4u); /* 0x017FC6 */
                    wr8(m, bubble + 0x15u, rd8(m, player + 0x7Bu)); /* 0x017FCC */
                    if (counter(m, r, a5 + 0x6A70u, 0x017FDCu) < 0) /* 0x017FD2-0x017FDC */
                        return -1;
                    continue;
                }
                hit = bubble_overlap(m, r, 0x2A00u, 0x017FF8u); /* 0x017FE4-0x018006 */
                if (hit < 0)
                    return -1;
                if (!hit)
                    continue;

                wr8(m, a5 + 0x432u + i, 0xAu); /* 0x01800A */
                uint32_t x = rd32(m, player + 6u), delta = x - rd32(m, player + 0x1Au);
                r->d[0] = delta;                /* 0x018012-0x018016 */
                if (delta != 0u) {
                    uint16_t player_no = rd16(m, player + 0x7Au);
                    r->d[3] = set_word(r->d[3], player_no); /* 0x01801C */
                    wr8(m, bubble + 0x2Au, (rd8(m, bubble + 0x2Au) & ~0x30u) | ((player_no & 3u) << 4)); /* 0x018020 */
                }
                if (delta != 0u || rd16(m, player + 0x3Eu) != 1u) { /* 0x01801A, 0x01803C */
                    uint8_t flags = rd8(m, bubble + 0x2Au) & 0x3Fu;
                    if (!(delta & 0x80000000u)) { /* 0x018026 */
                        r->d[0] = 1u;           /* 0x018032 */
                        flags |= 0x40u;
                    }
                    wr8(m, bubble + 0x2Au, flags); /* 0x01802A/0x018034 */
                } else {
                    int left = ((x - rd32(m, bubble + 6u)) & 0x80000000u) != 0u; /* 0x018044-0x01804C */
                    uint32_t step = rd32(m, a5 + 0x158u) << 9; /* 0x01804E-0x018054, 0x01807A-0x018080 */
                    wr32(m, player + 6u, left ? x - step : x + step); /* 0x018056/0x018082 */
                    uint16_t index = rd16(m, player + 0x6Eu) + rd16(m, player + 0x66u); /* 0x01805A/0x018086 */
                    r->d[0] = set_word(step, index);
                    wr32(m, player + 0x2Au, rd32(m, 0x01AB60u + (uint32_t)((int32_t)(int16_t)index * 4))); /* 0x018062/0x01808E */
                    wr16(m, player + 0x2Eu, 0u); /* 0x01806C/0x018098 */
                    wr8(m, a5 + (left ? 0x26Au : 0x26Bu), 0u); /* 0x018072/0x01809E */
                }
            }
        }
        r->a[0] += 0x80u;                       /* 0x0180AE */
        r->d[1] = set_word(r->d[1], (uint16_t)(0u - p)); /* 0x0180B2 */
    }
done:
    restore_collision_regs(m, r, 6u, 4u);       /* 0x0180B6-0x0180BA */
    return 0;
}
