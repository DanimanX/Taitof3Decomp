/* ROM 0x04BF5C: mark layer arg0 dirty in bitfield A5+0x2DA4 and set low 4 bits of plane words [arg1..arg2] to arg3. */
#include "pb_auto.h"

/* ROM 0x04B77A: map layer index D0 & 3 to dirty-bit word pair in D0.l from ROM 0x04B788. */
static int sub_04B77A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 3u);            /* 0x04B77A andi.w #$3, d0 */

    r->d[0] = rd32(m, 0x0004B788u + (uint32_t)idx * 4u); /* 0x04B77E move.l $4b788(pc, d0.w*4), d0 */
    r->a[7] += 4u;                                      /* 0x04B786 rts */
    return 0;
}

/* ROM 0x04B870: select plane base A0 for layer (D0 & 7) and offset by (A5-0x626) + 2*D1.w. */
static int sub_04B870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = (uint16_t)(r->d[0] & 7u);            /* 0x04B870 andi.w #$7, d0 */
    uint32_t a0 = rd32(m, 0x0004B886u + (uint32_t)idx * 4u); /* 0x04B874 movea.l $4b886(pc, d0.w*4), a0 */
    int32_t d1s = (int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04B87C adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1s;                                /* 0x04B880 adda.w d1, a0 */
    a0 += (uint32_t)d1s;                                /* 0x04B882 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], idx);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x04B884 rts */
    return 0;
}

int Pb_04BF5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;
    uint32_t inner_sp = save_sp - 12u;
    uint16_t d0w, d1w, d2w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);                         /* 0x04BF5C link.w a6, #$0 */
    r->a[7] = save_sp;                                  /* 0x04BF60 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 0x08u)); /* 0x04BF64 move.w $8(a6), d0 */
    push_long(m, r, 0x0004BF6Cu);                       /* 0x04BF68 bsr.w $4b77a */
    sub_04B77A(m, r);

    r->a[7] = inner_sp;                                 /* 0x04BF6C movem.l d0-d1/a0, -(a7) */
    wr32(m, inner_sp + 0u, r->d[0]);
    wr32(m, inner_sp + 4u, r->d[1]);
    wr32(m, inner_sp + 8u, r->a[0]);

    a0 = a5 + 0x2DA4u;                                  /* 0x04BF70 lea.l $2da4(a5), a0 */
    d0w = (uint16_t)r->d[0];
    wr16(m, inner_sp - 2u, d0w);                        /* 0x04BF74..0x04BF76 move.w d0, -(a7) ; move.w (a7)+, d0 */
    a0 += (uint32_t)(d0w >> 3);                         /* 0x04BF78..0x04BF7C lsr.w #3, d1 ; adda.w d1, a0 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | (uint8_t)(1u << (d0w & 7u)))); /* 0x04BF7E..0x04BF82 bset.b d0, (a0) */

    r->d[0] = rd32(m, inner_sp + 0u);                   /* 0x04BF84 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, inner_sp + 4u);
    r->a[0] = rd32(m, inner_sp + 8u);
    r->a[7] = save_sp;

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 0x08u)); /* 0x04BF88 move.w $8(a6), d0 */
    d1w = rd16(m, a6_frame + 0x0Au);                    /* 0x04BF8C move.w $a(a6), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0004BF94u);                       /* 0x04BF90 bsr.w $4b870 */
    sub_04B870(m, r);

    a0 = r->a[0];
    d2w = (uint16_t)(rd16(m, a6_frame + 0x0Cu) - d1w);  /* 0x04BF94..0x04BF98 move.w $c(a6), d2 ; sub.w d1, d2 */
    d0w = rd16(m, a6_frame + 0x0Eu);                    /* 0x04BF9A move.w $e(a6), d0 */
    do {                                                /* 0x04BF9E..0x04BFA6 */
        d1w = rd16(m, a0);                              /* 0x04BF9E move.w (a0), d1 */
        d1w = (uint16_t)((d1w & 0xFFF0u) | (d0w & 0x000Fu)); /* 0x04BFA0 bfins d0, d1{28:4} */
        wr16(m, a0, d1w);                               /* 0x04BFA4 move.w d1, (a0)+ */
        a0 += 2u;
    } while (d2w-- != 0u);                              /* 0x04BFA6 dbra d2, $4bf9e */

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x04BFAA movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x04BFAE unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x04BFB0 rts */
    return 0;
}
