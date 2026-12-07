/* ROM 0x02BE42: scan Z layers at A5+0x45CC, probe tilemap, queue 0x32404 entry */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

static int probe_tilemap_2x2(const f3mem_t *m, f3regs_t *r,
                             uint32_t scale_off, uint32_t x_off, uint32_t y_off,
                             uint32_t vram_base)
{
    uint32_t a5 = r->a[5];
    uint8_t scale_b = rd8(m, a5 - scale_off);
    uint16_t d0w, d1w, d2w;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }

    d0w = (uint16_t)r->d[0] + 0x68u;
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, a5 - x_off)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, a5 - y_off))) >> 2) & 0x00FCu);
    r->a[2] = vram_base;

    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, vram_base + 2u + (int32_t)(int16_t)d2w) == 0u) {
        goto z_zero;
    }
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, vram_base + 2u + (int32_t)(int16_t)d2w) == 0u) {
        goto z_zero;
    }
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, vram_base + 2u + (int32_t)(int16_t)d2w) == 0u) {
        goto z_zero;
    }
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);
    d0w = (uint16_t)(d0w + d1w);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return rd16(m, vram_base + 2u + (int32_t)(int16_t)d0w) != 0u;

z_zero:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return 0;
}

int Gl_02BE42(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t ptr_off;
        uint32_t limit;
        uint32_t cnt_off;
    } queues[4] = {
        { 0x138Eu, 0x00409894u, 0x1392u },
        { 0x1D9Au, 0x0040A2A0u, 0x1D9Eu },
        { 0x27A6u, 0x0040ACACu, 0x27AAu },
        { 0x31B2u, 0x0040B6B8u, 0x31B6u },
    };
    uint32_t a5 = r->a[5];
    uint16_t d3w = rd16(m, r->a[4] + 2u) & 1u;        /* 0x02BE42 move.w 2(a4), d3 ; andi.w #1, d3 */
    uint16_t d6w;

    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, a5 - 0x7F62u)) {                 /* 0x02BE4A cmp.w -$7f62(a5), d3 ; bne.w $2bf8e */
        r->a[7] += 4u;                                  /* 0x02BF8E rts */
        return 0;
    }

    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02BE52 sub.l -$2968(a5), d0 */
    r->d[3] = 0u;                                       /* 0x02BE56 moveq #$0, d3 */
    d6w = rd16(m, a5 + 0x45CAu);                        /* 0x02BE58 move.w $45ca(a5), d6 */
    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w < 0) {                             /* 0x02BE5C bmi.w $2bf8e */
        r->a[7] += 4u;
        return 0;
    }
    r->a[2] = a5 + 0x45CCu;                             /* 0x02BE60 lea.l $45cc(a5), a2 */

    for (;;) {
        r->d[7] = r->d[2] - rd32(m, r->a[2]) + 0x0000C000u; /* 0x02BE64..0x02BE68 */
        if (r->d[7] < 0x0000C000u) {                    /* 0x02BE6E cmpi.l #$c000, d7 ; bcs.b $2be84 */
            uint16_t d7w, d2w;
            int nonzero;

            push_long(m, r, r->a[2]);                   /* 0x02BE84 movem.l d0-d2/a2, -(a7) */
            push_long(m, r, r->d[2]);
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);

            d7w = rd16(m, r->a[2] + 6u);                /* 0x02BE88 move.w 6(a2), d7 */
            r->d[7] = set_word(r->d[7], d7w);
            r->d[0] = divs_w(r->d[0], (int16_t)d7w);    /* 0x02BE8C divs.w d7, d0 */
            r->d[1] = divs_w(r->d[1], (int16_t)d7w);    /* 0x02BE8E divs.w d7, d1 */
            d2w = rd16(m, r->a[2] + 4u);                /* 0x02BE90 move.w 4(a2), d2 */
            r->d[2] = set_word(r->d[2], d2w);

            push_word(m, r, d2w);                       /* 0x02BE94 movem.w d0-d2, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, (uint16_t)r->d[0]);

            push_long(m, r, 0x0002BE9Eu);               /* 0x02BE98 jsr ([$3bce4,pc,d2.w*4]) */
            switch ((int16_t)d2w) {
            case 0:
                /* 0x025A0E (no capture reaches it yet, not counted) */
                nonzero = probe_tilemap_2x2(m, r, 0x7F34u, 0x46F2u, 0x46F0u, 0x610000u);
                break;
            case 1:
                /* 0x025A82 (no capture reaches it yet, not counted) */
                nonzero = probe_tilemap_2x2(m, r, 0x7F32u, 0x44F2u, 0x44F0u, 0x612000u);
                break;
            case 2:
                if (Gl_025AF6(m, r) < 0) {
                    return -1;
                }
                nonzero = (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[2]) != 0u &&
                           rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[0]) != 0u);
                break;
            case 3:
                if (Gl_025B6A(m, r) < 0) {
                    return -1;
                }
                nonzero = (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[2]) != 0u &&
                           rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[0]) != 0u);
                break;
            default:
                return -1;
            }

            if (nonzero) {                              /* 0x02BE9E bne.b $2bea8 */
                uint32_t a1;
                uint8_t b;

                /* 0x02BEA8 movem.w (a7)+, d0-d2 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
                r->a[7] += 2u;
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
                r->a[7] += 2u;
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
                r->a[7] += 2u;
                r->a[7] += 0x10u;                       /* 0x02BEAC lea.l $10(a7), a7 */

                d2w = (uint16_t)r->d[2];
                if (d2w > 3u) {
                    return -1;
                }
                /* 0x02BEB0 jmp ([$2beb6,pc,d2.w*4]) */
                a1 = rd32(m, a5 + queues[d2w].ptr_off);
                r->a[1] = a1;
                if (a1 >= queues[d2w].limit) {
                    r->a[7] += 4u;
                    return 0;
                }
                wr16(m, a5 + queues[d2w].cnt_off,
                     (uint16_t)(rd16(m, a5 + queues[d2w].cnt_off) + 1u));
                wr16(m, a1, 0u);
                a1 += 2u;
                b = rd8(m, 0x0002EE74u + (int32_t)(int16_t)(uint16_t)r->d[7]);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
                wr16(m, a1, (uint16_t)r->d[4]);
                a1 += 2u;
                wr16(m, a1, (uint16_t)r->d[3]);
                a1 += 2u;
                wr16(m, a1, (uint16_t)r->d[0]);
                a1 += 2u;
                wr16(m, a1, (uint16_t)r->d[1]);
                a1 += 2u;
                wr16(m, a1, (uint16_t)r->d[5]);
                a1 += 2u;
                wr32(m, a1, r->a[0]);
                a1 += 4u;
                wr32(m, a1, 0x00032404u);
                a1 += 4u;
                r->a[1] = a1;
                wr32(m, a5 + queues[d2w].ptr_off, a1);
                r->a[7] += 4u;
                return 0;
            }

            r->a[7] += 6u;                              /* 0x02BEA0 addq.l #$6, a7 */
            r->d[0] = rd32(m, r->a[7]);                 /* 0x02BEA2 movem.l (a7)+, d0-d2/a2 */
            r->a[7] += 4u;
            r->d[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->d[2] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[2] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }

        /* 0x02BE76 */
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x40u));
        r->a[2] += 8u;                                  /* 0x02BE7A addq.l #$8, a2 */
        d6w = (uint16_t)(d6w - 1u);                     /* 0x02BE7C dbra d6, $2be64 */
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                      /* 0x02BE80..0x02BF8E rts */
    return 0;
}
