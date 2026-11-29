/* ROM 0x0CA0F0: blit the tile-plane row selected by the stage index at
 * A5+0x1C60. The long table at 0x0CA11C gives the source plane descriptor
 * (0 or negative = nothing to draw); the entries already point at ROM, so the
 * block is copied to 0x614000 with the (x = 0xFFB9, width = 4, attrs = 0x25C)
 * arguments of the packed blitter 0x0C66BC. */
#include "ea_auto.h"

/* 0x0C66BC: blit a rectangle of longs from (a0) into the 0x616000 text block
 * at (a1 + d4), XOR-masking with the high field of the flags argument. */
static void s_C66BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 36u;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d5 = r->d[5], d6 = r->d[6];
    uint32_t a0, a1;

    r->a[7] = sp;                                   /* 0x0C66BC movem.l d0-d6/a0-a1 */
    wr32(m, sp + 0u, d0);
    wr32(m, sp + 4u, d1);
    wr32(m, sp + 8u, d2);
    wr32(m, sp + 12u, d3);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, d5);
    wr32(m, sp + 24u, d6);
    wr32(m, sp + 28u, r->a[0]);
    wr32(m, sp + 32u, r->a[1]);

    a0 = rd32(m, sp + 0x28u);                       /* 0x0C66C0 */
    a1 = rd32(m, sp + 0x2Cu);                       /* 0x0C66C4 */
    d1 = set_word(d1, rd16(m, sp + 0x32u));         /* 0x0C66C8 */
    d6 = rd32(m, sp + 0x34u) & 0x03FF0000u;         /* 0x0C66CC..0x0C66D0 */

    d3 = set_word(d3, rd16(m, a0));                 /* 0x0C66D6 */
    a0 += 2u;
    d2 = rd32(m, a0);                               /* 0x0C66D8 */
    d2 = set_word(d2, rd16(m, a0));                 /* 0x0C66DA */
    a0 += 2u;
    d2 -= 0x00010001u;                              /* 0x0C66DC */
    d3 = set_word(d3, (uint16_t)(d3 - 1u));         /* 0x0C66E2 */

    for (;;) {
        d0 = set_word(d0, rd16(m, sp + 0x30u));     /* 0x0C66E4 */
        for (;;) {
            uint32_t d4 = ((d1 & 0x1Fu) << 8) | ((d0 & 0x3Fu) << 2); /* bfins */
            uint32_t d5n;

            d5n = rd32(m, a0);                      /* 0x0C66F2 */
            a0 += 4u;
            d5n ^= d6;
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu), d5n);
            d0 = set_word(d0, (uint16_t)(d0 + 1u)); /* 0x0C66FA */
            d2 = set_word(d2, (uint16_t)(d2 - 1u)); /* 0x0C66FC dbra */
            if ((d2 & 0xFFFFu) != 0xFFFFu)
                continue;
            break;
        }
        d2 = set_word(d2, (uint16_t)(d2 >> 16));    /* 0x0C6700..0x0C6704 */
        d1 = set_word(d1, (uint16_t)(d1 + 1u));     /* 0x0C6706 */
        d3 = set_word(d3, (uint16_t)(d3 - 1u));     /* 0x0C6708 dbra */
        if ((d3 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    r->d[0] = rd32(m, sp + 0u);                     /* 0x0C670C movem.l (a7)+ */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->a[0] = rd32(m, sp + 28u);
    r->a[1] = rd32(m, sp + 32u);
    r->a[7] = sp + 40u;                             /* pop save area + rts */
}


int Ea_0CA0F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x000CA11Cu;                         /* 0x0CA0F4 lea.l $ca11c(pc),a0 */
    uint32_t sp = r->a[7];

    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x1C60u));       /* 0x0CA0F0 */
    r->a[0] = a0;
    r->d[0] = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x0CA0F8 */
    if ((int32_t)r->d[0] <= 0) {                       /* 0x0CA0FC ble.b */
        r->a[7] = sp + 4u;                             /* 0x0CA11A rts */
        return 0;
    }

    push_word(m, r, 0x025Cu);                          /* 0x0CA0FE */
    push_word(m, r, 0x0004u);                          /* 0x0CA102 */
    push_word(m, r, 0xFFB9u);                          /* 0x0CA106 */
    push_long(m, r, 0x00614000u);                      /* 0x0CA10A */
    push_long(m, r, r->d[0]);                          /* 0x0CA110 */
    push_long(m, r, 0x0CA116u);                        /* 0x0CA112 bsr.w $c66bc */
    s_C66BC(m, r);
    r->a[7] += 14u;                                    /* 0x0CA116 lea.l $e(a7),a7 */
    r->a[7] = sp + 4u;                                 /* 0x0CA11A rts */
    return 0;
}
