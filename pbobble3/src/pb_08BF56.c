/* ROM 0x08BF56: interpolate 16.16 fixed-point tile indices across tilemap words arg1..arg2 on plane arg0 using Pb_08BC3C. */
#include "pb_auto.h"

/* ROM 0x08BB10: compute tilemap address A0 in 0x624400..0x624600 for plane (D0.w & 3) at word offset D1.w plus A5-0x626. */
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

int Pb_08BF56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08BF56 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 36u;
    uint16_t arg0, arg1, d2w, d3w;
    uint32_t d1, d5, d6, d7, a0;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08BF5A movem.l d0-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);

    arg0 = rd16(m, a6_frame + 8u);                  /* 0x08BF5E move.w $8(a6), d0 */
    arg1 = rd16(m, a6_frame + 0x0Au);               /* 0x08BF62 move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], arg0);
    r->d[1] = set_word(r->d[1], arg1);
    push_long(m, r, 0x0008BF6Au);                   /* 0x08BF66 bsr.w $8bb10 */
    sub_08BB10(m, r);
    a0 = r->a[0];

    d2w = rd16(m, a6_frame + 0x0Cu);                /* 0x08BF6A move.w $c(a6), d2 */
    d3w = 2u;                                       /* 0x08BF6E moveq #$2, d3 */
    d2w = (uint16_t)(d2w - arg1);                   /* 0x08BF70 sub.w d1, d2 */
    if ((d2w & 0x8000u) != 0u) {                    /* 0x08BF72 bpl.b $8bf78 */
        d2w = (uint16_t)(-(int16_t)d2w);            /* 0x08BF74 neg.w d2 */
        d3w = (uint16_t)(-(int16_t)d3w);            /* 0x08BF76 neg.w d3 */
    }

    d1 = ((uint32_t)rd16(m, a6_frame + 0x0Eu) << 16) | 0x8000u; /* 0x08BF78..0x08BF7E */
    d5 = rd32(m, a6_frame + 0x10u);                 /* 0x08BF82 move.l $10(a6), d5 */
    d6 = rd32(m, a6_frame + 0x14u);                 /* 0x08BF86 move.l $14(a6), d6 */
    d7 = rd32(m, a6_frame + 0x18u);                 /* 0x08BF8A move.l $18(a6), d7 */

    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = (uint32_t)(int32_t)(int16_t)d3w;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;

    while ((int16_t)d2w >= 0) {                     /* 0x08BF8E..0x08BF90 tst.w d2 ; bmi.b $8bfb0 */
        uint16_t d0w;
        r->d[0] = d5;                               /* 0x08BF92 move.l d5, d0 */
        push_long(m, r, 0x0008BF98u);               /* 0x08BF94 bsr.w $8bc3c */
        if (Pb_08BC3C(m, r) < 0) {
            return -1;
        }
        d1 -= r->d[0];                              /* 0x08BF98 sub.l d0, d1 */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x08BF9A swap d1 */
        d0w = rd16(m, a0);                          /* 0x08BF9C move.w (a0), d0 */
        d0w = (uint16_t)((d0w & 0xFE00u) | (d1 & 0x01FFu)); /* 0x08BF9E bfins d1, d0{23:9} */
        wr16(m, a0, d0w);                           /* 0x08BFA2 move.w d0, (a0) */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x08BFA4 swap d1 */
        r->d[1] = d1;
        d5 += d6;                                   /* 0x08BFA6 add.l d6, d5 */
        d6 += d7;                                   /* 0x08BFA8 add.l d7, d6 */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x08BFAA subq.w #$1, d2 */
        a0 += (uint32_t)(int32_t)(int16_t)d3w;      /* 0x08BFAC adda.w d3, a0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08BFB0 movem.l (a7)+, d0-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08BFB4 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08BFB6 rts */
    return 0;
}
