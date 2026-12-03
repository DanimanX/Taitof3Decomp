/* ROM 0x0B2276: spawn a homing shot and reserve an eligible enemy target. */
#include "bb_auto.h"

/* 0x0B035C: allocate and initialize an effect slot (also in bb_018158.c). */
static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x60B8u);       /* 0x0B035C */
    push_word(m, r, 0x40u);                    /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                    /* 0x0B0364 */
    push_long(m, r, 0u);                       /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                /* 0x0B036E */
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

/* ROM 0x0B0D24: find a live enemy with fewer than five reservations. */
static void reserve_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0CE0u);                /* 0x0B0D24 */
    uint32_t counts = r->a[5] + 0x6D0Cu;     /* 0x0B0D28 */
    if (rd16(m, sp + 10u) != 0u)              /* 0x0B0D2C-0x0B0D30 */
        counts += 0x10u;                      /* 0x0B0D32 */

    uint32_t enemy = 0x404148u;               /* 0x0B0D36 */
    for (uint16_t i = 0; i < 16u; ++i, enemy += 0x80u) { /* 0x0B0D3C-0x0B0D42, 0x0B0D68-0x0B0D70 */
        uint8_t reservations = rd8(m, counts + i);
        if ((rd8(m, enemy) & 0x80u) && (int8_t)reservations < 5 &&
            rd16(m, enemy + 0x3Eu) != 0u) {   /* 0x0B0D42-0x0B0D58 */
            wr8(m, counts + i, reservations + 1u); /* 0x0B0D5A */
            wr16(m, sp + 4u, i);              /* 0x0B0D5E */
            wr32(m, sp + 6u, enemy);          /* 0x0B0D62 */
            goto done;                       /* 0x0B0D66 */
        }
    }
    wr16(m, sp + 4u, 0u);                     /* 0x0B0D74 */
    wr32(m, sp + 6u, 0u);                     /* 0x0B0D7A */
done:
    r->a[7] = sp + 4u;                        /* 0x0B0D82-0x0B0D86 */
}

int Bb_0B2276(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0], a3 = r->a[3];
    push_movem(m, r, 0x0903u);                 /* 0x0B2276 */
    r->a[0] = rd32(m, sp + 0x12u);             /* 0x0B227A */
    push_long(m, r, 0x0B2284u);                /* 0x0B227E */
    uint32_t shot = allocate_effect(m, r);
    if (shot == 0u)                             /* 0x0B2284 */
        goto done;

    wr8(m, shot + 2u, rd8(m, shot + 2u) | 0x40u); /* 0x0B2288 */
    wr8(m, shot + 3u, rd8(m, shot + 3u) | 0x40u); /* 0x0B228E */
    wr16(m, shot + 0x18u, 0x1212u);            /* 0x0B2294 */
    wr16(m, shot + 0x16u, 0u);                 /* 0x0B229A */
    wr32(m, shot + 0x34u, rd32(m, sp + 0x0Eu)); /* 0x0B229E */
    wr8(m, shot + 0x14u, rd8(m, sp + 5u));      /* 0x0B22A4 */
    wr8(m, shot + 0x22u, 0x38u);               /* 0x0B22AA */
    wr16(m, shot + 0x26u, 0u);                 /* 0x0B22B0 */
    push_long(m, r, 0x0B22BAu);                /* 0x0B22B4 */
    Bb_00657A(m, r);
    uint32_t seed = rd32(m, a5 - 0xAFAu);      /* 0x0B22BA */
    r->d[0] = seed & 0xFFFF00FFu;              /* 0x0B22BE */
    push_word(m, r, (uint8_t)seed);            /* 0x0B22C2 */
    push_word(m, r, 0x40u);                    /* 0x0B22C4 */
    push_long(m, r, 0u);                       /* 0x0B22C8 */
    push_long(m, r, 0u);                       /* 0x0B22CE */
    push_long(m, r, 0x0B22DAu);                /* 0x0B22D4 */
    Bb_0BDD3E(m, r);
    wr32(m, shot + 0x2Cu, rd32(m, r->a[7] + 4u)); /* 0x0B22DA */
    wr32(m, shot + 0x28u, rd32(m, r->a[7]));   /* 0x0B22E0 */
    r->a[7] += 12u;                            /* 0x0B22E4 */

    uint16_t owner = rd16(m, sp + 0x16u);      /* 0x0B22E8 */
    wr8(m, shot + 0x15u, (uint8_t)owner);      /* 0x0B22EC */
    uint16_t sound = rd16(m, 0x0B23BAu + (uint32_t)(int32_t)(int16_t)owner * 2u); /* 0x0B22F0 */
    r->d[0] = set_word(r->d[0], sound);
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u || sound == 0x8Bu) { /* 0x0B22F6-0x0B2314 */
        wr16(m, a5 - 0x32B4u, sound);         /* 0x0B2316 */
        push_word(m, r, sound);                /* 0x0B231A */
        push_long(m, r, 0x0B2322u);            /* 0x0B231C */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0B2322 */
    }
    if (!(rd8(m, r->a[0] + 3u) & 0x80u)) {    /* 0x0B2324-0x0B232A */
        wr8(m, shot + 3u, rd8(m, shot + 3u) | 1u); /* 0x0B232C */
        wr32(m, shot + 0x2Cu, 0u - rd32(m, shot + 0x2Cu)); /* 0x0B2332 */
    }
    uint16_t frame = (rd16(m, a5 + 0x6A5Eu) + 1u) & 0xFu; /* 0x0B2336-0x0B233A */
    wr16(m, a5 + 0x6A5Eu, frame);
    r->d[0] = set_word(r->d[0], frame);        /* 0x0B2340 */
    wr16(m, shot + 4u, rd16(m, 0x0B239Au + 2u * frame)); /* 0x0B2344 */
    r->d[0] = set_word(r->d[0], rd8(m, shot + 0x15u) & 1u); /* 0x0B234C-0x0B2350 */
    push_word(m, r, (uint16_t)r->d[0]);        /* 0x0B2354 */
    push_long(m, r, 0u);                       /* 0x0B2356 */
    push_word(m, r, 0u);                       /* 0x0B235C */
    push_long(m, r, 0x0B2366u);                /* 0x0B2360 */
    reserve_target(m, r);
    wr16(m, shot + 0x26u, rd16(m, r->a[7]));   /* 0x0B2366 */
    uint32_t enemy = rd32(m, r->a[7] + 2u);     /* 0x0B236A */
    r->a[7] += 8u;                             /* 0x0B236E */
    if (enemy != 0u) {                         /* 0x0B2370-0x0B2376 */
        wr32(m, shot + 0x30u, enemy);          /* 0x0B2378 */
        wr32(m, shot + 6u, rd32(m, sp + 10u)); /* 0x0B237C */
        wr32(m, shot + 0xAu, rd32(m, sp + 6u)); /* 0x0B2382 */
        wr16(m, shot + 0xAu, rd16(m, shot + 0xAu) + 8u); /* 0x0B2388 */
    } else {
        wr8(m, shot + 0x22u, 0u);              /* 0x0B238E */
        wr32(m, shot, 0u);                     /* 0x0B2392 */
    }

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[3] = a3;                              /* 0x0B2394 */
    r->a[7] = sp + 4u;                         /* 0x0B2398 */
    return 0;
}
