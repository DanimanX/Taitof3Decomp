/* ROM 0x02ACE0: queue a layer-0 sprite entry (handler 0x3257E) for the object
 * at A4 onto the 0x409894 list, same test as 0x02AC5C:
 *
 *   02ACE0  swap D3 ; D3.w = word A4+2 ; andi.w #1 ; compare with A5-0x7F62
 *   02ACF0  D2 = D2 - long(A5-0x4714) + 0xC000 ; if D2 >= 0xC000 rts
 *   02AD04  swap D3 back ; if byte(A5-0x46F4)==0 rts
 *   02AD0C  A1 = long(A5+0x138E) ; if A1 >= 0x409894 rts
 *   02AD18  D2.w = word(A5-0x46FC) ; D0 = (D0-long(A5-0x2968))/D2 ;
 *           D1 /= D2 ; movem.w D0-D2,-(SP) ; jsr 0x25A0E ; if Z rts
 *   02AD30  pop D0-D2 ; ++word(A5+0x1392) ; write the 20-byte entry ;
 *           long(A5+0x138E) = A1 */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

/* 0x025A0E (also 0x025A82/0x025AF6/0x025B6A with other bases): project (D0,D1)
 * onto the tilemap layer and probe the 4 neighbouring slots (word at +2) until
 * one is free. Leaves D0/D1/D2 and A2 as the ROM does; returns 1 = all four
 * slots busy (Z clear), 0 = one was free. */
static int sGl_025A0E(const f3mem_t *m, f3regs_t *r, uint32_t base_ram,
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

int Gl_02ACE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w;

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);           /* 0x02ACE0 swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[4] + 2u); /* 0x02ACE2 */
    r->d[3] &= 0xFFFF0001u;                                 /* 0x02ACE6 andi.w #1 */
    if ((uint16_t)r->d[3] != rd16(m, a5 - 0x7F62u)) {       /* 0x02ACEA cmp.w */
        r->a[7] += 4u;                                      /* 0x02AD02 rts */
        return 0;
    }

    r->d[2] -= rd32(m, a5 - 0x4714u);                       /* 0x02ACF0 sub.l */
    r->d[2] += 0x0000C000u;                                 /* 0x02ACF4 addi.l */
    if (r->d[2] >= 0x0000C000u) {                           /* 0x02ACFA/0x02AD00 */
        r->a[7] += 4u;                                      /* 0x02AD02 rts */
        return 0;
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);            /* 0x02AD04 swap d3 */
    if (rd8(m, a5 - 0x46F4u) == 0u) {                       /* 0x02AD06 tst.b */
        r->a[7] += 4u;                                      /* 0x02AD5C rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x138Eu);                             /* 0x02AD0C movea.l */
    r->a[1] = a1;
    if (a1 >= 0x00409894u) {                                /* 0x02AD10 cmpa.l */
        r->a[7] += 4u;                                      /* 0x02AD5C rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x46FCu);                            /* 0x02AD18 move.w */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[0] -= rd32(m, a5 - 0x2968u);                       /* 0x02AD1C sub.l */
    r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d2w);       /* 0x02AD20 divs.w */
    r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d2w);       /* 0x02AD22 divs.w */

    r->a[7] -= 6u;                                          /* 0x02AD24 movem.w */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

    push_long(m, r, 0x0002AD2Eu);                           /* 0x02AD28 jsr */
    if (!sGl_025A0E(m, r, 0x00610000u, 0x7F34u, 0x46F2u)) {  /* 0x02AD2E beq */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02AD5E */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
        r->a[7] += 6u;
        r->a[7] += 4u;                                      /* 0x02AD62 rts */
        return 0;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02AD30 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
    r->a[7] += 6u;

    /* 0x02AD34..0x02AD5A write path (no capture reaches it yet, not counted) */
    wr16(m, a5 + 0x1392u, (uint16_t)(rd16(m, a5 + 0x1392u) + 1u)); /* 0x02AD34 */
    wr16(m, a1, 0u);                                        /* 0x02AD38 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x02AD3A */
    wr16(m, a1, (uint16_t)r->d[4]);                         /* 0x02AD40 */
    a1 += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) |                  /* 0x02AD42 andi.w #$c0 */
              (uint16_t)((uint16_t)r->d[3] & 0x00C0u);
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x02AD46 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02AD48 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                         /* 0x02AD4A */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02AD4C */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02AD4E */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                               /* 0x02AD50 */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x138Eu, a1);                              /* 0x02AD56 */
    r->a[7] += 4u;                                          /* 0x02AD5A rts */
    return 0;
}
