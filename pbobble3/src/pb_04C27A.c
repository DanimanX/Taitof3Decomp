/* ROM 0x04C27A: mark layer dirty bit in A5+0x2DA4 and set bits 12..4 of line/clip RAM entries [arg1..arg2] for layer arg0. */
#include "pb_auto.h"

/* ROM 0x04B77A: map layer index D0.w (0..3) to dirty-bit word/long at 0x04B788. */
static int sPb_04B77A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x0003u); /* 0x04B77A */

    r->d[0] = rd32(m, 0x0004B788u + (uint32_t)d0w * 4u); /* 0x04B77E */
    r->a[7] += 4u;                                  /* 0x04B786 rts */
    return 0;
}

/* ROM 0x04B870: compute pointer A0 to line/clip RAM table[D0.w & 7] + A5[-0x626] + D1.w*2. */
static int sPb_04B870(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x0007u); /* 0x04B870 */
    uint32_t a0 = rd32(m, 0x0004B886u + (uint32_t)d0w * 4u); /* 0x04B874 */

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x04B87C */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x04B880 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x04B882 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04B884 rts */
    return 0;
}

int Pb_04C27A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x04C27A link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint32_t a0;
    uint16_t d0w, d1w, d2w, d7w, field;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x04C27E movem.l d0-d2/d7/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x04C282 */
    push_long(m, r, 0x0004C28Au);                   /* 0x04C286 bsr.w $4b77a */
    sPb_04B77A(m, r);

    r->a[7] -= 12u;                                 /* 0x04C28A movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = r->a[5] + 0x2DA4u;                         /* 0x04C28E */
    d0w = (uint16_t)r->d[0];
    push_word(m, r, d0w);                           /* 0x04C292 move.w d0,-(a7) */
    r->a[7] += 2u;                                  /* 0x04C294 move.w (a7)+,d0 */
    d1w = (uint16_t)(d0w >> 3);                     /* 0x04C296..0x04C298 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x04C29A */
    d0w &= 0x0007u;                                 /* 0x04C29C */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | (1u << d0w))); /* 0x04C2A0 bset.b d0,(a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x04C2A2 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x04C2A6 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 0x0Au)); /* 0x04C2AA */
    push_long(m, r, 0x0004C2B2u);                   /* 0x04C2AE bsr.w $4b870 */
    sPb_04B870(m, r);

    a0 = r->a[0];
    d1w = (uint16_t)r->d[1];
    d7w = (uint16_t)(rd16(m, a6_frame + 0x0Cu) - d1w); /* 0x04C2B2..0x04C2B6 */

    d0w = rd16(m, a6_frame + 0x0Eu);                /* 0x04C2B8 */
    d1w = rd16(m, a6_frame + 0x10u);                /* 0x04C2BC */
    d2w = rd16(m, a6_frame + 0x12u);                /* 0x04C2C0 */
    field = (uint16_t)((d1w & 0x000Fu) |            /* 0x04C2C4 bfins d0,d1{24:4} */
                       ((d0w & 0x000Fu) << 4) |     /* 0x04C2C8 bfins d2,d1{23:1} */
                       ((d2w & 0x0001u) << 8));

    for (;;) {                                      /* 0x04C2CC..0x04C2D4 */
        d2w = rd16(m, a0);
        d2w = (uint16_t)((d2w & 0xE00Fu) | ((field & 0x01FFu) << 4)); /* 0x04C2CE bfins d1,d2{19:9} */
        wr16(m, a0, d2w);                           /* 0x04C2D2 move.w d2,(a0)+ */
        a0 += 2u;
        if (d7w-- == 0u) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C2D8 movem.l (a7)+,d0-d2/d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04C2DC unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04C2DE rts */
    return 0;
}
