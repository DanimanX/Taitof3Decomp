/* ROM 0x0B1FC6: Create a moving animated effect with the owner's horizontal facing. */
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

int Bb_0B1FC6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B1FC6 movem.l */
    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    uint32_t sp = r->a[7], a5 = r->a[5];
    count_effect(m, r, a5 + 0x6A76u);             /* 0x0B1FCA-0x0B1FCE */
    r->a[0] = rd32(m, sp + 0x22u);               /* 0x0B1FD4 */
    if (allocate_effect(m, r, 0x0B1FDEu) < 0)    /* 0x0B1FD8 */
        return -1;
    if (r->sr & 1u)                              /* 0x0B1FDE */
        goto done;
    uint32_t effect = r->a[3];
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B1FE2 */
    wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0B1FE8 */
    wr16(m, effect + 0x18u, 0x1616u);             /* 0x0B1FEE */
    wr16(m, effect + 0x16u, 0u);                 /* 0x0B1FF4 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0x1Eu)); /* 0x0B1FF8 */
    wr8(m, effect + 0x14u, rd8(m, sp + 0x15u));   /* 0x0B1FFE */
    wr8(m, effect + 0x22u, 0x10u);                /* 0x0B2004 */
    wr16(m, effect + 0x26u, 0u);                 /* 0x0B200A */
    uint16_t index = rd16(m, sp + 0x26u);         /* 0x0B200E */
    wr8(m, effect + 0x15u, (uint8_t)index);       /* 0x0B2012 */
    uint16_t sound = rd16(m, 0x0B20AAu + 2 * (int16_t)index); /* 0x0B2016 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | sound;
    if (rd8(m, a5 - 0x7E62u) || !rd8(m, a5 + 0x21Cu) ||
        rd8(m, a5 - 0x326Bu) == 2u || sound == 0x8Bu) { /* 0x0B201C-0x0B203A */
        wr16(m, a5 - 0x32B4u, sound);               /* 0x0B203C */
        r->a[7] -= 2u;                             /* 0x0B2040 */
        wr16(m, r->a[7], sound);
        push_long(m, r, 0x0B2048u);                /* 0x0B2042 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                             /* 0x0B2048 */
    }

    wr32(m, effect + 0x2Cu, 0x10000u);            /* 0x0B204A */
    wr8(m, effect + 3u, rd8(m, effect + 3u) & ~1u); /* 0x0B2052 */
    if (!(rd8(m, r->a[0] + 3u) & 0x80u)) {      /* 0x0B2058-0x0B205E */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 1u); /* 0x0B2060 */
        wr32(m, effect + 0x2Cu, 0u - rd32(m, effect + 0x2Cu)); /* 0x0B2066 */
    }
    wr16(m, effect + 0x28u, 0x20u);              /* 0x0B206A */
    wr8(m, effect + 0x2Au, 1u);                  /* 0x0B2070 */
    wr32(m, effect + 6u, rd32(m, sp + 0x1Au));    /* 0x0B2076 */
    wr32(m, effect + 0xAu, rd32(m, sp + 0x16u) + 0x40000u); /* 0x0B207C-0x0B2082 */
    wr32(m, effect + 0x38u, 0x0B2A70u);           /* 0x0B2086 */
    wr16(m, effect + 0x3Eu, 0xFFFFu);             /* 0x0B208E */
    wr16(m, effect + 0x3Cu, 0u);                 /* 0x0B2094 */
    push_long(m, r, effect);                     /* 0x0B2098 */
    push_long(m, r, 0x0B20A0u);                   /* 0x0B209A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0B20A0 */
done:
    /* 0x0B20A4 movem.l / rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;
    return 0;
}
