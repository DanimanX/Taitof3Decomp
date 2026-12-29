/* ROM 0x002A70: draw a 1x1 or multi-tile sprite object from stack args
 * (tile_desc_ptr, xy/attr...) into the hardware sprite list if room remains. */
#include "pb_auto.h"

/* ROM 0x002ACA: emit one 1x1 hardware sprite entry at *(A5-0x23F4). */
static int sub_002ACA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x23F4u);                /* 0x002ACA */
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t d0;
    uint16_t d1;

    wr16(m, a0, rd16(m, a1));                           /* 0x002ACE */
    a1 += 2u;
    a0 += 2u;
    wr16(m, a0, rd16(m, a2));                           /* 0x002AD0 */
    a2 += 2u;
    a0 += 2u;

    d0 = rd32(m, a2) & 0x0FFF0FFFu;                     /* 0x002AD2..0x002AD4 */
    a2 += 4u;
    wr32(m, a0, d0);                                    /* 0x002ADA */
    a0 += 4u;

    d0 = rd32(m, a2);                                   /* 0x002ADC */
    a2 += 4u;
    d0 = set_word(d0, (uint16_t)((d0 & 0x0003u) << 8)); /* 0x002ADE..0x002AE2 */

    d1 = (uint16_t)(rd16(m, a1) & 0x0300u);             /* 0x002AE4..0x002AE6 */
    a1 += 2u;
    d1 ^= (uint16_t)d0;                                 /* 0x002AEA */
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x002AEC */
    d1 = (uint16_t)((d1 & 0xFF00u) | (d0 & 0x00FFu));   /* 0x002AEE */
    wr16(m, a0, d1);                                    /* 0x002AF0 */
    a0 += 8u;                                           /* 0x002AF2 */
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002AF4 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                      /* 0x002AF8 */
    return 0;
}

/* ROM 0x002B98: compute tile pointer start and row/col strides (D2, D3, A1). */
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

    r->a[7] += 4u;                                      /* 0x002BBE / 0x002BD4 / 0x002BE4 / 0x002BFE */
    return 0;
}

/* ROM 0x002AFA: emit a multi-tile (cols x rows) chained hardware sprite. */
static int sub_002AFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a0, a1, a2;
    uint32_t d0;
    uint16_t d1, d2, d3, d4, d5, d6, d7;

    d7 = (uint16_t)r->d[7];
    d6 = (uint16_t)(d7 >> 8);                           /* 0x002AFA..0x002AFC */
    wr16(m, a6 - 2u, d6);                               /* 0x002AFE */
    d7 = (uint16_t)(int16_t)(int8_t)d7;                 /* 0x002B02 */
    d4 = rd16(m, a6 + 0x12u);                           /* 0x002B04 */
    d5 = rd16(m, a6 + 0x14u);                           /* 0x002B08 */

    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    push_long(m, r, 0x002B10u);                         /* 0x002B0C */
    sub_002B98(m, r);

    a1 = r->a[1];
    a2 = r->a[2];
    d1 = (uint16_t)r->d[1];
    d2 = (uint16_t)r->d[2];
    d3 = (uint16_t)r->d[3];

    d4 &= 0x00FFu;                                      /* 0x002B10 */
    d5 = (uint16_t)((d5 & 0x0003u) << 8);               /* 0x002B14..0x002B18 */
    a0 = rd32(m, a5 - 0x23F4u);                         /* 0x002B1A */

    wr16(m, a0, rd16(m, a1));                           /* 0x002B1E */
    a0 += 2u;
    wr16(m, a0, rd16(m, a2));                           /* 0x002B20 */
    a2 += 2u;
    a0 += 2u;
    d0 = rd32(m, a2) & 0x0FFF0FFFu;                     /* 0x002B22..0x002B24 */
    a2 += 4u;
    wr32(m, a0, d0);                                    /* 0x002B2A */
    a0 += 4u;
    d0 = set_word(d0, (uint16_t)((rd16(m, a1 + 2u) & 0x0300u) | d4)); /* 0x002B2C..0x002B34 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 ^ d5) | 0x0800u)); /* 0x002B36..0x002B38 */
    wr16(m, a0, (uint16_t)d0);                          /* 0x002B3C */
    a0 += 8u;                                           /* 0x002B3E */
    goto loop_next;                                     /* 0x002B40 */

row_loop:
    d6 = rd16(m, a6 - 2u);                              /* 0x002B44 */
col_loop:
    wr16(m, a0, rd16(m, a1));                           /* 0x002B48 */
    a0 += 2u;
    wr16(m, a0, 0u);                                    /* 0x002B4A */
    a0 += 6u;
    d0 = set_word(d0, (uint16_t)((rd16(m, a1 + 2u) & 0x0300u) | d4)); /* 0x002B4E..0x002B56 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 ^ d5) | d1)); /* 0x002B58..0x002B5A */
    wr16(m, a0, (uint16_t)d0);                          /* 0x002B5C */
    a0 += 8u;                                           /* 0x002B5E */
loop_next:
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002B60 */
    d1 = 0x7800u;                                       /* 0x002B64 */
    a1 += (uint32_t)(int32_t)(int16_t)d2;               /* 0x002B68 */
    d6 = (uint16_t)(d6 - 1u);                           /* 0x002B6A */
    if (d6 != 0xFFFFu)
        goto col_loop;
    d1 = 0xE800u;                                       /* 0x002B6E */
    a1 += (uint32_t)(int32_t)(int16_t)d3;               /* 0x002B72 */
    d7 = (uint16_t)(d7 - 1u);                           /* 0x002B74 */
    if (d7 != 0xFFFFu)
        goto row_loop;

    wr32(m, a5 - 0x23F4u, a0);                          /* 0x002B78 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x03FFu)); /* 0x002B7C */
    d1 = (rd16(m, a6 - 2u) != 0u) ? 0x7000u : 0xE000u;  /* 0x002B80..0x002B8C */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | d1));   /* 0x002B90 */
    wr16(m, a0 - 8u, (uint16_t)d0);                     /* 0x002B92 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1);
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                                      /* 0x002B96 */
    return 0;
}

int Pb_002A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6_save = r->a[6];
    uint32_t a6, a1, a2;
    uint16_t d7;

    push_long(m, r, a6_save);                           /* 0x002A70 link.w a6,#-2 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 2u;

    r->a[7] -= 24u;                                     /* 0x002A74 movem.l d0-d1/d7/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    a2 = a6 + 8u;                                       /* 0x002A78 lea $8(a6),a2 */
    a1 = rd32(m, a2);                                   /* 0x002A7C movea.l (a2)+,a1 */
    a2 += 4u;
    d7 = rd16(m, a1);                                   /* 0x002A7E move.w (a1)+,d7 */
    a1 += 2u;

    r->a[1] = a1;
    r->a[2] = a2;
    r->d[7] = set_word(r->d[7], d7);

    if (d7 == 0u) {                                     /* 0x002A80 bne.w $2a96 */
        if ((int16_t)rd16(m, a5 - 0x2362u) < 0x0343) {  /* 0x002A84..0x002A8A */
            push_long(m, r, 0x002A92u);                 /* 0x002A8E bsr.w $2aca */
            sub_002ACA(m, r);
            wr32(m, a5 - 0x23F4u, r->a[0]);             /* 0x002ABE */
        }
    } else {
        uint16_t d0 = (uint16_t)((d7 >> 8) + 1u);       /* 0x002A96..0x002AA0 */
        uint16_t d1 = (uint16_t)((d7 & 0x00FFu) + 1u);  /* 0x002A98..0x002AA2 */
        uint32_t prod = (uint32_t)d0 * (uint32_t)d1;    /* 0x002AA4 mulu.w d1,d0 */
        uint16_t total = (uint16_t)((uint16_t)prod + rd16(m, a5 - 0x2362u)); /* 0x002AA6 */
        r->d[0] = set_word(prod, total);
        r->d[1] = set_word(r->d[1], d1);
        if ((int16_t)total < 0x0343) {                  /* 0x002AAA..0x002AAE */
            r->a[7] -= 20u;                             /* 0x002AB2 movem.l d2-d6,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[2]);
            wr32(m, r->a[7] + 4u, r->d[3]);
            wr32(m, r->a[7] + 8u, r->d[4]);
            wr32(m, r->a[7] + 12u, r->d[5]);
            wr32(m, r->a[7] + 16u, r->d[6]);

            push_long(m, r, 0x002ABAu);                 /* 0x002AB6 bsr.w $2afa */
            sub_002AFA(m, r);

            r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x002ABA movem.l (a7)+,d2-d6 */
            r->d[3] = rd32(m, r->a[7] + 4u);
            r->d[4] = rd32(m, r->a[7] + 8u);
            r->d[5] = rd32(m, r->a[7] + 12u);
            r->d[6] = rd32(m, r->a[7] + 16u);
            r->a[7] += 20u;

            wr32(m, a5 - 0x23F4u, r->a[0]);             /* 0x002ABE */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x002AC2 movem.l (a7)+,d0-d1/d7/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = a6;                                       /* 0x002AC6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;                                      /* unlk +4, rts +4 */
    return 0;
}
