/* ROM 0x02AC5C: queue one sprite entry for the object at A4 onto the
 * 0x409894 sprite list when its Z-depth (D2) is in front and the 0x2EE74
 * layer-0 tile slot probe finds all four neighbours busy.
 *
 *   02AC5C  swap D3 ; D3.w = word A4+2 ; andi.w #1 ; compare with A5-0x7F62
 *   02AC6C  D2 = D2 - long(A5-0x4714) + 0xC000 ; if D2 >= 0xC000 rts
 *   02AC80  swap D3 back ; if byte(A5-0x46F4)==0 rts
 *   02AC88  A1 = long(A5+0x138E) ; if A1 >= 0x409894 rts
 *   02AC94  D2.w = word(A5-0x46FC) ; D0 = (D0-long(A5-0x2968))/D2 ;
 *           D1 /= D2 ; movem.w D0-D2,-(SP) ; jsr 0x25A0E ; if Z rts
 *   02ACAC  pop D0-D2 ; ++word(A5+0x1392) ; write the 20-byte entry ;
 *           long(A5+0x138E) = A1 */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

/* 0x025A0E: project (D0,D1) into sprite-RAM tile coordinates and probe the
 * 4 neighbouring layer-0 slots (word at +2) until one is free. Leaves D0/D1/D2
 * and A2 like the ROM and returns Z (1 = a tested slot was free). */
static int sGl_025A0E(const f3mem_t *m, f3regs_t *r)
{
    uint8_t scale_b = rd8(m, r->a[5] - 0x7F34u);
    uint16_t d0w, d1w, d2w;
    int nz = 1;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }

    d0w = (uint16_t)r->d[0] + 0x68u;
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, r->a[5] - 0x46F2u)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, r->a[5] - 0x46F0u))) >> 2) & 0x00FCu);

    r->a[2] = 0x00610000u;

    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);
    d0w = (uint16_t)(d0w + d1w);
    nz = rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w) != 0u;

done:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return nz;
}

int Gl_02AC5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w;
    int nz;

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);           /* 0x02AC5C swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[4] + 2u); /* 0x02AC5E */
    r->d[3] &= 0xFFFF0001u;                                 /* 0x02AC62 andi.w #1 */
    if ((uint16_t)r->d[3] != rd16(m, a5 - 0x7F62u)) {       /* 0x02AC66 cmp.w */
        r->a[7] += 4u;                                      /* 0x02AC7E rts */
        return 0;
    }

    r->d[2] -= rd32(m, a5 - 0x4714u);                       /* 0x02AC6C sub.l */
    r->d[2] += 0x0000C000u;                                 /* 0x02AC70 addi.l */
    if (r->d[2] >= 0x0000C000u) {                           /* 0x02AC76/0x02AC7C bcs */
        r->a[7] += 4u;                                      /* 0x02AC7E rts */
        return 0;
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);            /* 0x02AC80 swap d3 */
    if (rd8(m, a5 - 0x46F4u) == 0u) {                       /* 0x02AC82 tst.b */
        r->a[7] += 4u;                                      /* 0x02ACD8 rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x138Eu);                             /* 0x02AC88 movea.l */
    r->a[1] = a1;
    if (a1 >= 0x00409894u) {                                /* 0x02AC8C cmpa.l / bcc */
        r->a[7] += 4u;                                      /* 0x02ACD8 rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x46FCu);                            /* 0x02AC94 move.w */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[0] -= rd32(m, a5 - 0x2968u);                       /* 0x02AC98 sub.l */
    r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d2w);       /* 0x02AC9C divs.w */
    r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d2w);       /* 0x02AC9E divs.w */

    r->a[7] -= 6u;                                          /* 0x02ACA0 movem.w */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

    push_long(m, r, 0x0002ACAAu);                           /* 0x02ACA4 jsr */
    nz = sGl_025A0E(m, r);

    if (!nz) {                                              /* 0x02ACAA beq */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02ACDA */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
        r->a[7] += 6u;
        r->a[7] += 4u;                                      /* 0x02ACDE rts */
        return 0;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02ACAC */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
    r->a[7] += 6u;

    wr16(m, a5 + 0x1392u, (uint16_t)(rd16(m, a5 + 0x1392u) + 1u)); /* 0x02ACB0 */
    wr16(m, a1, 0u);                                        /* 0x02ACB4 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x02ACB6 */
    wr16(m, a1, (uint16_t)r->d[4]);                         /* 0x02ACBC */
    a1 += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) |                  /* 0x02ACBE andi.w #$c0 */
              (uint16_t)((uint16_t)r->d[3] & 0x00C0u);
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x02ACC2 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02ACC4 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                         /* 0x02ACC6 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02ACC8 */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02ACCA */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                               /* 0x02ACCC */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x138Eu, a1);                              /* 0x02ACD2 */
    r->a[7] += 4u;                                          /* 0x02ACD6 rts */
    return 0;
}
