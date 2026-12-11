/* ROM 0x02B000: queue a layer-2 sprite entry (handler 0x32404, pattern byte
 * from the 0x2EE74 table) after checking (d0 | *a6++) == 0 and bounds. */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    if (divisor == 0)
        return (uint32_t)dividend;
    int32_t quot = dividend / divisor;
    if (quot < -32768 || quot > 32767)
        return (uint32_t)dividend;
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)(int16_t)quot;
}

/* ROM 0x025AF6: layer-2 screen-slot probe; returns 1 if any of 4 slots is busy. */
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

int Gl_02B000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w;

    r->d[1] |= 0x0000006Du;                                 /* 0x02B000 ori.b #$6d, d1 */
    r->d[0] |= rd32(m, r->a[6]);                            /* 0x02B004 or.l (a6)+, d0 */
    r->a[6] += 4u;
    if (r->d[0] != 0u) {                                    /* 0x02B006 bne.b $2b01a */
        r->a[7] += 4u;                                      /* 0x02B01A rts */
        return 0;
    }

    r->d[2] -= rd32(m, a5 - 0x4314u);                       /* 0x02B008 sub.l -$4314(a5), d2 */
    r->d[2] += 0x0000C000u;                                 /* 0x02B00C addi.l #$c000, d2 */
    if (r->d[2] >= 0x0000C000u) {                           /* 0x02B012/0x02B018 */
        r->a[7] += 4u;                                      /* 0x02B01A rts */
        return 0;
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);            /* 0x02B01C swap d3 */
    if (rd8(m, a5 - 0x42F4u) == 0u) {                       /* 0x02B01E/0x02B022 */
        r->a[7] += 4u;                                      /* 0x02B074 rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x27A6u);                             /* 0x02B024 movea.l $27a6(a5), a1 */
    r->a[1] = a1;
    if (a1 >= 0x0040ACACu) {                                /* 0x02B028/0x02B02E */
        r->a[7] += 4u;                                      /* 0x02B074 rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x42FCu);                            /* 0x02B030 move.w -$42fc(a5), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] -= rd32(m, a5 - 0x2968u);                       /* 0x02B034 sub.l -$2968(a5), d0 */
    r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d2w);       /* 0x02B038 divs.w d2, d0 */
    r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d2w);       /* 0x02B03A divs.w d2, d1 */

    r->a[7] -= 6u;                                          /* 0x02B03C movem.w d0-d2, -(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

    push_long(m, r, 0x0002B046u);                           /* 0x02B040 jsr $25af6.l */
    if (!sGl_025AF6(m, r, 0x00614000u, 0x7F30u, 0x42F2u)) {  /* 0x02B046 beq.b $2b076 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02B076 movem.w (a7)+, d0-d2 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
        r->a[7] += 6u;
        r->a[7] += 4u;                                      /* 0x02B07A rts */
        return 0;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02B048 movem.w (a7)+, d0-d2 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
    r->a[7] += 6u;

    wr16(m, a5 + 0x27AAu, (uint16_t)(rd16(m, a5 + 0x27AAu) + 1u)); /* 0x02B04C addq.w #$1, $27aa(a5) */
    wr16(m, a1, 0u);                                        /* 0x02B050 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x02B052 move.b $3e20(pc, d2.w), d4 */
    wr16(m, a1, (uint16_t)r->d[4]);                         /* 0x02B058 move.w d4, (a1)+ */
    a1 += 2u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x00C0u)); /* 0x02B05A andi.w #$c0, d3 */
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x02B05E move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02B060 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                         /* 0x02B062 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02B064 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02B066 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032404u);                               /* 0x02B068 move.l #$32404, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x27A6u, a1);                              /* 0x02B06E move.l a1, $27a6(a5) */
    r->a[7] += 4u;                                          /* 0x02B072 rts */
    return 0;
}
