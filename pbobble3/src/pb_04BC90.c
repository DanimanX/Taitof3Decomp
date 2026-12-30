/* ROM 0x04BC90: interpolate 9-bit tile/scroll values across plane (D0&3) columns D1..D2 subtracting 0x04B976(D5) each step. */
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

int Pb_04BC90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t save_sp;
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t d1, d5, d6, d7, a0;
    int rc;

    push_long(m, r, r->a[6]);                       /* 0x04BC90 link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 36u;
    r->a[7] = save_sp;                              /* 0x04BC94 movem.l d0-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);

    d0w = rd16(m, a6 + 8u);                         /* 0x04BC98 move.w $8(a6), d0 */
    d1w = rd16(m, a6 + 0xAu);                       /* 0x04BC9C move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0004BCA4u);                   /* 0x04BCA0 bsr.w $4b84a */
    if ((rc = sPb_04B84A(m, r)) < 0) {
        return rc;
    }
    a0 = r->a[0];

    d2w = rd16(m, a6 + 0xCu);                       /* 0x04BCA4 move.w $c(a6), d2 */
    d3w = 2u;                                       /* 0x04BCA8 moveq #$2, d3 */
    d2w = (uint16_t)(d2w - d1w);                    /* 0x04BCAA sub.w d1, d2 */
    if ((d2w & 0x8000u) != 0u) {                    /* 0x04BCAC bpl.b $4bcb2 */
        d2w = (uint16_t)(-(int16_t)d2w);            /* 0x04BCAE neg.w d2 */
        d3w = (uint16_t)(-(int16_t)d3w);            /* 0x04BCB0 neg.w d3 */
    }

    d1 = ((uint32_t)rd16(m, a6 + 0xEu) << 16) | 0x8000u; /* 0x04BCB2..0x04BCB8 move.w $e(a6),d1 ; swap d1 ; move.w #$8000,d1 */
    d5 = rd32(m, a6 + 0x10u);                       /* 0x04BCBC move.l $10(a6), d5 */
    d6 = rd32(m, a6 + 0x14u);                       /* 0x04BCC0 move.l $14(a6), d6 */
    d7 = rd32(m, a6 + 0x18u);                       /* 0x04BCC4 move.l $18(a6), d7 */

    while ((d2w & 0x8000u) == 0u) {                 /* 0x04BCC8..0x04BCCA tst.w d2 ; bmi.b $4bcea */
        uint32_t d0;
        r->d[0] = d5;                               /* 0x04BCCC move.l d5, d0 */
        r->d[1] = d1;
        push_long(m, r, 0x0004BCD2u);               /* 0x04BCCE bsr.w $4b976 */
        if ((rc = Pb_04B976(m, r)) < 0) {
            return rc;
        }
        d1 -= r->d[0];                              /* 0x04BCD2 sub.l d0, d1 */
        d1 = (d1 << 16) | (d1 >> 16);               /* 0x04BCD4 swap d1 */
        d0 = set_word(r->d[0], rd16(m, a0));        /* 0x04BCD6 move.w (a0), d0 */
        d0 = (d0 & ~0x000001FFu) | (d1 & 0x000001FFu); /* 0x04BCD8 bfins d1, d0{23:9} */
        wr16(m, a0, (uint16_t)d0);                  /* 0x04BCDC move.w d0, (a0) */
        r->d[0] = d0;
        d1 = (d1 << 16) | (d1 >> 16);               /* 0x04BCDE swap d1 */
        d5 += d6;                                   /* 0x04BCE0 add.l d6, d5 */
        d6 += d7;                                   /* 0x04BCE2 add.l d7, d6 */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x04BCE4 subq.w #$1, d2 */
        a0 += (uint32_t)(int32_t)(int16_t)d3w;      /* 0x04BCE6 adda.w d3, a0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BCEA movem.l (a7)+, d0-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6);                          /* 0x04BCEE unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BCF0 rts */
    return 0;
}
