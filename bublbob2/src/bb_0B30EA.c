/* ROM 0x0B30EA: spawn eight animated effects with radial velocities.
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

int Bb_0B30EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d7 = r->d[7];
    uint32_t a0 = r->a[0], a3 = r->a[3];
    push_movem(m, r, 0x0983u);                /* 0x0B30EA */

    for (int i = 7; i >= 0; --i) {            /* 0x0B30EE, 0x0B315E */
        uint32_t index = (uint32_t)i;
        r->d[7] = set_word(d7, (uint16_t)index);
        push_long(m, r, 0x0B30F8u);           /* 0x0B30F2 */
        uint32_t effect = allocate_effect(m, r);
        if (effect == 0u)                     /* 0x0B30F8 */
            continue;

        wr16(m, effect + 0x18u, 0x1616u);    /* 0x0B30FC */
        wr32(m, effect + 0x34u, rd32(m, sp + 0x0Eu)); /* 0x0B3102 */
        wr8(m, effect + 0x14u, rd8(m, sp + 5u)); /* 0x0B3108 */
        wr8(m, effect + 0x22u, 0x38u);       /* 0x0B310E */
        wr16(m, effect + 0x26u, 0u);         /* 0x0B3114 */
        r->d[0] = set_word(r->d[0], rd16(m, sp + 0x16u)); /* 0x0B3118 */
        wr8(m, effect + 0x15u, (uint8_t)r->d[0]); /* 0x0B311C */
        wr32(m, effect + 6u, rd32(m, sp + 10u)); /* 0x0B3120 */
        wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0B3126 */
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + 4u); /* 0x0B312C */
        wr32(m, effect + 0x38u, 0x0B51B6u);  /* 0x0B3130 */
        wr16(m, effect + 0x3Eu, 0xFFFFu);     /* 0x0B3138 */
        wr16(m, effect + 0x3Cu, 0u);         /* 0x0B313E */
        push_long(m, r, effect);             /* 0x0B3142 */
        push_long(m, r, 0x0B314Au);          /* 0x0B3144 */
        Bb_0431AE(m, r);
        r->a[7] += 4u;                        /* 0x0B314A */
        wr32(m, effect + 0x2Cu, rd32(m, 0x0B3168u + 4u * index)); /* 0x0B314E */
        wr32(m, effect + 0x28u, rd32(m, 0x0B3188u + 4u * index)); /* 0x0B3156 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[3] = a3;                            /* 0x0B3162 */
    r->a[7] = sp + 4u;                       /* 0x0B3166 */
    return 0;
}
