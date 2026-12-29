/* ROM 0x002B98: compute tile pointer start and row/col strides (D2, D3, A1)
 * for a multi-tile sprite based on the 2-bit orientation in D5. */
#include "pb_auto.h"

int Pb_002B98(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)(r->d[5] & 3u);             /* 0x002B98..0x002B9A */
    uint16_t d1, d2, d3;
    uint16_t d6 = (uint16_t)r->d[6];
    uint16_t d7 = (uint16_t)r->d[7];
    uint32_t a0, a1 = r->a[1];

    d0 <<= 2;                                           /* 0x002B9E lsl.w #2,d0 */
    a0 = rd32(m, 0x002BA6u + (uint32_t)(int32_t)(int16_t)d0); /* 0x002BA0 movea.l $2ba6(pc,d0.w),a0 */
    r->a[0] = a0;                                       /* 0x002BA4 jmp (a0) */

    switch (d0 >> 2) {
    case 0:
        d2 = 0x0004u;                                   /* 0x002BB6 */
        d3 = 0x0000u;                                   /* 0x002BBA */
        r->d[0] = set_word(r->d[0], d0);
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);
        break;
    case 1: {
        uint32_t prod;
        d0 = (uint16_t)((d6 + 1u) << 2);                /* 0x002BC0..0x002BC4 */
        d3 = d0;                                        /* 0x002BC6 */
        prod = (uint32_t)d7 * (uint32_t)d0;             /* 0x002BC8 mulu.w d7,d0 */
        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)prod; /* 0x002BCA adda.w d0,a1 */
        d2 = 0x0004u;                                   /* 0x002BCC */
        d3 = (uint16_t)(-(int16_t)(uint16_t)(d3 + d3)); /* 0x002BD0..0x002BD2 */
        r->d[0] = prod;
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);
        r->a[1] = a1;
        break;
    }
    case 2:
        /* 0x002BD6 (no capture reaches it yet, not counted) */
        d3 = (uint16_t)(d6 << 2);
        a1 += (uint32_t)(int32_t)(int16_t)d3;
        d3 = (uint16_t)((d3 + 4u) * 2u);
        d2 = 0xFFFCu;
        r->d[0] = set_word(r->d[0], d0);
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);
        r->a[1] = a1;
        break;
    default: {
        /* 0x002BE6 (no capture reaches it yet, not counted) */
        uint32_t prod;
        d1 = (uint16_t)(d7 + 1u);
        d0 = (uint16_t)((d6 + 1u) << 2);
        prod = (uint32_t)d1 * (uint32_t)d0;
        prod = set_word(prod, (uint16_t)((uint16_t)prod - 4u));
        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)prod;
        d2 = 0xFFFCu;
        d3 = 0x0000u;
        r->d[0] = prod;
        r->d[1] = set_word(r->d[1], d1);
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);
        r->a[1] = a1;
        break;
    }
    }

    r->a[7] += 4u;                                      /* 0x002BBE / 0x002BD4 / 0x002BE4 / 0x002BFE rts */
    return 0;
}
