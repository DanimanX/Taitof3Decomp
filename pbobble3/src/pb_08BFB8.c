/* ROM 0x08BFB8: interpolate quadratic 16.16 fixed-point tile indices across tilemap words arg1..arg2 on plane arg0. */
#include "pb_auto.h"

/* ROM 0x08BB10: compute tilemap address A0 for plane (D0.w & 3) at word offset D1.w plus A5-0x626. */
static int sub_08BB10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(r->d[0] & 3u);         /* 0x08BB10 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0008BB26u + (uint32_t)d0 * 4u); /* 0x08BB14 movea.l $8bb26(pc, d0.w*4), a0 */
    int32_t d1 = (int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08BB1C adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1;                             /* 0x08BB20 adda.w d1, a0 */
    a0 += (uint32_t)d1;                             /* 0x08BB22 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BB24 rts */
    return 0;
}

int Pb_08BFB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 32u;
    uint16_t arg0, arg1, d2w, d3w;
    uint32_t d4, d5, d6, a0;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08BFB8 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08BFBC movem.l d0-d6/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->a[0]);

    arg0 = rd16(m, a6_frame + 8u);                  /* 0x08BFC0 move.w $8(a6), d0 */
    arg1 = rd16(m, a6_frame + 0x0Au);               /* 0x08BFC4 move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], arg0);
    r->d[1] = set_word(r->d[1], arg1);
    push_long(m, r, 0x0008BFCCu);                   /* 0x08BFC8 bsr.w $8bb10 */
    sub_08BB10(m, r);
    a0 = r->a[0];

    d2w = rd16(m, a6_frame + 0x0Cu);                /* 0x08BFCC move.w $c(a6), d2 */
    d3w = 2u;                                       /* 0x08BFD0 moveq #$2, d3 */
    d2w = (uint16_t)(d2w - arg1);                   /* 0x08BFD2 sub.w d1, d2 */
    if ((d2w & 0x8000u) != 0u) {                    /* 0x08BFD4 bpl.b $8bfda */
        d2w = (uint16_t)(-(int16_t)d2w);            /* 0x08BFD6 neg.w d2 */
        d3w = (uint16_t)(-(int16_t)d3w);            /* 0x08BFD8 neg.w d3 */
    }

    d4 = rd32(m, a6_frame + 0x0Eu);                 /* 0x08BFDA move.l $e(a6), d4 */
    d5 = rd32(m, a6_frame + 0x12u);                 /* 0x08BFDE move.l $12(a6), d5 */
    d6 = rd32(m, a6_frame + 0x16u);                 /* 0x08BFE2 move.l $16(a6), d6 */

    while ((int16_t)d2w >= 0) {                     /* 0x08BFE6..0x08BFE8 tst.w d2 ; bmi.b $8c000 */
        uint16_t d0w;
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x08BFEA swap d4 */
        d0w = rd16(m, a0);                          /* 0x08BFEC move.w (a0), d0 */
        d0w = (uint16_t)((d0w & 0xFE00u) | (d4 & 0x01FFu)); /* 0x08BFEE bfins d4, d0{23:9} */
        wr16(m, a0, d0w);                           /* 0x08BFF2 move.w d0, (a0) */
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x08BFF4 swap d4 */
        d4 += d5;                                   /* 0x08BFF6 add.l d5, d4 */
        d5 += d6;                                   /* 0x08BFF8 add.l d6, d5 */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x08BFFA subq.w #$1, d2 */
        a0 += (uint32_t)(int32_t)(int16_t)d3w;      /* 0x08BFFC adda.w d3, a0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C000 movem.l (a7)+, d0-d6/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C004 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C006 rts */
    return 0;
}
