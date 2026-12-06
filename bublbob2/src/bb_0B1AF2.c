/* ROM 0x0B1AF2: Allocate an effect that follows the supplied owner.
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

int Bb_0B1AF2(const f3mem_t *m, f3regs_t *r)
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
