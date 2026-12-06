/* ROM 0x018370: handle shooting, jumping, horizontal movement, and idle actions.
 * Round 3: 0x005FE6 now writes its movem.l d0-d1,-(a7) frame and restores
 * d0/d1 from it (the capture compares the bytes below the entry SP). */
#include "bb_auto.h"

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

/* ROM 0x005FE6: award points for a player. */
static int h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    /* 0x005FE6 movem.l d0-d1,-(a7): d0 at the lowest address. */
    wr32(m, sp - 8u, r->d[0]);
    wr32(m, sp - 4u, r->d[1]);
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
    r->d[0] = rd32(m, sp - 8u);                 /* 0x006034 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                          /* 0x006038 */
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

/* 0x0174FE (no capture reaches it yet, not counted): scan backwards for a free effect slot. */
static void find_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t base = rd32(m, sp + 12u);        /* 0x017502 */
    uint16_t count = rd16(m, sp + 8u);        /* 0x017506 */
    uint16_t stride = rd16(m, sp + 10u);     /* 0x01750A */
    uint16_t offset = (uint16_t)((uint32_t)count * stride - stride); /* 0x01750E-0x017512 */
    uint32_t slot = base + (uint32_t)(int32_t)(int16_t)offset; /* 0x017514 */

    push_movem(m, r, 0x0107u);                /* 0x0174FE */
    do {
        if (!(rd8(m, slot) & 0x80u)) {       /* 0x017518 */
            wr8(m, slot, 0u);                /* 0x01751E */
            wr8(m, slot + 1u, 0u);           /* 0x017522 */
            wr8(m, slot + 2u, 0u);           /* 0x017528 */
            wr8(m, slot + 3u, 0u);           /* 0x01752E */
            wr8(m, slot + 0xFu, 0u);         /* 0x017534 */
            wr32(m, sp + 4u, slot);          /* 0x01753A */
            break;
        }
        slot -= (uint32_t)(int32_t)(int16_t)stride; /* 0x017540 */
    } while (count-- != 0u);                 /* 0x017542 */
    r->a[7] = sp + 4u;                        /* 0x017546-0x01754A */
}

/* 0x0B035C (no capture reaches it yet, not counted): allocate and clear an effect. */
static uint32_t alloc_effect(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x60B8u);      /* 0x0B035C */
    push_word(m, r, 0x40u);                   /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                   /* 0x0B0364 */
    push_long(m, r, 0u);                      /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);               /* 0x0B036E */
    find_effect(m, r);
    uint32_t slot = rd32(m, r->a[7]);         /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                           /* 0x0B0376 */
    if (slot != 0u) {                         /* 0x0B037A */
        wr32(m, slot, 0u);                    /* 0x0B0388 */
        wr8(m, slot, 0x8Cu);                  /* 0x0B038A */
        wr16(m, slot + 4u, 0u);               /* 0x0B038E */
        wr32(m, slot + 6u, 0u);               /* 0x0B0392 */
        wr32(m, slot + 0xAu, 0u);             /* 0x0B0396 */
        wr8(m, slot + 0xEu, 0u);              /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);            /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);       /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);             /* 0x0B03A8 */
    }
    r->a[7] += 4u;                            /* 0x0B0386/0x0B03B0 */
    return slot;
}

/* 0x0B1314 (no capture reaches it yet, not counted): initialize the special shot effect. */
static int h_0B1314(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv0 = r->d[0], sva0 = r->a[0], sva3 = r->a[3];
    push_movem(m, r, 0x0903u);                /* 0x0B1314 */
    uint32_t player = rd32(m, sp + 0x12u);   /* 0x0B1318 */
    r->a[0] = player;
    push_long(m, r, 0x0B1322u);               /* 0x0B131C */
    uint32_t effect = alloc_effect(m, r);
    if (effect != 0u) {                       /* 0x0B1322 */
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B1326 */
        wr16(m, effect + 0x18u, 0x1212u);     /* 0x0B132C */
        wr16(m, effect + 0x16u, 0u);          /* 0x0B1332 */
        wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0B1336 */
        wr8(m, effect + 0x14u, rd8(m, sp + 5u)); /* 0x0B133C */
        wr8(m, effect + 0x22u, 8u);           /* 0x0B1342 */
        wr16(m, effect + 0x26u, 0u);          /* 0x0B1348 */
        wr32(m, effect + 0x2Cu, 0x00040000u); /* 0x0B134C */
        wr16(m, effect + 0x28u, 0xFFFFu);     /* 0x0B1354 */
        r->d[0] = set_word(r->d[0], rd16(m, sp + 0x16u)); /* 0x0B135A */
        wr8(m, effect + 0x15u, r->d[0]);      /* 0x0B135E */
        if (rd8(m, player) & 2u) {            /* 0x0B1362 */
            wr8(m, effect + 3u, rd8(m, effect + 3u) | 1u); /* 0x0B1368 */
            wr32(m, effect + 0x2Cu, 0xFFFC0000u); /* 0x0B136E */
        }
        wr32(m, effect + 0x28u, 0u);          /* 0x0B1372 */
        wr32(m, effect + 6u, rd32(m, sp + 0xAu)); /* 0x0B1376 */
        wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0B137C */
        wr32(m, effect + 0x38u, 0x0B2A8Cu);   /* 0x0B1382 */
        wr16(m, effect + 0x3Eu, 0xFFFFu);     /* 0x0B138A */
        wr16(m, effect + 0x3Cu, 0u);          /* 0x0B1390 */
        push_long(m, r, effect);              /* 0x0B1394 */
        push_long(m, r, 0x0B139Cu);           /* 0x0B1396 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                        /* 0x0B139C */
    }
    r->d[0] = sv0;                            /* 0x0B13A0 */
    r->a[0] = sva0;
    r->a[3] = sva3;
    r->a[7] = sp + 4u;                        /* 0x0B13A4 */
    return 0;
}

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int dispatch_shot(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu);                /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);              /* 0x042698 */
    uint16_t command = rd16(m, sp + 4u);     /* 0x04269C */
    r->d[0] = set_word(r->d[0], command);
    uint32_t descriptor = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor);           /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);             /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);             /* 0x0426AA */
    uint32_t extra = sp + 20u;               /* 0x0426AE, 0x0426B6 */
    uint16_t count = rd16(m, sp + 18u);
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)   /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);     /* 0x0426B6-0x0426C4 */
    r->d[4] = set_word(r->d[4], 18u + 2u * count);
    push_long(m, r, r->a[6]);                /* 0x0426C8 */
    push_long(m, r, r->a[1]);                /* 0x0426CA */
    push_long(m, r, r->d[1]);                /* 0x0426CC */
    push_long(m, r, r->d[2]);                /* 0x0426CE */
    push_word(m, r, command);                /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);              /* 0x0426D2 */
    int status;
    switch (rd32(m, r->a[0])) {
    case 0x042B4Eu:
        status = Bb_042B4E(m, r);
        break;
    case 0x043BFEu:
        status = Bb_043BFE(m, r);
        break;
    case 0x0B1314u:
        status = h_0B1314(m, r);
        break;
    default:
        return -1;
    }
    if (status < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)          /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                       /* 0x0426DC */
    return 0;
}

/* ROM 0x018158: fire the selected shot. */
static int h_018158(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], player = r->a[6];
    if (rd8(m, a5 + 0x1F6u) || rd8(m, a5 + 0x202u)) /* 0x018158-0x018164 */
        goto finish;
    uint16_t stock = rd16(m, player + 0x6Cu);  /* 0x018168 */
    r->d[7] = set_word(r->d[7], stock);
    if (stock == 0xFFFFu)                      /* 0x01816C */
        goto finish;

    uint16_t player_no = rd16(m, player + 0x7Au); /* 0x018174 */
    uint32_t index = (uint32_t)(int32_t)(int16_t)player_no;
    r->d[0] = set_word(r->d[0], player_no);
    uint8_t special = rd8(m, a5 + 0x282u + index); /* 0x018178 */
    if (special) {
        wr8(m, a5 + 0x282u + index, special - 1u); /* 0x018180 */
        push_word(m, r, player_no);          /* 0x018186 */
        push_word(m, r, 1u);                 /* 0x018188 */
        push_long(m, r, rd32(m, player + 6u)); /* 0x01818C */
        r->d[0] = rd32(m, player + 0xAu) - 0xB0000u; /* 0x018190-0x018194 */
        push_long(m, r, r->d[0]);            /* 0x01819A */
        push_long(m, r, player);             /* 0x01819C */
        push_word(m, r, 0x35u);              /* 0x01819E */
        push_long(m, r, 0x0181A8u);          /* 0x0181A2 */
        if (dispatch_shot(m, r) < 0)
            return -1;
        r->a[7] += 18u;                      /* 0x0181A8 */
        if (player_audio(m, a5) && sound(m, r, player_no ? 0x2Au : 0xAu, 0x0181D0u) < 0) /* 0x0181AC-0x0181D0 */
            return -1;
        goto finish;                         /* 0x0181D2 */
    }

    uint8_t pattern = rd8(m, a5 + 0x286u + index); /* 0x0181D6-0x0181DA */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | pattern;
    uint32_t sound_ret, counter_ret, award_ret;
    if (pattern || stock == 0u) {             /* 0x0181E0-0x0181E4 */
        r->d[0] = set_word(r->d[0], (uint16_t)pattern << 4); /* 0x0181E8-0x0181EC */
        r->a[0] = 0x018320u + (uint32_t)pattern * 16u; /* 0x0181EE */
        for (;;) {
            uint16_t command = rd16(m, r->a[0]); /* 0x0181F6 */
            r->a[0] += 2u;
            r->d[1] = set_word(r->d[1], command);
            if (command == 0xFFFFu)          /* 0x0181F8 */
                break;
            push_word(m, r, 0u);             /* 0x0181FE */
            uint32_t offset = rd32(m, (rd8(m, player) & 2u) ? 0x01822Cu : 0x018230u); /* 0x018202-0x018206 */
            r->d[0] = offset + rd32(m, player + 6u); /* 0x01820A */
            push_long(m, r, r->d[0]);        /* 0x01820E */
            r->d[0] = rd32(m, player + 0xAu) - 0xB0000u; /* 0x018210-0x018214 */
            push_long(m, r, r->d[0]);        /* 0x01821A */
            push_long(m, r, player);         /* 0x01821C */
            push_word(m, r, command);        /* 0x01821E */
            push_long(m, r, 0x018226u);      /* 0x018220 */
            if (dispatch_shot(m, r) < 0)
                return -1;
            r->a[7] += 16u;                  /* 0x018226 */
        }
        counter_ret = 0x01823Eu;             /* 0x018234-0x01823E */
        sound_ret = 0x018266u;               /* 0x018242-0x018266 */
        award_ret = 0x018284u;               /* 0x018268-0x018284 */
    } else {
        r->d[7] = set_word(r->d[7], --stock); /* 0x01828C */
        push_word(m, r, stock);              /* 0x01828E */
        push_word(m, r, 0xF3u);              /* 0x018290 */
        push_word(m, r, player_no);          /* 0x018294 */
        push_word(m, r, 3u);                 /* 0x018298 */
        push_long(m, r, rd32(m, player + 6u)); /* 0x01829C */
        r->d[0] = rd32(m, player + 0xAu) - 0xB0000u; /* 0x0182A0-0x0182A4 */
        push_long(m, r, r->d[0]);            /* 0x0182AA */
        push_long(m, r, player);             /* 0x0182AC */
        push_word(m, r, 0x4Au);              /* 0x0182AE */
        push_long(m, r, 0x0182B8u);          /* 0x0182B2 */
        if (dispatch_shot(m, r) < 0)
            return -1;
        r->a[7] += 22u;                      /* 0x0182B8 */
        counter_ret = 0x0182C6u;             /* 0x0182BC-0x0182C6 */
        sound_ret = 0x0182EEu;               /* 0x0182CA-0x0182EE */
        award_ret = 0x01830Au;               /* 0x0182F0-0x01830A */
    }
    if (counter(m, r, a5 + 0x6A6Fu, counter_ret) < 0)
        return -1;
    if (player_audio(m, a5) && sound(m, r, player_no ? 0x21u : 1u, sound_ret) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], player_no);  /* 0x018268/0x0182F0 */
    if (rd8(m, a5 + 0x276u + index) & 0x20u)
        award(m, r, player_no, 0xAu, award_ret);

finish:
    wr8(m, player, rd8(m, player) | 0x40u);  /* 0x01830E */
    wr8(m, player + 0x5Eu, 0u);              /* 0x018312 */
    wr8(m, player + 0x5Fu, 0u);              /* 0x018318 */
    r->a[7] += 4u;                            /* 0x01831E */
    return 0;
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

int Bb_018370(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], player = r->a[6];
    uint32_t input = rd32(m, player + 0x7Cu);   /* 0x018370 */
    r->a[0] = input;
    uint16_t player_no = rd16(m, player + 0x7Au);
    uint32_t index = (uint32_t)(int32_t)(int16_t)player_no;
    int fire = (rd8(m, input + 2u) & 0x10u) != 0u; /* 0x018374 */
    if (!fire && (rd8(m, input + 3u) & 0x10u)) { /* 0x01837C */
        r->d[0] = set_word(r->d[0], player_no); /* 0x018384 */
        fire = rd8(m, a5 + 0x21E8u + index) != 0u; /* 0x018388 */
    }
    if (fire) {
        r->d[0] = set_word(r->d[0], player_no); /* 0x018390 */
        wr8(m, a5 + 0x26Au + index, 0u);        /* 0x018394 */
        if (!(rd8(m, player) & 0x40u)) {       /* 0x01839C */
            push_long(m, r, 0x0183A6u);        /* 0x0183A2 */
            if (h_018158(m, r) < 0)
                return -1;
            input = r->a[0];                   /* 0x0183A6 uses the returned A0. */
        }
    }

    if (rd8(m, input + 2u) & 0x20u) {          /* 0x0183A6 */
        r->d[0] = set_word(r->d[0], player_no); /* 0x0183B0 */
        wr8(m, a5 + 0x26Au + index, 0u);       /* 0x0183B4 */
        push_long(m, r, player);              /* 0x0183BC */
        uint8_t right = (rd8(m, input) & 8u) ? 0xFFu : 0u; /* 0x0183BE */
        uint8_t left = (rd8(m, input) & 4u) ? 0xFFu : 0u;  /* 0x0183C4 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | right;
        uint16_t direction = (uint16_t)(int16_t)(int8_t)(left - right);
        r->d[0] = set_word(r->d[0], direction); /* 0x0183CA-0x0183CC */
        push_word(m, r, direction);            /* 0x0183CE */
        push_long(m, r, 0x0183D6u);            /* 0x0183D0 */
        if (h_01C132(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0183D6 */
        if (player_audio(m, a5) && sound(m, r, player_no ? 0x25u : 5u, 0x0183FEu) < 0) /* 0x0183DA-0x0183FE */
            return -1;
        if (counter(m, r, a5 + 0x6A71u, 0x01840Au) < 0) /* 0x018400-0x01840A */
            return -1;
        r->d[0] = set_word(r->d[0], player_no); /* 0x01840E */
        if (rd8(m, a5 + 0x276u + index) & 0x40u) /* 0x018412 */
            award(m, r, player_no, 0x32u, 0x01842Au);
        goto done;                            /* 0x01842E */
    }

    uint8_t speed_index = rd8(m, a5 + 0x266u + index); /* 0x018432-0x01843C */
    uint32_t dx = rd32(m, 0x01BD00u + speed_index * 4u); /* 0x018440 */
    r->d[0] = dx;
    uint8_t movement = rd8(m, input);
    if (movement & 8u) {                       /* 0x018448 */
        wr32(m, player + 6u, rd32(m, player + 6u) + dx); /* 0x01844E */
        wr8(m, player + 3u, rd8(m, player + 3u) & ~1u); /* 0x018452 */
        push_long(m, r, a5 + 0x6A68u);         /* 0x018458 */
        push_long(m, r, 0x018462u);            /* 0x01845C */
        if (Bb_005FA6(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x018462 */
        r->d[0] = set_word(r->d[0], player_no); /* 0x018466 */
        wr8(m, a5 + 0x26Au + index, 0u);       /* 0x01846A */
        if ((rd8(m, a5 + 0x276u + index) & 0x80u) && !(rd8(m, player + 1u) & 4u)) /* 0x018472-0x018482 */
            award(m, r, player_no, 1u, 0x018490u);
    } else if (movement & 4u) {                /* 0x018496 */
        wr32(m, player + 6u, rd32(m, player + 6u) - dx); /* 0x01849E */
        push_long(m, r, a5 + 0x6A68u);         /* 0x0184A2 */
        push_long(m, r, 0x0184ACu);            /* 0x0184A6 */
        if (Bb_005FA6(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0184AC */
        wr8(m, player + 3u, rd8(m, player + 3u) | 1u); /* 0x0184B0 */
        r->d[0] = set_word(r->d[0], player_no); /* 0x0184B6 */
        wr8(m, a5 + 0x26Au + index, 0u);       /* 0x0184BA */
        if ((rd8(m, a5 + 0x276u + index) & 0x80u) && !(rd8(m, player + 1u) & 8u)) /* 0x0184C2-0x0184D2 */
            award(m, r, player_no, 1u, 0x0184E0u);
    } else {                                   /* 0x01850E */
        r->d[0] = set_word(r->d[0], player_no);
        uint8_t idle = rd8(m, a5 + 0x26Au + index) + 1u; /* 0x018512-0x018518 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | idle;
        if (idle == 0u)                        /* 0x01851A */
            goto done;
        wr8(m, a5 + 0x26Au + index, idle);     /* 0x01851C */
        uint16_t action;
        uint32_t ret;
        if (idle == 0xFFu) {                  /* 0x018522 */
            action = 9u;
            ret = 0x018534u;                  /* 0x018528-0x018534 */
        } else if (rd16(m, player + 0x30u) != 0u) { /* 0x01853A */
            action = 0u;
            ret = 0x01854Eu;                  /* 0x018542-0x01854E */
        } else
            goto done;
        push_long(m, r, player);
        push_word(m, r, action);
        push_long(m, r, ret);
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u;
        goto done;
    }

    r->d[0] = set_word(r->d[0], player_no);    /* 0x0184E4 */
    wr8(m, a5 + 0x26Au + index, 0u);          /* 0x0184E8 */
    if (!(rd8(m, player) & 0x40u) && rd16(m, player + 0x30u) != 1u) { /* 0x0184F0-0x0184FE */
        wr16(m, player + 0x30u, 1u);          /* 0x018502 */
        push_long(m, r, 0x01850Cu);           /* 0x018508 */
        Bb_018554_walk(m, r);
    }
done:
    r->a[7] += 4u;                            /* 0x018552 */
    return 0;
}
