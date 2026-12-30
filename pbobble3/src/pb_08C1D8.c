/* ROM 0x08C1D8: fill line RAM entries for channel D0 from y0 to y1 using quadratic fixed-point stepping. */
#include "pb_auto.h"

/* ROM 0x08BB6C: compute line RAM pointer for channel (D0 & 3) at scanline D1 + A5-0x626. */
static int sub_08BB6C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x08BB6C andi.w #$3, d0 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint32_t a0 = rd32(m, 0x0008BB82u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x08BB70 movea.l $8bb82(pc, d0.w*4), a0 */

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x08BB78 adda.w -$626(a5), a0 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x08BB7C adda.w d1, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x08BB7E adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BB80 rts */
    return 0;
}

int Pb_08C1D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t save_sp = a6 - 36u;
    uint16_t d0w, d1w, d6w, d7w;
    uint32_t d3, d4, d5, a0;

    wr32(m, a6, r->a[6]);                           /* 0x08C1D8 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x08C1DC movem.l d0-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);

    d0w = rd16(m, a6 + 8u);                         /* 0x08C1E0 move.w $8(a6), d0 */
    d1w = rd16(m, a6 + 0xAu);                       /* 0x08C1E4 move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[6] = a6;
    push_long(m, r, 0x0008C1ECu);                   /* 0x08C1E8 bsr.w $8bb6c */
    sub_08BB6C(m, r);
    a0 = r->a[0];

    d3 = rd32(m, a6 + 0xEu);                        /* 0x08C1EC move.l $e(a6), d3 */
    d4 = rd32(m, a6 + 0x12u);                       /* 0x08C1F0 move.l $12(a6), d4 */
    d5 = rd32(m, a6 + 0x16u);                       /* 0x08C1F4 move.l $16(a6), d5 */
    d6w = 2u;                                       /* 0x08C1F8 moveq #$2, d6 */
    d7w = (uint16_t)(rd16(m, a6 + 0xCu) - d1w);     /* 0x08C1FA..0x08C1FE move.w $c(a6), d7 ; sub.w d1, d7 */
    if ((int16_t)d7w < 0) {                         /* 0x08C200 bpl.b $8c206 */
        d6w = (uint16_t)(0u - d6w);                 /* 0x08C202 neg.w d6 */
        d7w = (uint16_t)(0u - d7w);                 /* 0x08C204 neg.w d7 */
    }

    do {                                            /* 0x08C206..0x08C216 */
        uint16_t val = (uint16_t)((d3 >> 16) & 0x00FFu); /* 0x08C206..0x08C20C */
        wr16(m, a0, val);                           /* 0x08C20E move.w d1, (a0) */
        d3 += d4;                                   /* 0x08C210 add.l d4, d3 */
        d4 += d5;                                   /* 0x08C212 add.l d5, d4 */
        a0 += (uint32_t)(int32_t)(int16_t)d6w;      /* 0x08C214 adda.w d6, a0 */
    } while (d7w-- != 0u);                          /* 0x08C216 dbra d7, $8c208 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C21A movem.l (a7)+, d0-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6);                          /* 0x08C21E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C220 rts */
    return 0;
}
