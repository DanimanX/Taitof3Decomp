/* ROM 0x0B997E: spawn a boss projectile effect, register it, and attach a sparkle via 0x0AFC24. */
/* Stack fidelity: own d0-d1/a0/a3 movem save (a7-16..-4) and 0x0174FE's d0-d2/a0
 * save inside 0x0B035C. */
#include "bb_auto.h"

/* ROM 0x0B035C: allocate an effect from the pool and clear its base fields. */
static uint32_t h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x60B8u);        /* 0x0B035C */
    push_word(m, r, 0x40u);                    /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                    /* 0x0B0364 */
    push_long(m, r, 0u);                       /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                /* 0x0B036E */
    wr32(m, r->a[7] - 16u, r->d[0]);           /* 0x0174FE movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    Bb_0174FE(m, r);
    uint32_t slot = rd32(m, r->a[7]);          /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                            /* 0x0B0376 */
    if (slot != 0u) {                          /* 0x0B037A-0x0B0386 */
        wr32(m, slot, 0x8C000000u);            /* 0x0B0388-0x0B038A */
        wr16(m, slot + 4u, 0u);                /* 0x0B038E */
        wr32(m, slot + 6u, 0u);                /* 0x0B0392 */
        wr32(m, slot + 0xAu, 0u);              /* 0x0B0396 */
        wr8(m, slot + 0xEu, 0u);               /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);             /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);        /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);              /* 0x0B03A8 */
    }
    r->sr = (uint16_t)((r->sr & ~1u) | (slot == 0u)); /* 0x0B0382 / 0x0B03AC */
    r->a[7] += 4u;                             /* 0x0B0386 / 0x0B03B0 */
    return slot;
}

int Bb_0B997E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    uint32_t saved_a0 = r->a[0], saved_a3 = r->a[3];
    uint32_t parent = rd32(m, sp + 0x12u);     /* 0x0B9982 */
    uint32_t slot;

    r->a[7] -= 0x10u;                          /* 0x0B997E movem.l d0-d1/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, saved_d0);
    wr32(m, r->a[7] + 4u, saved_d1);
    wr32(m, r->a[7] + 8u, saved_a0);
    wr32(m, r->a[7] + 12u, saved_a3);
    r->a[0] = parent;
    push_long(m, r, 0x0B998Cu);                /* 0x0B9986 */
    slot = h_0B035C(m, r);
    if (slot != 0u) {                          /* 0x0B998C */
        uint8_t toggle;

        wr32(m, slot + 0x30u, parent);         /* 0x0B9990 */
        wr8(m, slot + 2u, rd8(m, slot + 2u) | 0x40u); /* 0x0B9994 */
        wr16(m, slot + 0x18u, 0x6C6Cu);        /* 0x0B999A */
        wr16(m, slot + 0x16u, 0u);             /* 0x0B99A0 */
        wr32(m, slot + 0x34u, rd32(m, sp + 0xEu)); /* 0x0B99A4 */
        wr8(m, slot + 0x14u, rd8(m, sp + 5u)); /* 0x0B99AA */
        wr8(m, slot + 0x22u, 7u);              /* 0x0B99B0 */
        wr32(m, slot + 6u, rd32(m, sp + 0xAu)); /* 0x0B99B6 */
        wr32(m, slot + 0xAu, rd32(m, sp + 6u)); /* 0x0B99BC */
        wr16(m, slot + 0x2Cu, 1u);             /* 0x0B99C2 */
        wr16(m, slot + 0x28u, rd16(m, a5 + 0x6E30u)); /* 0x0B99C8 */
        wr16(m, slot + 0x2Eu, 4u);             /* 0x0B99CE */
        toggle = (uint8_t)((rd8(m, a5 + 0x6E3Eu) + 1u) & 1u); /* 0x0B99D4-0x0B99D8 */
        wr8(m, a5 + 0x6E3Eu, toggle);
        wr32(m, slot + 0x38u, toggle == 0u ? 0x000B89CCu : 0x000B89E0u); /* 0x0B99DE-0x0B99EC */
        wr16(m, slot + 0x3Eu, 0xFFFFu);        /* 0x0B99F4 */
        wr16(m, slot + 0x3Cu, 0u);             /* 0x0B99FA */
        push_long(m, r, slot);                 /* 0x0B99FE */
        push_long(m, r, 0x0B9A06u);            /* 0x0B9A00 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0B9A06 */
        r->a[0] = slot;                        /* 0x0B9A0A */
        push_word(m, r, 0x134u);               /* 0x0B9A0C */
        push_word(m, r, rd16(m, slot + 6u));   /* 0x0B9A10 */
        push_word(m, r, rd16(m, slot + 0xAu)); /* 0x0B9A14 */
        push_long(m, r, 0x0B9A1Eu);            /* 0x0B9A18 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0B9A1E */
        if ((r->sr & 1u) == 0u) {              /* 0x0B9A22 */
            uint32_t sparkle = r->a[3];

            wr16(m, sparkle + 0x2Cu, 9u);      /* 0x0B9A24 */
            wr16(m, sparkle + 0x12u, (uint16_t)(rd16(m, r->a[0] + 0x12u) - 1u)); /* 0x0B9A2A-0x0B9A30 */
        }
    }
    r->d[0] = saved_d0;                        /* 0x0B9A34 */
    r->d[1] = saved_d1;
    r->a[0] = saved_a0;
    r->a[3] = saved_a3;
    r->a[7] = sp + 4u;                         /* 0x0B9A38 */
    return 0;
}
