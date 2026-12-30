/* ROM 0x08C540: mark layer dirty bit in A5+0x2E18 and set bits 12..4 of line/clip RAM entries [arg1..arg2] for layer arg0. */
#include "pb_auto.h"

/* ROM 0x08BA40: map layer index D0.w (0..3) to dirty-bit word/long at 0x08BA4E. */
static int sPb_08BA40(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x0003u); /* 0x08BA40 */

    r->d[0] = rd32(m, 0x0008BA4Eu + (uint32_t)d0w * 4u); /* 0x08BA44 */
    r->a[7] += 4u;                                  /* 0x08BA4C rts */
    return 0;
}

/* ROM 0x08BB36: compute pointer A0 to line/clip RAM table[D0.w & 7] + A5[-0x626] + D1.w*2. */
static int sPb_08BB36(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x0007u); /* 0x08BB36 */
    uint32_t a0 = rd32(m, 0x0008BB4Cu + (uint32_t)d0w * 4u); /* 0x08BB3A */

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x08BB42 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x08BB46 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x08BB48 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BB4A rts */
    return 0;
}

int Pb_08C540(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08C540 link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint32_t a0;
    uint16_t d0w, d1w, d2w, d7w, field;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08C544 movem.l d0-d2/d7/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x08C548 */
    push_long(m, r, 0x0008C550u);                   /* 0x08C54C bsr.w $8ba40 */
    sPb_08BA40(m, r);

    r->a[7] -= 12u;                                 /* 0x08C550 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = r->a[5] + 0x2E18u;                         /* 0x08C554 */
    d0w = (uint16_t)r->d[0];
    push_word(m, r, d0w);                           /* 0x08C558 move.w d0,-(a7) */
    r->a[7] += 2u;                                  /* 0x08C55A move.w (a7)+,d0 */
    d1w = (uint16_t)(d0w >> 3);                     /* 0x08C55C..0x08C55E */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x08C560 */
    d0w &= 0x0007u;                                 /* 0x08C562 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | (1u << d0w))); /* 0x08C566 bset.b d0,(a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08C568 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x08C56C */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 0x0Au)); /* 0x08C570 */
    push_long(m, r, 0x0008C578u);                   /* 0x08C574 bsr.w $8bb36 */
    sPb_08BB36(m, r);

    a0 = r->a[0];
    d1w = (uint16_t)r->d[1];
    d7w = (uint16_t)(rd16(m, a6_frame + 0x0Cu) - d1w); /* 0x08C578..0x08C57C */

    d0w = rd16(m, a6_frame + 0x0Eu);                /* 0x08C57E */
    d1w = rd16(m, a6_frame + 0x10u);                /* 0x08C582 */
    d2w = rd16(m, a6_frame + 0x12u);                /* 0x08C586 */
    field = (uint16_t)((d1w & 0x000Fu) |            /* 0x08C58A bfins d0,d1{24:4} */
                       ((d0w & 0x000Fu) << 4) |     /* 0x08C58E bfins d2,d1{23:1} */
                       ((d2w & 0x0001u) << 8));

    for (;;) {                                      /* 0x08C592..0x08C59A */
        d2w = rd16(m, a0);
        d2w = (uint16_t)((d2w & 0xE00Fu) | ((field & 0x01FFu) << 4)); /* 0x08C594 bfins d1,d2{19:9} */
        wr16(m, a0, d2w);                           /* 0x08C598 move.w d2,(a0)+ */
        a0 += 2u;
        if (d7w-- == 0u) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C59E movem.l (a7)+,d0-d2/d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C5A2 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C5A4 rts */
    return 0;
}
