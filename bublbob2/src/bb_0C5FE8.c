/* ROM 0x0C5FE8: allocate a projectile and initialize its animation, direction and velocity. */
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

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C5FE8(const f3mem_t *m, f3regs_t *r)
{

    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu); /* 0x0C5FE8 */
    uint32_t parent = r->a[0] = rd32(m, sp + 0x12u); /* 0x0C5FEC */
    uint32_t effect = r->a[6] = allocate_effect(m, r, 0x0C6008u); /* 0x0C5FF0–0x0C6014 */
    if (!effect) {
        wr8(m, parent + 0x2u, rd8(m, parent + 0x2u) | 0x20u); /* 0x0C6016–0x0C601C */
        goto done;
    }

    wr8(m, effect, 0x8Cu); /* 0x0C6020 */
    wr8(m, effect + 1u, 0u); /* 0x0C6024 */
    wr8(m, effect + 2u, 0u); /* 0x0C602A */
    wr16(m, effect + 4u, 0u); /* 0x0C6030 */
    wr16(m, effect + 0x10u, 0x7070u); /* 0x0C6036 */
    wr16(m, effect + 0x12u, 0u); /* 0x0C603C */
    wr16(m, effect + 0x18u, 0x2828u); /* 0x0C6042 */
    wr16(m, effect + 0x16u, 0u); /* 0x0C6048 */
    wr8(m, effect + 0x2u, rd8(m, effect + 0x2u) & ~0x40u); /* 0x0C604E */
    wr8(m, effect + 0xEu, rd8(m, parent + 0x5Eu)); /* 0x0C6054 */
    wr8(m, effect + 0x3u, rd8(m, effect + 0x3u) | 0x40u); /* 0x0C605A */
    wr32(m, effect + 0x38u, 0x0C33FCu); /* 0x0C6060 */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C6068 */
    wr16(m, effect + 0x3Cu, 0u); /* 0x0C606E */
    wr32(m, effect + 0x30u, parent); /* 0x0C6074 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C6078 */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u)); /* 0x0C607E */
    wr8(m, effect + 0x22u, 6u); /* 0x0C6084 */
    animate(m, r, 0x0C6092u); /* 0x0C608A–0x0C6092 */
    wr8(m, effect + 0x26u, 3u); /* 0x0C6096 */
    if (rd8(m, parent + 0xEu) == 0x98u) /* 0x0C609C–0x0C60A4 */
        wr8(m, effect + 0x26u, 6u);

    int32_t speed_index = (int16_t)rd16(m, parent + 0x4Cu); /* 0x0C60AA */
    uint32_t velocity = rd32(m, 0x01BCE0u + (uint32_t)(speed_index * 4)) + 0xC000u; /* 0x0C60AE–0x0C60B6 */
    uint16_t dx = 8u; /* 0x0C60BC */
    if (rd8(m, parent + 3u) & 1u) { /* 0x0C60C0–0x0C60CA */
        velocity = 0u - velocity;
        dx = (uint16_t)-dx;
    }
    wr32(m, effect + 6u, rd32(m, sp + 0xAu)); /* 0x0C60CC */
    wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0C60D2 */
    wr16(m, effect + 6u, rd16(m, effect + 6u) + dx); /* 0x0C60D8 */
    wr8(m, effect + 0x23u, 0xAu); /* 0x0C60DC */
    wr32(m, effect + 0x2Cu, velocity); /* 0x0C60E2 */
    wr32(m, effect + 0x28u, 0x4000u); /* 0x0C60E6 */
done:
    /* 0x0C60EE restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[6] = rd32(m, r->a[7] + 32u);
    r->a[7] = sp + 4u;
    return 0;
}
