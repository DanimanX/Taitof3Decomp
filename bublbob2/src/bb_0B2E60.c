/* ROM 0x0B2E60: line-RAM zoom/scroll for the background plane: the base
 * offsets A5+0x6D64/0x6D66 (0x2B/0x22, or -0x12B/-0xC1 when the screen is
 * flipped, word A5-0x8000; kept as they are on stage 0x10 when A5+0x1E2 ==
 * A5+0xF8) minus the scroll A5-0x7D78/A5-0x7D64 give A5+0x6D60/0x6D62; scaled
 * by the zoom bytes A5+0x6D68/0x6D69 they become A5+0x6D58/0x6D5C, then the
 * zoom and the X offset go to line RAM 0x628600/0x628201/0x62A600 (+0x3E,
 * or +0x1C0 flipped). */
#include "bb_auto.h"

int Bb_0B2E60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t d3;

    if (!(rd16(m, a5 + 0xF6u) == 0x10u && rd16(m, a5 + 0x1E2u) == rd16(m, a5 + 0xF8u))) { /* 0x0B2E60-0x0B2E70 */
        wr16(m, a5 + 0x6D64u, 0x002Bu);        /* 0x0B2E72 */
        wr16(m, a5 + 0x6D66u, 0x0022u);        /* 0x0B2E78 */
        if (rd16(m, a5 - 0x8000u) != 0u) {     /* 0x0B2E7E */
            wr16(m, a5 + 0x6D64u, 0xFED5u);    /* 0x0B2E84 */
            wr16(m, a5 + 0x6D66u, 0xFF3Fu);    /* 0x0B2E8A */
        }
    }
    if (rd16(m, a5 + 0xF6u) == 0x10u)          /* 0x0B2E68 move.w $1e2(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x1E2u);
    d3 = (uint16_t)(rd16(m, a5 + 0x6D64u) - rd16(m, a5 - 0x7D78u)); /* 0x0B2E90-0x0B2E96 */
    wr16(m, a5 + 0x6D60u, d3);
    d3 = (uint16_t)(rd16(m, a5 + 0x6D66u) + (uint16_t)~rd16(m, a5 - 0x7D64u)); /* 0x0B2E9E-0x0B2EA4 */
    wr16(m, a5 + 0x6D62u, d3);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    d1 = rd8(m, a5 + 0x6D68u);                 /* 0x0B2EAC-0x0B2EB8 muls.w */
    d0 = (uint32_t)((int32_t)(int16_t)rd16(m, a5 + 0x6D60u) * (int32_t)d1);
    d0 >>= 2;                                  /* 0x0B2EBA lsr.l #2 */
    d0 ^= 0x3Fu;                               /* 0x0B2EBC eori.w #$3f */
    wr16(m, a5 + 0x6D58u, (uint16_t)d0);
    wr16(m, a5 + 0x6D5Au, 0u);                 /* 0x0B2EC4 */
    d1 = rd8(m, a5 + 0x6D69u);                 /* 0x0B2EC8-0x0B2ED4 */
    d0 = (uint32_t)((int32_t)(int16_t)rd16(m, a5 + 0x6D62u) * (int32_t)d1);
    d0 >>= 1;                                  /* 0x0B2ED6 lsr.l #1 */
    wr16(m, a5 + 0x6D5Cu, (uint16_t)d0);
    wr16(m, a5 + 0x6D5Eu, 0u);                 /* 0x0B2EDC */
    d0 = (d0 & 0xFFFF0000u) | 0x003Eu;         /* 0x0B2EE0 */
    if (rd16(m, a5 - 0x8000u) != 0u) {         /* 0x0B2EE4 */
        d0 = (d0 & 0xFFFF0000u) | 0x01C0u;     /* 0x0B2EEA */
        wr16(m, a5 + 0x6D58u, (uint16_t)-rd16(m, a5 + 0x6D58u)); /* 0x0B2EEE */
        wr16(m, a5 + 0x6D5Cu, (uint16_t)-rd16(m, a5 + 0x6D5Cu)); /* 0x0B2EF2 */
    }
    wr8(m, 0x00628600u + (uint32_t)(int32_t)(int16_t)d0, rd8(m, a5 + 0x6D68u)); /* 0x0B2EF8 */
    d1 = rd8(m, a5 + 0x6D69u);                 /* 0x0B2EF6-0x0B2F02 */
    d1 >>= 1;                                  /* 0x0B2F06 */
    d1 ^= 0x7Fu;                               /* 0x0B2F08 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + 1u); /* 0x0B2F0C */
    wr8(m, 0x00628201u + (uint32_t)(int32_t)(int16_t)d0, (uint8_t)d1); /* 0x0B2F0E */
    wr16(m, 0x0062A600u + (uint32_t)(int32_t)(int16_t)d0, rd16(m, a5 + 0x6D58u)); /* 0x0B2F16 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                             /* 0x0B2F20 rts */
    return 0;
}
