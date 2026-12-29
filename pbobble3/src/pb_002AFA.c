/* ROM 0x002B98: compute tile pointer start and row/col strides (D2, D3, A1)
 * for a multi-tile sprite based on the 2-bit orientation in D5. */
#include "pb_auto.h"

static int sub_002B98(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)(r->d[5] & 3u);             /* 0x002B98..0x002B9A */
    uint16_t d1, d2, d3;
    uint16_t d6 = (uint16_t)r->d[6];
    uint16_t d7 = (uint16_t)r->d[7];
    uint32_t a0, a1 = r->a[1];

    d0 <<= 2;                                           /* 0x002B9E */
    a0 = rd32(m, 0x002BA6u + (uint32_t)(int32_t)(int16_t)d0); /* 0x002BA0 */
    r->a[0] = a0;                                       /* 0x002BA4 */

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
        prod = (uint32_t)d7 * (uint32_t)d0;             /* 0x002BC8 */
        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)prod; /* 0x002BCA */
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

/* ROM 0x002AFA: emit a multi-tile (cols x rows) chained hardware sprite from
 * tile array A1 and frame params A6+0x12/A6+0x14 into *(A5-0x23F4). */
int Pb_002AFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a0, a1, a2;
    uint32_t d0;
    uint16_t d1, d2, d3, d4, d5, d6, d7;

    d7 = (uint16_t)r->d[7];
    d6 = (uint16_t)(d7 >> 8);                           /* 0x002AFA..0x002AFC */
    wr16(m, a6 - 2u, d6);                               /* 0x002AFE move.w d6,-$2(a6) */
    d7 = (uint16_t)(int16_t)(int8_t)d7;                 /* 0x002B02 ext.w d7 */
    d4 = rd16(m, a6 + 0x12u);                           /* 0x002B04 */
    d5 = rd16(m, a6 + 0x14u);                           /* 0x002B08 */

    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    push_long(m, r, 0x002B10u);                         /* 0x002B0C bsr.w $2b98 */
    sub_002B98(m, r);

    a1 = r->a[1];
    a2 = r->a[2];
    d1 = (uint16_t)r->d[1];
    d2 = (uint16_t)r->d[2];
    d3 = (uint16_t)r->d[3];

    d4 &= 0x00FFu;                                      /* 0x002B10 */
    d5 = (uint16_t)((d5 & 0x0003u) << 8);               /* 0x002B14..0x002B18 */
    a0 = rd32(m, a5 - 0x23F4u);                         /* 0x002B1A */

    wr16(m, a0, rd16(m, a1));                           /* 0x002B1E move.w (a1),(a0)+ */
    a0 += 2u;
    wr16(m, a0, rd16(m, a2));                           /* 0x002B20 move.w (a2)+,(a0)+ */
    a2 += 2u;
    a0 += 2u;
    d0 = rd32(m, a2) & 0x0FFF0FFFu;                     /* 0x002B22..0x002B24 */
    a2 += 4u;
    wr32(m, a0, d0);                                    /* 0x002B2A move.l d0,(a0)+ */
    a0 += 4u;
    d0 = set_word(d0, (uint16_t)((rd16(m, a1 + 2u) & 0x0300u) | d4)); /* 0x002B2C..0x002B34 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 ^ d5) | 0x0800u)); /* 0x002B36..0x002B38 */
    wr16(m, a0, (uint16_t)d0);                          /* 0x002B3C */
    a0 += 8u;                                           /* 0x002B3E */
    goto loop_next;                                     /* 0x002B40 bra.w $2b60 */

row_loop:
    d6 = rd16(m, a6 - 2u);                              /* 0x002B44 move.w -$2(a6),d6 */
col_loop:
    wr16(m, a0, rd16(m, a1));                           /* 0x002B48 move.w (a1),(a0)+ */
    a0 += 2u;
    wr16(m, a0, 0u);                                    /* 0x002B4A clr.w (a0)+ */
    a0 += 6u;                                           /* 0x002B4A..0x002B4C +2 +4 */
    d0 = set_word(d0, (uint16_t)((rd16(m, a1 + 2u) & 0x0300u) | d4)); /* 0x002B4E..0x002B56 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 ^ d5) | d1)); /* 0x002B58..0x002B5A */
    wr16(m, a0, (uint16_t)d0);                          /* 0x002B5C */
    a0 += 8u;                                           /* 0x002B5E */
loop_next:
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002B60 */
    d1 = 0x7800u;                                       /* 0x002B64 */
    a1 += (uint32_t)(int32_t)(int16_t)d2;               /* 0x002B68 */
    d6 = (uint16_t)(d6 - 1u);                           /* 0x002B6A dbra d6,$2b48 */
    if (d6 != 0xFFFFu)
        goto col_loop;
    d1 = 0xE800u;                                       /* 0x002B6E */
    a1 += (uint32_t)(int32_t)(int16_t)d3;               /* 0x002B72 */
    d7 = (uint16_t)(d7 - 1u);                           /* 0x002B74 dbra d7,$2b44 */
    if (d7 != 0xFFFFu)
        goto row_loop;

    wr32(m, a5 - 0x23F4u, a0);                          /* 0x002B78 move.l a0,-$23f4(a5) */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x03FFu)); /* 0x002B7C */
    d1 = (rd16(m, a6 - 2u) != 0u) ? 0x7000u : 0xE000u;  /* 0x002B80..0x002B8C */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | d1));   /* 0x002B90 */
    wr16(m, a0 - 8u, (uint16_t)d0);                     /* 0x002B92 move.w d0,-$8(a0) */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1);
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                                      /* 0x002B96 rts */
    return 0;
}
