/* ROM 0x0A898E: clear A6+0x71 bit 6, check RNG trigger (0x0A8AAA), clear
 * A6+0x65 bit 3, and latch/monitor vertical distance from A6+0x6A (clearing
 * A6+0x65 bits 2,4,5,7 when >= 0x30).
 * Fixed (stack check): set IPL 7 and Z=1 on the $A014 trap frame SR and push/pop 0x000A8AC8 for bsr.w 0x0A8ADA. */
#include "bb_auto.h"

/* ROM 0x0A8AAA: roll RNG (0xA014 -> Bb_0E9B1E) against 0x0A947C[A6+0x77*4+2]. */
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
    {
        uint32_t sv_a6 = a6;
        uint32_t sp0 = r->a[7];
        uint32_t frame_a6;

        r->a[7] -= 8u;
        wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x0704u)); /* 0x0A8AB8 trap SR (IPL 7, Z=1 from bset) */
        wr32(m, r->a[7] + 2u, 0x000A8ABCu);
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
    }
    rnd = (uint8_t)(r->d[0] & 0x3Fu);                   /* 0x0A8ABC */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rnd;
    r->a[2] = 0x000A947Cu + 2u;                         /* 0x0A8AC0-0x0A8AE0 */
    push_long(m, r, 0x000A8AC8u);                       /* 0x0A8AC4 bsr.w $a8ada */
    idx = rd8(m, a6 + 0x77u);                           /* 0x0A8AE2-0x0A8AE4 */
    thr = rd8(m, r->a[2] + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0A8AE8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | thr;
    r->a[7] += 4u;                                      /* 0x0A8AEC rts */
    if ((int8_t)rnd <= (int8_t)thr) {                   /* 0x0A8AC8-0x0A8ACA bgt */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x08u)); /* 0x0A8ACC */
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) | 0x20u)); /* 0x0A8AD2 */
    }
    r->a[7] += 4u;                                      /* 0x0A8AD8 rts */
    return 0;
}

int Bb_0A898E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & ~0x40u)); /* 0x0A898E */
    push_long(m, r, 0x000A8998u);                       /* 0x0A8994 bsr.w $a8aaa */
    if (h_0A8AAA(m, r) < 0)
        return -1;
    wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x08u)); /* 0x0A8998 */
    if ((rd8(m, a6 + 0x64u) & 0x20u) == 0u) {           /* 0x0A899E-0x0A89A4 */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x20u)); /* 0x0A89A6 */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A89AC */
    } else {
        uint16_t d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a6 + 0x6Au)); /* 0x0A89B4-0x0A89B8 */
        if ((int16_t)d0 < 0)                            /* 0x0A89BC bge */
            d0 = (uint16_t)(0u - d0);                   /* 0x0A89BE neg.w d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if ((int16_t)d0 >= 0x30) {                      /* 0x0A89C0-0x0A89C4 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x80u)); /* 0x0A89C8 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x04u)); /* 0x0A89CE */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x10u)); /* 0x0A89D4 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x20u)); /* 0x0A89DA */
        }
    }
    r->a[7] += 4u;                                      /* 0x0A89B2/0x0A89C6/0x0A89E0 rts */
    return 0;
}
