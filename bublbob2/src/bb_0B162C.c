/* ROM 0x0B162C: Allocate the timed effect with its initial countdown.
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

int Bb_0B162C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B162C movem.l */
    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    uint32_t sp = r->a[7];
    r->a[0] = rd32(m, sp + 0x22u);                /* 0x0B1630 */
    if (allocate_effect(m, r, 0x0B163Au) < 0)     /* 0x0B1634 */
        return -1;
    if (!(r->sr & 1u)) {                         /* 0x0B163A */
        uint32_t effect = r->a[3];
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0B163C */
        wr16(m, effect + 0x26u, 0u);              /* 0x0B1642 */
        wr16(m, effect + 0x18u, 0u);              /* 0x0B1646 */
        wr32(m, effect + 0x34u, rd32(m, sp + 0x1Eu)); /* 0x0B164C */
        wr8(m, effect + 0x14u, rd8(m, sp + 0x15u)); /* 0x0B1652 */
        wr8(m, effect + 0x22u, 0u);               /* 0x0B1658 */
        wr8(m, effect, rd8(m, effect) & ~4u);     /* 0x0B165C */
        wr8(m, effect + 0x2Cu, 0x1Du);            /* 0x0B1660 */
    }
    /* 0x0B1666 movem.l / rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;
    return 0;
}
