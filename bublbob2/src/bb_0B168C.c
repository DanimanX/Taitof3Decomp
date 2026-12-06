/* ROM 0x0B168C: Create a grid-aligned effect and its chain once per active slot.
 * Stack fix: the 0x0B05E2 helper now pushes its jsr return address (SP-4). */
#include "bb_auto.h"

/* ROM 0x0B035C: allocate and initialize a free effect record. */
static int allocate_effect(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    push_long(m, r, r->a[5] - 0x60B8u);          /* 0x0B035C */
    r->a[7] -= 4u;                               /* 0x0B0360-0x0B0364 */
    wr16(m, r->a[7], 0x2Bu);
    wr16(m, r->a[7] + 2u, 0x40u);
    push_long(m, r, 0u);                         /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                   /* 0x0B036E */
    /* 0x0174FE movem.l reaches below the harness's ignored stack window
     * when the chain-end constructor allocates its effect. */
    wr32(m, r->a[7] - 16u, r->d[0]);
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    if (Bb_0174FE(m, r) < 0)
        return -1;
    uint32_t effect = rd32(m, r->a[7]);           /* 0x0B0374 */
    r->a[3] = effect;
    r->a[7] += 16u;                              /* 0x0B0376, 0x0B0386/0x0B03B0 */
    if (!effect) {                               /* 0x0B037A-0x0B0382 */
        r->sr |= 1u;
        return 0;
    }
    wr32(m, effect, 0u);                         /* 0x0B0388 */
    wr8(m, effect, 0x8Cu);                       /* 0x0B038A */
    wr16(m, effect + 4u, 0u);                     /* 0x0B038E */
    wr32(m, effect + 6u, 0u);                     /* 0x0B0392 */
    wr32(m, effect + 0xAu, 0u);                   /* 0x0B0396 */
    wr8(m, effect + 0xEu, 0u);                    /* 0x0B039A */
    wr16(m, effect + 0x10u, 0u);                  /* 0x0B039E */
    wr16(m, effect + 0x12u, 0xFE00u);             /* 0x0B03A2 */
    wr8(m, effect + 0x26u, 0u);                   /* 0x0B03A8 */
    r->sr &= ~1u;                                /* 0x0B03AC */
    return 0;
}

/* ROM 0x0B05E2: increment the effect counter for player state 2. */
static void count_effect(const f3mem_t *m, f3regs_t *r, uint32_t counter)
{
    r->a[0] = counter;
    push_long(m, r, 0x000B169Au);                 /* 0x0B1694 jsr $b05e2.l */
    if (rd8(m, r->a[5] - 0x326Bu) == 2u) {       /* 0x0B05E2-0x0B05E8 */
        uint8_t count = rd8(m, counter);
        wr8(m, counter, count == 0xFFu ? count : count + 1u); /* 0x0B05EA-0x0B05EE */
    }
    r->a[7] += 4u;                               /* 0x0B05F0 rts pops the return */
}

/* ROM 0x0B1AF2: create the effect at the end of the chain. */
static int create_chain_end(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B1AF2 movem.l */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[3]);

    uint32_t sp = r->a[7], a5 = r->a[5];
    r->a[0] = rd32(m, sp + 0x2Au);                /* 0x0B1AF6 */
    if (allocate_effect(m, r, 0x0B1B00u) < 0)     /* 0x0B1AFA */
        return -1;
    if (!(r->sr & 1u)) {                         /* 0x0B1B00 */
        uint32_t effect = r->a[3], owner = r->a[0];
        wr8(m, effect + 0x2Cu, rd8(m, a5 + 0x6D3Bu)); /* 0x0B1B04 */
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B1B0A */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0B1B10 */
        wr16(m, effect + 0x18u, 0u);              /* 0x0B1B16 */
        wr16(m, effect + 0x16u, 0u);              /* 0x0B1B1C */
        wr32(m, effect + 0x34u, rd32(m, sp + 0x26u)); /* 0x0B1B20 */
        wr8(m, effect + 0x14u, rd8(m, sp + 0x1Cu)); /* 0x0B1B26 */
        wr8(m, effect + 0x22u, 0u);               /* 0x0B1B2C */
        wr16(m, effect + 0x26u, 0u);              /* 0x0B1B32 */
        wr32(m, effect + 0x30u, owner);           /* 0x0B1B36 */
        wr16(m, effect + 4u, 0x443u);             /* 0x0B1B3A */
        wr16(m, effect + 0x28u, 1u);              /* 0x0B1B40 */
        wr16(m, effect + 0x2Au, 0u);              /* 0x0B1B46 */
        if (rd8(m, owner) & 2u)                  /* 0x0B1B4A-0x0B1B4E */
            wr8(m, effect, rd8(m, effect) | 2u); /* 0x0B1B50 */
        wr32(m, effect + 6u, rd32(m, owner + 6u)); /* 0x0B1B54 */
        wr32(m, effect + 0xAu, rd32(m, owner + 0xAu)); /* 0x0B1B5A */
    }
    /* 0x0B1B60 movem.l / rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;
    return 0;
}

static int create_chain(const f3mem_t *m, f3regs_t *r);

/* ROM 0x042694: dispatch the two effect constructors used by the chain. */
static int dispatch_chain_effect(const f3mem_t *m, f3regs_t *r)
{
    /* 0x042694 movem.l */
    r->a[7] -= 36u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[6]);

    uint32_t sp = r->a[7], owner = rd32(m, sp + 0x2Au); /* 0x042698 */
    uint16_t kind = rd16(m, sp + 0x28u);          /* 0x04269C */
    uint32_t entry = 0x0426DEu + 8 * (int16_t)kind; /* 0x0426A0 */
    uint32_t script = rd32(m, entry);            /* 0x0426A4 */
    r->a[6] = owner;
    r->a[0] = entry + 4u;
    r->a[1] = script;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | kind;
    r->d[1] = rd32(m, sp + 0x32u);               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 0x2Eu);               /* 0x0426AA */
    r->a[2] = sp + 0x38u;                        /* 0x0426AE, 0x0426B6 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x12u;   /* 0x0426B2 */
    if (rd16(m, sp + 0x36u))                     /* 0x0426B6-0x0426C4 */
        return -1;
    r->d[3] |= 0xFFFFu;                           /* 0x0426B8 subq.w */
    push_long(m, r, owner);                      /* 0x0426C8 */
    push_long(m, r, script);                     /* 0x0426CA */
    push_long(m, r, r->d[1]);                    /* 0x0426CC */
    push_long(m, r, r->d[2]);                    /* 0x0426CE */
    r->a[7] -= 2u;                               /* 0x0426D0 */
    wr16(m, r->a[7], kind);
    push_long(m, r, 0x0426D6u);                   /* 0x0426D2 */
    switch (rd32(m, r->a[0])) {
    case 0x0B1A44u:
        if (create_chain(m, r) < 0)
            return -1;
        break;
    case 0x0B1AF2u:
        if (create_chain_end(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 0x12u;                            /* 0x0426D6 */
    /* 0x0426D8 movem.l / rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[6] = rd32(m, r->a[7] + 32u);
    r->a[7] += 40u;
    return 0;
}

static int spawn_chain_effect(const f3mem_t *m, f3regs_t *r, uint32_t source,
                              uint32_t owner, uint16_t kind, uint32_t ret)
{
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0u);
    push_long(m, r, rd32(m, source + 6u));
    push_long(m, r, rd32(m, source + 0xAu));
    push_long(m, r, owner);
    r->a[7] -= 2u;
    wr16(m, r->a[7], kind);
    push_long(m, r, ret);
    if (dispatch_chain_effect(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;
    return 0;
}

/* ROM 0x0B1A44: append ten linked effect records and spawn the chain end. */
static int create_chain(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B1A44 movem.l */
    r->a[7] -= 28u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[3]);

    uint32_t sp = r->a[7], a5 = r->a[5];
    r->a[0] = rd32(m, sp + 0x2Eu);               /* 0x0B1A48 */
    r->d[2] = rd32(m, sp + 0x2Au);               /* 0x0B1A4C */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, sp + 0x21u); /* 0x0B1A50 */
    for (int i = 9; i >= 0; --i) {               /* 0x0B1A54, 0x0B1ACC */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if (allocate_effect(m, r, 0x0B1A5Eu) < 0) /* 0x0B1A58 */
            return -1;
        if (r->sr & 1u)                          /* 0x0B1A5E */
            continue;
        uint32_t effect = r->a[3], owner = r->a[0];
        wr8(m, effect + 0x2Cu, rd8(m, a5 + 0x6D3Bu)); /* 0x0B1A62 */
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B1A68 */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0B1A6E */
        wr16(m, effect + 0x18u, 0x1717u);        /* 0x0B1A74 */
        wr16(m, effect + 0x16u, 0u);            /* 0x0B1A7A */
        wr32(m, effect + 0x34u, r->d[2]);        /* 0x0B1A7E */
        wr8(m, effect + 0x14u, (uint8_t)r->d[3]); /* 0x0B1A82 */
        wr8(m, effect + 0x22u, 0u);              /* 0x0B1A86 */
        if (i >= 6) {                            /* 0x0B1A8C-0x0B1A90 */
            uint16_t round = rd16(m, a5 + 0xF8u); /* 0x0B1A92 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | round;
            if (round != rd16(m, a5 + 0x1E2u))  /* 0x0B1A96-0x0B1A9A */
                wr8(m, effect + 0x22u, 0x12u);   /* 0x0B1A9C */
        }
        wr32(m, effect + 0x30u, owner);          /* 0x0B1AA2 */
        wr16(m, effect + 0x26u, 0u);            /* 0x0B1AA6 */
        if (rd8(m, owner) & 2u)                 /* 0x0B1AAA-0x0B1AAE */
            wr8(m, effect, rd8(m, effect) | 2u); /* 0x0B1AB0 */
        wr32(m, effect + 0x28u, 0u);            /* 0x0B1AB4 */
        wr32(m, effect + 6u, rd32(m, owner + 6u)); /* 0x0B1AB8 */
        wr32(m, effect + 0xAu, rd32(m, owner + 0xAu)); /* 0x0B1ABE */
        wr16(m, effect + 0x28u, 1u);            /* 0x0B1AC4 */
        r->a[0] = effect;                       /* 0x0B1ACA */
    }
    r->d[1] |= 0xFFFFu;                           /* 0x0B1ACC */
    if (spawn_chain_effect(m, r, r->a[3], r->a[0], 0x10u, 0x0B1AE8u) < 0) /* 0x0B1AD0-0x0B1AE8 */
        return -1;
    /* 0x0B1AEC movem.l / rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[7] += 32u;
    return 0;
}

int Bb_0B168C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B168C movem.l */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[3]);

    uint32_t sp = r->a[7], a5 = r->a[5], active = a5 + 0x6A62u;
    count_effect(m, r, a5 + 0x6A74u);             /* 0x0B1690-0x0B1694 */
    uint16_t index = rd16(m, sp + 0x2Eu);         /* 0x0B169A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | index;
    uint8_t bit = (uint8_t)(1u << (index & 7u));  /* 0x0B169E */
    if (rd8(m, active) & bit)                     /* 0x0B16A2 */
        goto done;
    r->a[0] = rd32(m, sp + 0x2Au);               /* 0x0B16A6 */
    if (allocate_effect(m, r, 0x0B16B0u) < 0)    /* 0x0B16AA */
        return -1;
    if (r->sr & 1u)                              /* 0x0B16B0 */
        goto done;
    uint32_t effect = r->a[3], sequence = a5 + 0x6D3Bu;
    uint8_t serial = (rd8(m, sequence) + 1u) & 0xFu;
    wr8(m, sequence, serial);                    /* 0x0B16B4-0x0B16B8 */
    wr8(m, effect + 0x2Cu, serial);               /* 0x0B16BE */
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B16C4 */
    wr16(m, effect + 0x18u, 0x1717u);             /* 0x0B16CA */
    wr16(m, effect + 0x16u, 0u);                 /* 0x0B16D0 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0x26u)); /* 0x0B16D4 */
    wr8(m, effect + 0x14u, rd8(m, sp + 0x1Du));   /* 0x0B16DA */
    uint16_t round = rd16(m, a5 + 0xF8u);        /* 0x0B16E6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | round;
    wr8(m, effect + 0x22u, round == rd16(m, a5 + 0x1E2u) ? 0x10u : 0x12u); /* 0x0B16E0-0x0B16F0 */
    wr16(m, effect + 0x26u, 0u);                 /* 0x0B16F6 */
    wr16(m, effect + 0x28u, 1u);                 /* 0x0B16FA */
    wr16(m, effect + 0x2Au, 0u);                 /* 0x0B1700 */
    wr16(m, effect + 4u, 0x449u);                /* 0x0B1704 */
    wr8(m, effect + 0x15u, (uint8_t)index);       /* 0x0B170A-0x0B170E */
    wr8(m, active, rd8(m, active) | bit);         /* 0x0B1712 */
    if (!(rd8(m, r->a[0] + 3u) & 0x80u)) {      /* 0x0B1716-0x0B171C */
        wr8(m, effect, rd8(m, effect) | 2u);      /* 0x0B171E */
        wr8(m, effect + 0x2Au, 1u);             /* 0x0B1722 */
    }
    uint16_t x = rd16(m, sp + 0x22u) & 0xFFF8u;  /* 0x0B1728-0x0B1736 */
    wr16(m, effect + 6u, x + 4u);                /* 0x0B1738-0x0B173C */
    uint16_t y = rd16(m, sp + 0x1Eu) & 0xFFF8u;  /* 0x0B1740-0x0B174E */
    r->d[0] = y;
    wr16(m, effect + 0xAu, y + 7u);             /* 0x0B1750-0x0B1754 */
    if (spawn_chain_effect(m, r, effect, effect, 0xFu, 0x0B1770u) < 0) /* 0x0B1758-0x0B1770 */
        return -1;
    if (rd8(m, a5 - 0x7E62u) || !rd8(m, a5 + 0x21Cu) ||
        rd8(m, a5 - 0x326Bu) == 2u) {            /* 0x0B1774-0x0B1794 */
        wr16(m, a5 - 0x32B4u, 0x71u);            /* 0x0B1796 */
        r->a[7] -= 2u;                           /* 0x0B179C */
        wr16(m, r->a[7], 0x71u);
        push_long(m, r, 0x0B17A6u);              /* 0x0B17A0 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                           /* 0x0B17A6 */
    }
done:
    /* 0x0B17A8 movem.l / rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;
    return 0;
}
