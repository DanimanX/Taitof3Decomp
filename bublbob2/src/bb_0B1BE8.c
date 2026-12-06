/* ROM 0x0B1BE8: Create the animated effect at the center of a map tile.
 * Stack fix: wrote the 0x0174FE movem.l d0-d2/a0 save frame (SP-16..SP-4). */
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
    /* 0x0174FE movem.l d0-d2/a0,-(a7): write its save frame (the translated
     * Bb_0174FE omits the store) at SP-16/-12/-8/-4 with the values it saves. */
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
    if (rd8(m, r->a[5] - 0x326Bu) == 2u) {       /* 0x0B05E2-0x0B05E8 */
        uint8_t count = rd8(m, counter);
        wr8(m, counter, count == 0xFFu ? count : count + 1u); /* 0x0B05EA-0x0B05EE */
    }
}

int Bb_0B1BE8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B1BE8 movem.l */
    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    uint32_t sp = r->a[7];
    count_effect(m, r, r->a[5] + 0x6A73u);        /* 0x0B1BEC-0x0B1BF0 */
    r->a[0] = rd32(m, sp + 0x22u);               /* 0x0B1BF6 */
    if (allocate_effect(m, r, 0x0B1C00u) < 0)    /* 0x0B1BFA */
        return -1;
    if (r->sr & 1u)                              /* 0x0B1C00 */
        goto done;
    uint32_t effect = r->a[3];
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B1C04 */
    wr16(m, effect + 0x18u, 0x1616u);             /* 0x0B1C0A */
    wr16(m, effect + 0x16u, 0u);                 /* 0x0B1C10 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0x1Eu)); /* 0x0B1C14 */
    wr8(m, effect + 0x14u, rd8(m, sp + 0x15u));   /* 0x0B1C1A */
    wr8(m, effect + 0x22u, 0u);                   /* 0x0B1C20 */
    wr16(m, effect + 0x26u, 0u);                 /* 0x0B1C26 */
    wr8(m, effect + 0x2Au, 0u);                  /* 0x0B1C2C */
    wr8(m, effect + 0x15u, rd8(m, sp + 0x27u));  /* 0x0B1C2A, 0x0B1C30-0x0B1C34 */
    if (!(rd8(m, r->a[0] + 3u) & 0x80u)) {      /* 0x0B1C38-0x0B1C3E */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 1u); /* 0x0B1C40 */
        wr8(m, effect + 0x2Au, 1u);             /* 0x0B1C46 */
    }
    uint16_t x = rd16(m, sp + 0x1Au) & 0xFFF8u;  /* 0x0B1C4C-0x0B1C5A */
    wr16(m, effect + 6u, x + 4u);                /* 0x0B1C5C-0x0B1C60 */
    wr16(m, effect + 0x2Cu, x);                  /* 0x0B1C64 */
    uint16_t y = rd16(m, sp + 0x16u) & 0xFFF8u;  /* 0x0B1C68-0x0B1C76 */
    r->d[0] = y;
    wr16(m, effect + 0xAu, y + 7u);              /* 0x0B1C78-0x0B1C7C */
    wr16(m, effect + 0x2Eu, y);                  /* 0x0B1C80 */
    wr32(m, effect + 0x38u, 0x0B2A38u);           /* 0x0B1C84 */
    wr16(m, effect + 0x3Eu, 0xFFFFu);             /* 0x0B1C8C */
    wr16(m, effect + 0x3Cu, 0u);                 /* 0x0B1C92 */
    push_long(m, r, effect);                     /* 0x0B1C96 */
    push_long(m, r, 0x0B1C9Eu);                   /* 0x0B1C98 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0B1C9E */
done:
    /* 0x0B1CA2 movem.l / rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;
    return 0;
}
