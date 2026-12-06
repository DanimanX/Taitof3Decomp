/* ROM 0x0A8834: combine RNG trigger check (0x0A8AAA), horizontal dash step
 * (0x0A8876), clear A6+0x72/0x73 and A6+0x65 bit 3, and latch/monitor
 * vertical distance from A6+0x6A (clearing A6+0x65 bits 2,4,5,7 at >= 0x58). */
#include "bb_auto.h"

/* Shared Line-A 0xA014 (0x0EA2BC -> Bb_0E9B1E) RNG step. */
static int h_linea_a014(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc)
{
    uint32_t sv_a6 = r->a[6];
    uint32_t sp0 = r->a[7];
    uint32_t frame_a6;

    r->a[7] -= 8u;
    /* trap SR: supervisor + IPL 7 with the live CCR; the stacked PC is the
     * opcode+4 the dispatcher stores back into the frame */
    wr16(m, r->a[7] + 0u, (uint16_t)(0x2700u | (r->sr & 0x00FFu)));
    wr32(m, r->a[7] + 2u, opc_pc + 4u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000014u;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0E9B1E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);
    r->a[0] = rd32(m, frame_a6 - 4u);
    r->a[6] = rd32(m, frame_a6);
    r->a[7] = sp0;
    return 0;
}

/* ROM 0x0A8AAA: roll RNG (0xA014) against threshold table 0x0A947C[A6+0x77*4+2]. */
static int h_0A8AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t rnd, thr;
    uint16_t idx;

    if (rd8(m, a6 + 0x64u) & 0x10u) {                  /* 0x0A8AAA-0x0A8AB0 */
        r->a[7] += 4u;                                  /* 0x0A8AD8 rts */
        return 0;
    }
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x10u)); /* 0x0A8AB2 */
    if (h_linea_a014(m, r, 0x000A8AB8u) < 0)            /* 0x0A8AB8 dc.w $a014 */
        return -1;
    rnd = (uint8_t)(r->d[0] & 0x3Fu);                   /* 0x0A8ABC andi.b #$3f,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rnd;
    push_long(m, r, 0x000A8AC8u);                       /* 0x0A8AC4 bsr.w 0x0A8ADA */
    r->a[2] = 0x000A947Cu + 2u;                         /* 0x0A8ADA-0x0A8AE0 */
    idx = rd8(m, a6 + 0x77u);                           /* 0x0A8AE2-0x0A8AE4 */
    thr = rd8(m, r->a[2] + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0A8AE8 */
    r->a[7] += 4u;                                      /* 0x0A8AEC rts */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | thr;
    if ((int8_t)rnd <= (int8_t)thr) {                   /* 0x0A8AC8-0x0A8ACA bgt */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x08u)); /* 0x0A8ACC */
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) | 0x20u)); /* 0x0A8AD2 */
    }
    r->a[7] += 4u;                                      /* 0x0A8AD8 rts */
    return 0;
}

/* ROM 0x0A8876: enemy dash/charge behavior. */
static int h_0A8876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if ((rd8(m, a6 + 0x62u) & 0x40u) == 0u) {
        uint8_t rnd;
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) | 0x40u));
        if (h_linea_a014(m, r, 0x000A8884u) < 0)
            return -1;
        rnd = (uint8_t)(r->d[0] & 0x3Fu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rnd;
        if ((int8_t)rnd >= 0x18) {
            r->a[7] += 4u;
            return 0;
        }
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) | 0x10u));
    }
    if ((rd8(m, a6 + 0x62u) & 0x10u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int16_t)rd16(m, a6 + 0x0Au) > 0x00D8 ||
        (int16_t)rd16(m, a6 + 0x0Au) <= 0x0028)
        goto clear_b5;

    if (rd8(m, a6 + 0x03u) & 0x01u) {
        if ((rd8(m, a6 + 0x01u) & 0x08u) == 0u)
            goto move_left;
        if (rd8(m, a6 + 0x62u) & 0x20u)
            goto clear_all;
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) | 0x20u));
        wr8(m, a6 + 0x63u, 5u);
        goto move_right;
    } else {
        if ((rd8(m, a6 + 0x01u) & 0x04u) == 0u)
            goto move_right;
        if (rd8(m, a6 + 0x62u) & 0x20u)
            goto clear_all;
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) | 0x20u));
        wr8(m, a6 + 0x63u, 5u);
    }

move_left:
    if ((rd8(m, a6 + 0x62u) & 0x20u) == 0u) {
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) - 0x00006000u);
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a6 + 0x63u) == 0u) {
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) - 0x00034444u);
        r->a[7] += 4u;
        return 0;
    }
    goto tick_turn;

move_right:
    if ((rd8(m, a6 + 0x62u) & 0x20u) == 0u) {
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + 0x00006000u);
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a6 + 0x63u) == 0u) {
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + 0x00034444u);
        r->a[7] += 4u;
        return 0;
    }

tick_turn:
    {
        uint8_t c = (uint8_t)(rd8(m, a6 + 0x63u) - 1u);
        wr8(m, a6 + 0x63u, c);
        wr8(m, a6 + 0x0Fu, (uint8_t)(rd8(m, a6 + 0x0Fu) | 0x04u));
        if (c == 0u) {
            wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u));
            wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) | 0x10u));
            wr16(m, a6 + 0x04u, 0x07EFu);
        }
        r->a[7] += 4u;
        return 0;
    }

clear_all:
    wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x10u));
    wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x20u));
    wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x10u));

clear_b5:
    if (rd8(m, a6 + 0x62u) & 0x20u) {
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x20u));
        wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x10u));
    }
    r->a[7] += 4u;
    return 0;
}

int Bb_0A8834(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x000A8838u);                       /* 0x0A8834 bsr.w $a8aaa */
    if (h_0A8AAA(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A883Cu);                       /* 0x0A8838 bsr.w $a8876 */
    if (h_0A8876(m, r) < 0)
        return -1;

    wr8(m, a6 + 0x72u, 0u);                             /* 0x0A883C */
    wr8(m, a6 + 0x73u, 0u);                             /* 0x0A8840 */
    wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x08u)); /* 0x0A8844 */
    if ((rd8(m, a6 + 0x64u) & 0x20u) == 0u) {           /* 0x0A884A-0x0A8850 */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x20u)); /* 0x0A8852 */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A8858 */
    } else {
        uint16_t d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a6 + 0x6Au)); /* 0x0A8860-0x0A8864 */
        if ((int16_t)d0 < 0)                            /* 0x0A8868 bge */
            d0 = (uint16_t)(0u - d0);                   /* 0x0A886A neg.w d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if ((int16_t)d0 >= 0x58) {                      /* 0x0A886C-0x0A8870 bge $a89c8 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x80u)); /* 0x0A89C8 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x04u)); /* 0x0A89CE */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x10u)); /* 0x0A89D4 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x20u)); /* 0x0A89DA */
        }
    }
    r->a[7] += 4u;                                      /* 0x0A885E/0x0A8874/0x0A89E0 rts */
    return 0;
}
