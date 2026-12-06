/* ROM 0x0B259E: create the round-dependent effect and start its animation.
 * Stack fix: wrote the 0x0174FE movem.l d0-d2/a0 save frame (SP-16..SP-4). */
#include "bb_auto.h"

/* 0x0B035C: allocate and initialize an effect slot (also in bb_018158.c). */
static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x60B8u);       /* 0x0B035C */
    push_word(m, r, 0x40u);                    /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                    /* 0x0B0364 */
    push_long(m, r, 0u);                       /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                /* 0x0B036E */
    /* 0x0174FE movem.l d0-d2/a0,-(a7): the translated Bb_0174FE omits the
     * store, so write its save frame here with the values it saves. */
    wr32(m, r->a[7] - 16u, r->d[0]);
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    Bb_0174FE(m, r);
    uint32_t slot = rd32(m, r->a[7]);          /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                            /* 0x0B0376 */
    if (slot == 0u) {                          /* 0x0B037A-0x0B0386 */
        r->sr |= 1u;
    } else {
        wr32(m, slot, 0x8C000000u);            /* 0x0B0388-0x0B038A */
        wr16(m, slot + 4u, 0u);                /* 0x0B038E */
        wr32(m, slot + 6u, 0u);                /* 0x0B0392 */
        wr32(m, slot + 0xAu, 0u);              /* 0x0B0396 */
        wr8(m, slot + 0xEu, 0u);               /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);             /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);        /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);              /* 0x0B03A8 */
        r->sr &= (uint16_t)~1u;                /* 0x0B03AC */
    }
    r->a[7] += 4u;                             /* 0x0B0386 / 0x0B03B0 */
    return slot;
}

int Bb_0B259E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0], a3 = r->a[3];

    push_movem(m, r, 0x0903u);                /* 0x0B259E */
    r->a[0] = rd32(m, sp + 0x12u);            /* 0x0B25A2 */
    push_long(m, r, 0x0B25ACu);               /* 0x0B25A6 */
    uint32_t effect = allocate_effect(m, r);
    if (effect == 0u)                         /* 0x0B25AC */
        goto done;

    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B25B0 */
    uint16_t round = (rd16(m, r->a[5] + 0xF6u) - 1u) & 0x1Fu; /* 0x0B25B6-0x0B25BC */
    r->d[0] = set_word(r->d[0], round);
    uint32_t script = rd32(m, 0x0B261Eu + 4u * round); /* 0x0B25C0 */
    wr32(m, effect + 0x38u, script);
    if (script == 0u) {                       /* 0x0B25C8 */
        wr32(m, effect, 0u);                 /* 0x0B261A */
        goto done;                            /* 0x0B261C */
    }

    wr16(m, effect + 0x3Eu, 0xFFFFu);         /* 0x0B25CC */
    wr16(m, effect + 0x3Cu, 0u);              /* 0x0B25D2 */
    push_long(m, r, effect);                  /* 0x0B25D6 */
    push_long(m, r, 0x0B25DEu);               /* 0x0B25D8 */
    Bb_0431AE(m, r);
    r->a[7] += 4u;                            /* 0x0B25DE */
    wr16(m, effect + 0x18u, 0u);              /* 0x0B25E2 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0x0Eu)); /* 0x0B25E8 */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u));  /* 0x0B25EE */
    wr8(m, effect + 0x22u, 0u);               /* 0x0B25F4 */
    wr16(m, effect + 0x26u, 0u);              /* 0x0B25FA */
    wr32(m, effect + 6u, 0x00A00000u);        /* 0x0B25FE */
    wr32(m, effect + 0xAu, 0xFFF00000u);      /* 0x0B2606 */
    wr8(m, effect + 0x2Cu, 0x3Cu);            /* 0x0B260E */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[3] = a3;                             /* 0x0B2614 */
    r->a[7] = sp + 4u;                        /* 0x0B2618 */
    return 0;
}
