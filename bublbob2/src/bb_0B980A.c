#include "bb_auto.h"

/* ROM 0x0B035C: allocate an effect from the pool and clear its base fields. */
static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x60B8u);                /* 0x0B035C */
    push_word(m, r, 0x40u);                            /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                            /* 0x0B0364 */
    push_long(m, r, 0u);                               /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                        /* 0x0B036E */
    Bb_0174FE(m, r);
    uint32_t slot = rd32(m, r->a[7]);                  /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                                    /* 0x0B0376 */
    if (slot != 0u) {                                  /* 0x0B037A-0x0B0386 */
        wr32(m, slot, 0x8C000000u);                    /* 0x0B0388-0x0B038A */
        wr16(m, slot + 4u, 0u);                        /* 0x0B038E */
        wr32(m, slot + 6u, 0u);                        /* 0x0B0392 */
        wr32(m, slot + 0xAu, 0u);                      /* 0x0B0396 */
        wr8(m, slot + 0xEu, 0u);                       /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);                     /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);                /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);                      /* 0x0B03A8 */
    }
    r->sr = (uint16_t)((r->sr & ~1u) | (slot == 0u));    /* 0x0B0382 / 0x0B03AC */
    r->a[7] += 4u;                                     /* 0x0B0386 / 0x0B03B0 */
    return slot;
}

static int sound_enabled(const f3mem_t *m, uint32_t a5)
{
    return rd8(m, a5 - 0x7E62u) != 0u ||
           rd8(m, a5 + 0x21Cu) == 0u ||
           rd8(m, a5 - 0x326Bu) == 2u;
}

/* ROM 0x0B980A: create one of the four boss projectiles and initialize its animation. */
int Bb_0B980A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t index = rd16(m, a5 + 0x6E32u);

    push_movem(m, r, 0x09C3u);                         /* 0x0B980A */
    r->a[0] = rd32(m, sp + 0x12u);                     /* 0x0B980E */
    if ((int16_t)index <= 3) {                          /* 0x0B9812-0x0B9818 */
        push_long(m, r, 0x0B9822u);                    /* 0x0B981C */
        uint32_t slot = allocate_effect(m, r);
        if (slot != 0u) {                              /* 0x0B9822 */
            uint32_t i = (uint32_t)(int32_t)(int16_t)index;
            wr8(m, slot + 2u, rd8(m, slot + 2u) | 0x40u); /* 0x0B9826 */
            r->d[1] = set_word(r->d[1], index);         /* 0x0B982C */
            wr32(m, slot + 0x38u, rd32(m, 0x0B9900u + 4u * i)); /* 0x0B9830 */
            wr16(m, slot + 6u, rd16(m, 0x0B9930u + 2u * i)); /* 0x0B9838 */
            wr16(m, slot + 0xAu, rd16(m, 0x0B9938u + 2u * i)); /* 0x0B9840 */
            wr32(m, slot + 0x2Cu, rd32(m, 0x0B9910u + 4u * i)); /* 0x0B9848 */
            wr32(m, slot + 0x28u, rd32(m, 0x0B9920u + 4u * i)); /* 0x0B9850 */
            r->a[0] = rd32(m, 0x0B98F0u + 4u * i);    /* 0x0B9858 */
            push_long(m, r, 0x07FEC0u);                /* 0x0B985E */
            push_word(m, r, 0x22u);                    /* 0x0B9864 */
            push_long(m, r, r->a[0]);                  /* 0x0B9868 */
            push_long(m, r, 0x0B9870u);                /* 0x0B986A */
            Bb_01B434_copy(m, r);
            r->a[7] += 10u;                            /* 0x0B9870 */
            wr16(m, slot + 0x18u, 0x6C6Cu);            /* 0x0B9874 */
            wr16(m, slot + 0x16u, 0u);                 /* 0x0B987A */
            wr32(m, slot + 0x34u, rd32(m, sp + 0xEu)); /* 0x0B987E */
            wr8(m, slot + 0x14u, rd8(m, sp + 5u));     /* 0x0B9884 */
            wr8(m, slot + 0x22u, 0u);                  /* 0x0B988A */
            wr8(m, slot + 0xEu, 0xACu);                /* 0x0B9890 */
            if (sound_enabled(m, a5)) {                /* 0x0B9896-0x0B98B6 */
                wr16(m, a5 - 0x32B4u, 0x6Eu);          /* 0x0B98B8 */
                push_word(m, r, 0x6Eu);                /* 0x0B98BE */
                push_long(m, r, 0x0B98C8u);            /* 0x0B98C2 */
                if (Bb_0F42E6(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                         /* 0x0B98C8 */
            }
            wr16(m, slot + 0x3Eu, 0xFFFFu);            /* 0x0B98CA */
            wr16(m, slot + 0x3Cu, 0u);                 /* 0x0B98D0 */
            push_long(m, r, slot);                     /* 0x0B98D4 */
            push_long(m, r, 0x0B98DCu);                /* 0x0B98D6 */
            if (Bb_0431AE(m, r) < 0)
                return -1;
            r->a[7] += 4u;                             /* 0x0B98DC */
            wr16(m, a5 + 0x6E32u, (uint16_t)(index + 1u)); /* 0x0B98E0 */
        }
    }

    r->d[0] = rd32(m, sp - 24u);                        /* 0x0B98E4 */
    r->d[1] = rd32(m, sp - 20u);
    r->d[6] = rd32(m, sp - 16u);
    r->d[7] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[3] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                 /* 0x0B98E8 */
    return 0;
}
