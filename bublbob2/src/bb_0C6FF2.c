/* ROM 0x0C6FF2: spawn a pair of effects at table offsets from their parent. */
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

int Bb_0C6FF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t parent = rd32(m, sp + 0x12u); /* 0x0C6FF6 */

    uint32_t effect;

    push_movem(m, r, 0x411Fu); /* 0x0C6FF2 */
    uint32_t saved = r->a[7];
    r->a[0] = parent; /* 0x0C6FF6 */
    r->d[2] = 0u; /* 0x0C6FFA */
    r->d[3] = 1u; /* 0x0C6FFC */
    do {
        effect = allocate_effect(m, r, 0x0C7016u); /* 0x0C6FFE–0x0C7018 */
        r->a[6] = effect; /* 0x0C7016 */
        if (effect == 0u) { /* 0x0C701C–0x0C7022 */
            wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C7024 */
            break; /* 0x0C702A */
        }

        wr8(m, effect, 0x8Cu); /* 0x0C702E */
        wr8(m, effect + 0x1u, 0x0u); /* 0x0C7032 */
        wr8(m, effect + 0x2u, 0x0u); /* 0x0C7038 */
        wr16(m, effect + 0x4u, 0x0u); /* 0x0C703E */
        wr16(m, effect + 0x10u, 0x0u); /* 0x0C7044 */
        wr16(m, effect + 0x12u, 0x0u); /* 0x0C704A */
        wr16(m, effect + 0x18u, 0x2828u); /* 0x0C7050 */
        wr16(m, effect + 0x16u, 0x0u); /* 0x0C7056 */
        wr8(m, effect + 0xEu, rd8(m, parent + 0x5Eu)); /* 0x0C705C */
        wr32(m, effect + 0x38u, 0xC3508u); /* 0x0C7062 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C706A */
        wr16(m, effect + 0x3Cu, 0x0u); /* 0x0C7070 */
        wr32(m, effect + 0x30u, parent); /* 0x0C7076 */
        wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C707A */
        wr8(m, effect + 0x14u, rd8(m, sp + 0x5u)); /* 0x0C7080 */
        wr8(m, effect + 0x22u, 0x0u); /* 0x0C7086 */
        wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C708C */
        push_long(m, r, effect); /* 0x0C7092 */
        push_long(m, r, 0x0C709Au); /* 0x0C7094 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C709A */

        wr32(m, effect + 6u, rd32(m, sp + 0xAu)); /* 0x0C709E */
        wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0C70A4 */
        uint32_t index = (uint32_t)(int32_t)(int16_t)r->d[3] * 4u;
        uint16_t dx = rd16(m, 0x0C70EEu + index); /* 0x0C70AA */
        uint16_t dy = rd16(m, 0x0C70F0u + index); /* 0x0C70B2 */
        r->d[0] = set_word(r->d[0], dx);
        r->d[1] = set_word(r->d[1], dy);
        uint32_t velocity = r->d[2]; /* 0x0C70BA–0x0C70C2 */
        if (!(rd8(m, parent) & 2u)) { /* 0x0C70C6–0x0C70CA */
            velocity = 0u - velocity; /* 0x0C70CC */
            dx = (uint16_t)(0u - dx); /* 0x0C70D0 */
            r->d[0] = set_word(r->d[0], dx);
        }
        wr32(m, effect + 0x2Cu, velocity);
        wr16(m, effect + 6u, rd16(m, effect + 6u) + dx); /* 0x0C70D2 */
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + dy); /* 0x0C70D6 */
        wr8(m, effect + 0x23u, 0u); /* 0x0C70DA */
        wr8(m, effect + 0x24u, 2u); /* 0x0C70DE */
    } while (decrement_counter(r)); /* 0x0C70E4 */
    r->d[0] = rd32(m, saved + 0u); /* 0x0C70E8 */
    r->d[1] = rd32(m, saved + 4u);
    r->d[2] = rd32(m, saved + 8u);
    r->d[3] = rd32(m, saved + 12u);
    r->d[4] = rd32(m, saved + 16u);
    r->a[0] = rd32(m, saved + 20u);
    r->a[6] = rd32(m, saved + 24u);
    r->a[7] = sp + 4u; /* 0x0C70EC */
    return 0;
}
