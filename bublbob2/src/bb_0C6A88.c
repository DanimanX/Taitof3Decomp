/* ROM 0x0C6A88: spawn five effects in a fan governed by the shared angle byte. */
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

static int decrement_counter(f3regs_t *r)
{
    uint16_t count = (uint16_t)(r->d[3] - 1u);
    r->d[3] = set_word(r->d[3], count);
    return count != 0xFFFFu;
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


static int set_velocity(const f3mem_t *m, f3regs_t *r, uint32_t effect,
                        uint8_t angle, uint16_t speed)
{
    push_word(m, r, angle); /* 0x0C6B78–0x0C6B88 */
    push_word(m, r, speed);
    push_long(m, r, 0u);
    push_long(m, r, 0u);
    push_long(m, r, 0x0C6B8Eu);
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, effect + 0x2Cu, rd32(m, r->a[7] + 4u)); /* 0x0C6B8E */
    wr32(m, effect + 0x28u, rd32(m, r->a[7]));
    r->a[7] += 12u;
    return 0;
}

int Bb_0C6A88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t parent = rd32(m, sp + 0x12u); /* 0x0C6A8C */

    uint32_t effect;

    push_movem(m, r, 0x411Fu); /* 0x0C6A88 */
    uint32_t saved = r->a[7];
    r->a[0] = parent; /* 0x0C6A8C */
    r->d[2] = 0u; /* 0x0C6A90 */
    r->d[3] = set_word(r->d[3], 4u); /* 0x0C6A92 */
    do {
        effect = allocate_effect(m, r, 0x0C6AAEu); /* 0x0C6A96–0x0C6AB0 */
        r->a[6] = effect; /* 0x0C6AAE */
        if (effect == 0u) { /* 0x0C6AB4–0x0C6ABA */
            wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C6ABC */
            break; /* 0x0C6AC2 */
        }

        wr8(m, effect, 0x8Cu); /* 0x0C6AC6 */
        wr8(m, effect + 0x1u, 0x0u); /* 0x0C6ACA */
        wr8(m, effect + 0x2u, 0x0u); /* 0x0C6AD0 */
        wr16(m, effect + 0x4u, 0x0u); /* 0x0C6AD6 */
        wr16(m, effect + 0x10u, 0x0u); /* 0x0C6ADC */
        wr16(m, effect + 0x12u, 0x0u); /* 0x0C6AE2 */
        wr16(m, effect + 0x18u, 0x2828u); /* 0x0C6AE8 */
        wr16(m, effect + 0x16u, 0x0u); /* 0x0C6AEE */
        wr8(m, effect + 0xEu, 0x0u); /* 0x0C6AF4 */
        wr32(m, effect + 0x38u, 0xC3508u); /* 0x0C6AFA */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C6B02 */
        wr16(m, effect + 0x3Cu, 0x0u); /* 0x0C6B08 */
        wr32(m, effect + 0x30u, parent); /* 0x0C6B0E */
        wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C6B12 */
        wr8(m, effect + 0x14u, rd8(m, sp + 0x5u)); /* 0x0C6B18 */
        wr8(m, effect + 0x22u, 0x0u); /* 0x0C6B1E */
        wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C6B24 */
        wr8(m, effect + 0x2u, rd8(m, effect + 0x2u) | 0x40u); /* 0x0C6B2A */
        push_long(m, r, effect); /* 0x0C6B30 */
        push_long(m, r, 0x0C6B38u); /* 0x0C6B32 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C6B38 */

        uint32_t speed = speed_magnitude(parent_speed(m, parent)); /* 0x0C6B3C–0x0C6B4C */
        wr32(m, effect + 6u, rd32(m, sp + 0xAu)); /* 0x0C6B4E */
        wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0C6B54 */
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + 4u); /* 0x0C6B5A */
        uint32_t angle_addr = r->a[5] + 0x6E96u;
        uint8_t angle = rd8(m, angle_addr); /* 0x0C6B64 */
        if (angle <= 0xB0u) { /* 0x0C6B6A */
            angle = (uint8_t)(angle + 0xB0u);
            wr8(m, angle_addr, angle); /* 0x0C6B6C */
        }
        if (set_velocity(m, r, effect, angle, (uint16_t)(speed >> 11)) < 0) /* 0x0C6B60–0x0C6B62, 0x0C6B72–0x0C6B98 */
            return -1;
        angle = (uint8_t)(angle + 5u); /* 0x0C6B9C */
        if (angle > 0xD0u) /* 0x0C6BA2–0x0C6BA8 */
            angle = (uint8_t)(angle - 0xB0u); /* 0x0C6BAA */
        wr8(m, angle_addr, angle);
    } while (decrement_counter(r)); /* 0x0C6BB0 */
    r->d[0] = rd32(m, saved + 0u); /* 0x0C6BB4 */
    r->d[1] = rd32(m, saved + 4u);
    r->d[2] = rd32(m, saved + 8u);
    r->d[3] = rd32(m, saved + 12u);
    r->d[4] = rd32(m, saved + 16u);
    r->a[0] = rd32(m, saved + 20u);
    r->a[6] = rd32(m, saved + 24u);
    r->a[7] = sp + 4u; /* 0x0C6BB8 */
    return 0;
}
