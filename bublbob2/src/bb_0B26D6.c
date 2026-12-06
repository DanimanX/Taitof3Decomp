/* ROM 0x0B26D6: initialize the falling effect and its four display entries.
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

int Bb_0B26D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0], a3 = r->a[3];

    push_movem(m, r, 0x0903u);                /* 0x0B26D6 */
    r->a[0] = rd32(m, sp + 0x12u);            /* 0x0B26DA */
    push_long(m, r, 0x0B26E4u);               /* 0x0B26DE */
    uint32_t effect = allocate_effect(m, r);
    if (effect == 0u)                         /* 0x0B26E4 */
        goto done;

    wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0B26E8 */
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B26EE */
    wr16(m, effect + 4u, 0x11C6u);           /* 0x0B26F4 */
    wr8(m, effect + 0xEu, 0u);               /* 0x0B26FA */
    wr16(m, effect + 0x18u, 0u);             /* 0x0B26FE */
    wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0B2704 */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u)); /* 0x0B270A */
    wr8(m, effect + 0x22u, 0u);              /* 0x0B2710 */
    wr16(m, effect + 0x26u, 0xE0u);          /* 0x0B2716 */
    wr8(m, a5 + 0x6D3Au, 0xFFu);             /* 0x0B271C */
    wr16(m, effect + 0x30u, 0x0900u);        /* 0x0B2722 */
    wr32(m, effect + 6u, 0x00A00000u);       /* 0x0B2728 */
    wr32(m, effect + 0xAu, 0xFFF00000u);     /* 0x0B2730 */
    wr8(m, effect + 0x2Cu, 0x78u);           /* 0x0B2738 */
    wr16(m, a5 + 0x6D30u, 0x20u);            /* 0x0B273E */
    wr32(m, a5 + 0x6D32u, 0xC0C0C0C0u);     /* 0x0B2744 */
    wr32(m, a5 + 0x6D36u, 0xC0C0C0C0u);     /* 0x0B274C */

    uint32_t entry = a5 - 0x10E0u + 0x5Cu;   /* 0x0B2758-0x0B275C */
    for (int i = 3; i >= 0; --i, entry -= 10u) { /* 0x0B2754, 0x0B2776-0x0B277A */
        wr32(m, entry, rd32(m, 0x0B2788u + 4u * (uint32_t)i)); /* 0x0B2762 */
        if (rd8(m, a5 + 0x6A4Cu + (uint32_t)i) != 0u) /* 0x0B2768-0x0B276E */
            wr32(m, entry, 0x065860u);       /* 0x0B2770 */
    }

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[3] = a3;                            /* 0x0B2614 / 0x0B277E */
    r->a[7] = sp + 4u;                       /* 0x0B2618 / 0x0B2782 */
    return 0;
}
