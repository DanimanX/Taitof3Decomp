/* ROM 0x0C73D2: spawn a tracking effect sixteen pixels above its parent position. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t args = r->a[7] - 12u;

    wr32(m, args + 8u, r->a[5] - 0x60B8u);
    wr16(m, args + 6u, 0x40u);
    wr16(m, args + 4u, 0x2Bu);
    wr32(m, args, 0u);
    r->a[7] = args;
    push_long(m, r, ret);
    h_0174B2(m, r);
    r->a[7] += 12u;
    return rd32(m, args);
}

static uint32_t parent_speed(const f3mem_t *m, uint32_t parent)
{
    int32_t index = (int16_t)rd16(m, parent + 0x4Cu);
    return rd32(m, 0x01BCE0u + (uint32_t)(index * 4));
}


static uint32_t speed_magnitude(uint32_t speed)
{
    return (speed & 0x80000000u) ? 0u - speed : speed;
}

int Bb_0C73D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t parent = rd32(m, sp + 0x12u); /* 0x0C73D6 */

    uint32_t effect;

    push_movem(m, r, 0x4103u); /* 0x0C73D2 */
    uint32_t saved = r->a[7];
    r->a[0] = parent; /* 0x0C73D6 */

    effect = allocate_effect(m, r, 0x0C73F2u); /* 0x0C73DA–0x0C73F4 */
    r->a[6] = effect; /* 0x0C73F2 */
    if (effect == 0u) { /* 0x0C73F8–0x0C73FE */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C7400 */
        goto out; /* 0x0C7406 */
    }

    wr8(m, parent + 0x2u, rd8(m, parent + 0x2u) & ~0x20u); /* 0x0C740A */
    wr8(m, effect, 0x8Cu); /* 0x0C7410 */
    wr8(m, effect + 0x1u, 0x0u); /* 0x0C7414 */
    wr8(m, effect + 0x2u, 0x0u); /* 0x0C741A */
    wr16(m, effect + 0x4u, 0x0u); /* 0x0C7420 */
    wr16(m, effect + 0x10u, 0x0u); /* 0x0C7426 */
    wr16(m, effect + 0x12u, 0x0u); /* 0x0C742C */
    wr16(m, effect + 0x18u, 0x6666u); /* 0x0C7432 */
    wr16(m, effect + 0x16u, 0x0u); /* 0x0C7438 */
    wr8(m, effect + 0xEu, rd8(m, parent + 0x5Eu)); /* 0x0C743E */
    wr32(m, effect + 0x38u, 0xC3540u); /* 0x0C7444 */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C744C */
    wr16(m, effect + 0x3Cu, 0x0u); /* 0x0C7452 */
    wr32(m, effect + 0x30u, parent); /* 0x0C7458 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C745C */
    wr8(m, effect + 0x14u, rd8(m, sp + 0x5u)); /* 0x0C7462 */
    wr8(m, effect + 0x22u, 0x7u); /* 0x0C7468 */
    push_long(m, r, effect); /* 0x0C746E */
    push_long(m, r, 0x0C7476u); /* 0x0C7470 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C7476 */

    wr8(m, effect + 0xEu, rd8(m, parent + 0xEu)); /* 0x0C747A */
    uint32_t speed = speed_magnitude((uint32_t)((int32_t)parent_speed(m, parent) >> 2)); /* 0x0C7480–0x0C7492 */
    wr32(m, effect + 0x2Cu, speed); /* 0x0C7494 */
    wr32(m, effect + 0x28u, 0u); /* 0x0C7498 */
    if (rd8(m, parent + 3u) & 1u) /* 0x0C74A2–0x0C74A8 */
        wr8(m, effect, rd8(m, effect) | 2u); /* 0x0C74AC */
    wr32(m, effect + 6u, rd32(m, sp + 0xAu)); /* 0x0C74B0 */
    wr32(m, effect + 0xAu, rd32(m, sp + 6u) - 0x100000u); /* 0x0C74B6–0x0C74BC */
    wr8(m, effect + 0x23u, 0u); /* 0x0C74C4 */
    wr8(m, effect + 0x26u, 0u); /* 0x0C74C8 */
    wr8(m, effect + 0x27u, 0u); /* 0x0C74CC */
    wr16(m, effect + 0x24u, 0x78u); /* 0x0C74D0 */
out:
    r->d[0] = rd32(m, saved + 0u); /* 0x0C74D6 */
    r->d[1] = rd32(m, saved + 4u);
    r->a[0] = rd32(m, saved + 8u);
    r->a[6] = rd32(m, saved + 12u);
    r->a[7] = sp + 4u; /* 0x0C74DA */
    return 0;
}
