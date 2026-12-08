/* ROM 0x02AEF0: queue a layer-1 sprite entry (handler 0x3257E, pattern byte
 * from the 0x2EE74 table) for the object at A4 onto the 0x40A2A0 list:
 *
 *   02AEF0  swap D3 ; D3.w = word A4+2 ; andi.w #1 ; compare with A5-0x7F62
 *   02AF00  D2 = D2 - long(A5-0x4514) + 0xC000 ; if D2 >= 0xC000 rts
 *   02AF14  swap D3 back ; if byte(A5-0x44F4)==0 rts
 *   02AF1C  A1 = long(A5+0x1D9A) ; if A1 >= 0x40A2A0 rts
 *   02AF28  D2.w = word(A5-0x44FC) ; D0 = (D0-long(A5-0x2968))/D2 ;
 *           D1 /= D2 ; movem.w D0-D2,-(SP) ; jsr 0x25A82 ; if Z rts
 *   02AF40  pop D0-D2 ; ++word(A5+0x1D9E) ; D4.b = byte 0x2EE74+D2 ;
 *           write the 20-byte entry ; long(A5+0x1D9A) = A1 */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

/* 0x025A82 layer-1 probe (see 0x025A0E); 1 = all four slots busy. */
static int sGl_025A82(const f3mem_t *m, f3regs_t *r, uint32_t base_ram,
                      uint32_t scale_off, uint32_t scroll_off)
{
    uint8_t scale_b = rd8(m, r->a[5] - scale_off);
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
    d0w = (uint16_t)(((d0w + rd16(m, r->a[5] - scroll_off)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, r->a[5] - (scroll_off - 2u)))) >> 2) & 0x00FCu);

    r->a[2] = base_ram;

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

int Gl_02AEF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w;

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);           /* 0x02AEF0 swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[4] + 2u); /* 0x02AEF2 */
    r->d[3] &= 0xFFFF0001u;                                 /* 0x02AEF6 andi.w #1 */
    if ((uint16_t)r->d[3] != rd16(m, a5 - 0x7F62u)) {       /* 0x02AEFA cmp.w */
        r->a[7] += 4u;                                      /* 0x02AF12 rts */
        return 0;
    }

    r->d[2] -= rd32(m, a5 - 0x4514u);                       /* 0x02AF00 sub.l */
    r->d[2] += 0x0000C000u;                                 /* 0x02AF04 addi.l */
    if (r->d[2] >= 0x0000C000u) {                           /* 0x02AF0A/0x02AF10 */
        r->a[7] += 4u;                                      /* 0x02AF12 rts */
        return 0;
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);            /* 0x02AF14 swap d3 */
    if (rd8(m, a5 - 0x44F4u) == 0u) {                       /* 0x02AF16 tst.b */
        r->a[7] += 4u;                                      /* 0x02AF6C rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x1D9Au);                             /* 0x02AF1C movea.l */
    r->a[1] = a1;
    if (a1 >= 0x0040A2A0u) {                                /* 0x02AF20 cmpa.l */
        r->a[7] += 4u;                                      /* 0x02AF6C rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x44FCu);                            /* 0x02AF28 move.w */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[0] -= rd32(m, a5 - 0x2968u);                       /* 0x02AF2C sub.l */
    r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d2w);       /* 0x02AF30 divs.w */
    r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d2w);       /* 0x02AF32 divs.w */

    r->a[7] -= 6u;                                          /* 0x02AF34 movem.w */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

    push_long(m, r, 0x0002AF3Eu);                           /* 0x02AF38 jsr */
    if (!sGl_025A82(m, r, 0x00612000u, 0x7F32u, 0x44F2u)) {  /* 0x02AF3E beq */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02AF6E */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
        r->a[7] += 6u;
        r->a[7] += 4u;                                      /* 0x02AF72 rts */
        return 0;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02AF40 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
    r->a[7] += 6u;

    /* 0x02AF44..0x02AF6A write path (no capture reaches it yet, not counted) */
    wr16(m, a5 + 0x1D9Eu, (uint16_t)(rd16(m, a5 + 0x1D9Eu) + 1u)); /* 0x02AF44 */
    wr16(m, a1, 0u);                                        /* 0x02AF48 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x02AF4A */
    wr16(m, a1, (uint16_t)r->d[4]);                         /* 0x02AF50 */
    a1 += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) |                  /* 0x02AF52 andi.w #$c0 */
              (uint16_t)((uint16_t)r->d[3] & 0x00C0u);
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x02AF56 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02AF58 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                         /* 0x02AF5A */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02AF5C */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02AF5E */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                               /* 0x02AF60 */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x1D9Au, a1);                              /* 0x02AF66 */
    r->a[7] += 4u;                                          /* 0x02AF6A rts */
    return 0;
}
