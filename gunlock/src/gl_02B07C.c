/* ROM 0x02B07C: queue a layer-2 sprite entry (handler 0x3247C, pattern byte
 * from the 0x2EE74 table) for the object at A4 onto the 0x40ACAC list:
 *
 *   02B07C  swap D3 ; D3.w = word A4+2 ; andi.w #1 ; compare with A5-0x7F62
 *   02B08C  D2 = D2 - long(A5-0x4314) + 0xC000 ; if D2 >= 0xC000 rts
 *   02B0A0  swap D3 back ; if byte(A5-0x42F4)==0 rts
 *   02B0A8  A1 = long(A5+0x27A6) ; if A1 >= 0x40ACAC rts
 *   02B0B4  D2.w = word(A5-0x42FC) ; D0 = (D0-long(A5-0x2968))/D2 ;
 *           D1 /= D2 ; movem.w D0-D2,-(SP) ; jsr 0x25AF6 ; if Z rts
 *   02B0CC  pop D0-D2 ; ++word(A5+0x27AA) ; D4.b = byte 0x2EE74+D2 ;
 *           write the 20-byte entry ; long(A5+0x27A6) = A1 */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

/* 0x025AF6 layer-2 probe (see 0x025A0E); 1 = all four slots busy. */
static int sGl_025AF6(const f3mem_t *m, f3regs_t *r, uint32_t base_ram,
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

int Gl_02B07C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w;

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);           /* 0x02B07C swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[4] + 2u); /* 0x02B07E */
    r->d[3] &= 0xFFFF0001u;                                 /* 0x02B082 andi.w #1 */
    if ((uint16_t)r->d[3] != rd16(m, a5 - 0x7F62u)) {       /* 0x02B086 cmp.w */
        r->a[7] += 4u;                                      /* 0x02B09E rts */
        return 0;
    }

    r->d[2] -= rd32(m, a5 - 0x4314u);                       /* 0x02B08C sub.l */
    r->d[2] += 0x0000C000u;                                 /* 0x02B090 addi.l */
    if (r->d[2] >= 0x0000C000u) {                           /* 0x02B096/0x02B09C */
        r->a[7] += 4u;                                      /* 0x02B09E rts */
        return 0;
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);            /* 0x02B0A0 swap d3 */
    if (rd8(m, a5 - 0x42F4u) == 0u) {                       /* 0x02B0A2 tst.b */
        r->a[7] += 4u;                                      /* 0x02B0F8 rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x27A6u);                             /* 0x02B0A8 movea.l */
    r->a[1] = a1;
    if (a1 >= 0x0040ACACu) {                                /* 0x02B0AC cmpa.l */
        r->a[7] += 4u;                                      /* 0x02B0F8 rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x42FCu);                            /* 0x02B0B4 move.w */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[0] -= rd32(m, a5 - 0x2968u);                       /* 0x02B0B8 sub.l */
    r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d2w);       /* 0x02B0BC divs.w */
    r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d2w);       /* 0x02B0BE divs.w */

    r->a[7] -= 6u;                                          /* 0x02B0C0 movem.w */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

    push_long(m, r, 0x0002B0CAu);                           /* 0x02B0C4 jsr */
    if (!sGl_025AF6(m, r, 0x00614000u, 0x7F30u, 0x42F2u)) {  /* 0x02B0CA beq */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02B0FA */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
        r->a[7] += 6u;
        r->a[7] += 4u;                                      /* 0x02B0FE rts */
        return 0;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02B0CC */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
    r->a[7] += 6u;

    wr16(m, a5 + 0x27AAu, (uint16_t)(rd16(m, a5 + 0x27AAu) + 1u)); /* 0x02B0D0 */
    wr16(m, a1, 0u);                                        /* 0x02B0D4 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x02B0D6 */
    wr16(m, a1, (uint16_t)r->d[4]);                         /* 0x02B0DC */
    a1 += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) |                  /* 0x02B0DE andi.w #$c0 */
              (uint16_t)((uint16_t)r->d[3] & 0x00C0u);
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x02B0E2 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02B0E4 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                         /* 0x02B0E6 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02B0E8 */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02B0EA */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                               /* 0x02B0EC */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x27A6u, a1);                              /* 0x02B0F2 */
    r->a[7] += 4u;                                          /* 0x02B0F6 rts */
    return 0;
}
