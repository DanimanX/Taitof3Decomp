/* ROM 0x04BCF2: interpolate 9-bit tile/scroll values with quadratic fixed-point step (D4, D5, D6) across plane (D0&3) columns D1..D2 via 0x04B84A. */
#include "pb_auto.h"

/* ROM 0x04B84A: select gfx RAM plane base for (D0 & 3) and offset by (A5-0x626) + 2*D1.w. */
static int sPb_04B84A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u)); /* 0x04B84A andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B860u + (d0 & 3u) * 4u);        /* 0x04B84E movea.l $4b860(pc, d0.w * 4), a0 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u);    /* 0x04B856 adda.w -$626(a5), a0 */
    a0 += d1_ext;                                               /* 0x04B85A adda.w d1, a0 */
    a0 += d1_ext;                                               /* 0x04B85C adda.w d1, a0 */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x04B85E rts */
    return 0;
}

int Pb_04BCF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t save_sp;
    uint16_t d0w;
    uint16_t d1w;
    uint16_t d2w;
    uint32_t d3;
    uint32_t d4;
    uint32_t d5;
    uint32_t d6;
    uint32_t a0;
    int rc;

    push_long(m, r, r->a[6]);                       /* 0x04BCF2 link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 32u;
    r->a[7] = save_sp;                              /* 0x04BCF6 movem.l d0-d6/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->a[0]);

    d0w = rd16(m, a6 + 8u);                         /* 0x04BCFA move.w $8(a6), d0 */
    d1w = rd16(m, a6 + 0xAu);                       /* 0x04BCFE move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0004BD06u);                   /* 0x04BD02 bsr.w $4b84a */
    rc = sPb_04B84A(m, r);
    if (rc < 0) {
        return rc;
    }
    a0 = r->a[0];

    d2w = rd16(m, a6 + 0xCu);                       /* 0x04BD06 move.w $c(a6), d2 */
    d3 = 2u;                                        /* 0x04BD0A moveq #$2, d3 */
    d2w = (uint16_t)(d2w - d1w);                    /* 0x04BD0C sub.w d1, d2 */
    if ((d2w & 0x8000u) != 0u) {                    /* 0x04BD0E bpl.b $4bd14 */
        d2w = (uint16_t)(-(int16_t)d2w);            /* 0x04BD10 neg.w d2 */
        d3 = set_word(d3, (uint16_t)(-(int16_t)(uint16_t)d3)); /* 0x04BD12 neg.w d3 */
    }

    d4 = rd32(m, a6 + 0xEu);                        /* 0x04BD14 move.l $e(a6), d4 */
    d5 = rd32(m, a6 + 0x12u);                       /* 0x04BD18 move.l $12(a6), d5 */
    d6 = rd32(m, a6 + 0x16u);                       /* 0x04BD1C move.l $16(a6), d6 */

    while ((d2w & 0x8000u) == 0u) {                 /* 0x04BD20..0x04BD22 tst.w d2 ; bmi.b $4bd3a */
        uint32_t d0 = r->d[0];
        d4 = (d4 << 16) | (d4 >> 16);               /* 0x04BD24 swap d4 */
        d0 = set_word(d0, rd16(m, a0));             /* 0x04BD26 move.w (a0), d0 */
        d0 = (d0 & ~0x000001FFu) | (d4 & 0x000001FFu); /* 0x04BD28 bfins d4, d0{23:9} */
        wr16(m, a0, (uint16_t)d0);                  /* 0x04BD2C move.w d0, (a0) */
        r->d[0] = d0;
        d4 = (d4 << 16) | (d4 >> 16);               /* 0x04BD2E swap d4 */
        d4 += d5;                                   /* 0x04BD30 add.l d5, d4 */
        d5 += d6;                                   /* 0x04BD32 add.l d6, d5 */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x04BD34 subq.w #$1, d2 */
        a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d3; /* 0x04BD36 adda.w d3, a0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BD3A movem.l (a7)+, d0-d6/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[6] = rd32(m, a6);                          /* 0x04BD3E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BD40 rts */
    return 0;
}
