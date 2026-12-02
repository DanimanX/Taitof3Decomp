/* ROM 0x0C6BE4: spawn a round-dependent spread of one to three effects. */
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

/* ROM 0x0C6CE8: copy the signed horizontal velocity to the vertical axis. */
static void copy_vertical(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6] + 0x28u, r->d[1]); /* 0x0C6CE8 */
    r->a[7] += 4u; /* 0x0C6CEC */
}

/* ROM 0x0C6CEE: use the opposite vertical velocity. */
static void reverse_vertical(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u - r->d[1]; /* 0x0C6CEE–0x0C6CF0 */
    wr32(m, r->a[6] + 0x28u, r->d[0]); /* 0x0C6CF2 */
    r->a[7] += 4u; /* 0x0C6CF6 */
}

/* ROM 0x0C6CF8: clear the vertical velocity. */
static void clear_vertical(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6] + 0x28u, 0u); /* 0x0C6CF8 */
    r->a[7] += 4u; /* 0x0C6CFC */
}

int Bb_0C6BE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t parent = rd32(m, sp + 0x12u); /* 0x0C6BE8 */
    uint32_t a5 = r->a[5];
    uint32_t effect;

    push_movem(m, r, 0x411Fu); /* 0x0C6BE4 */
    uint32_t saved = r->a[7];
    r->a[0] = parent; /* 0x0C6BE8 */
    r->d[2] = 0u; /* 0x0C6BEC */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6D3Cu)); /* 0x0C6BF0 */
    unsigned count = rd8(m, 0x0C6CFEu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0C6BF4 */
    r->d[3] = (uint8_t)(count - 1u); /* 0x0C6BEE–0x0C6BFC */
    do {
        effect = allocate_effect(m, r, 0x0C6C16u); /* 0x0C6BFE–0x0C6C18 */
        r->a[6] = effect; /* 0x0C6C16 */
        if (effect == 0u) { /* 0x0C6C1C–0x0C6C22 */
            wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C6C24 */
            break; /* 0x0C6C2A */
        }

        wr8(m, effect, 0x8Cu); /* 0x0C6C2E */
        wr8(m, effect + 0x1u, 0x0u); /* 0x0C6C32 */
        wr8(m, effect + 0x2u, 0x0u); /* 0x0C6C38 */
        wr16(m, effect + 0x4u, 0x0u); /* 0x0C6C3E */
        wr16(m, effect + 0x10u, 0x5050u); /* 0x0C6C44 */
        wr16(m, effect + 0x12u, 0x0u); /* 0x0C6C4A */
        wr16(m, effect + 0x18u, 0x5D5Du); /* 0x0C6C50 */
        wr16(m, effect + 0x16u, 0x0u); /* 0x0C6C56 */
        wr8(m, effect + 0xEu, 0x0u); /* 0x0C6C5C */
        wr32(m, effect + 0x38u, 0xC330Cu); /* 0x0C6C62 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C6C6A */
        wr16(m, effect + 0x3Cu, 0x0u); /* 0x0C6C70 */
        wr32(m, effect + 0x30u, parent); /* 0x0C6C76 */
        wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C6C7A */
        wr8(m, effect + 0x14u, rd8(m, sp + 0x5u)); /* 0x0C6C80 */
        wr8(m, effect + 0x22u, 0x7u); /* 0x0C6C86 */
        push_long(m, r, effect); /* 0x0C6C8C */
        push_long(m, r, 0x0C6C94u); /* 0x0C6C8E */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C6C94 */

        r->d[1] = speed_magnitude(parent_speed(m, parent) + 0x8000u); /* 0x0C6C98–0x0C6CAE */
        if (rd8(m, parent + 3u) & 1u) /* 0x0C6CB0–0x0C6CB6 */
            r->d[1] = 0u - r->d[1]; /* 0x0C6CB8 */
        wr32(m, effect + 6u, rd32(m, sp + 0xAu)); /* 0x0C6CBA */
        wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0C6CC0 */
        wr32(m, effect + 0x2Cu, r->d[1]); /* 0x0C6CC6 */

        uint32_t handler = rd32(m, 0x0C6CDCu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u);
        push_long(m, r, 0x0C6CD0u); /* 0x0C6CCA */
        switch (handler) {
        case 0x0C6CE8u:
            copy_vertical(m, r);
            break;
        case 0x0C6CEEu:
            reverse_vertical(m, r);
            break;
        case 0x0C6CF8u:
            clear_vertical(m, r);
            break;
        default:
            return -1;
        }
    } while (decrement_counter(r)); /* 0x0C6CD2 */
    r->d[0] = rd32(m, saved + 0u); /* 0x0C6CD6 */
    r->d[1] = rd32(m, saved + 4u);
    r->d[2] = rd32(m, saved + 8u);
    r->d[3] = rd32(m, saved + 12u);
    r->d[4] = rd32(m, saved + 16u);
    r->a[0] = rd32(m, saved + 20u);
    r->a[6] = rd32(m, saved + 24u);
    r->a[7] = sp + 4u; /* 0x0C6CDA */
    return 0;
}
