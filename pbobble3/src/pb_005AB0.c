/* ROM 0x005AB0: mid-loop entry of Pb_005A7C decoding 4bpp sprite/tile rows from (A0)+ into 2bpp character RAM (A1)+, popping D1-D4/A1 and returning. */
#include "pb_auto.h"

static void roxr_w1(uint16_t *v, uint8_t *x)
{
    uint8_t nx = (uint8_t)(*v & 1u);
    *v = (uint16_t)((*v >> 1) | ((uint16_t)(*x) << 15));
    *x = nx;
}

static void roxl_w1(uint16_t *v, uint8_t *x)
{
    uint8_t nx = (uint8_t)((*v >> 15) & 1u);
    *v = (uint16_t)((*v << 1) | (uint16_t)(*x));
    *x = nx;
}

static void decode_half(uint32_t *d1p, uint16_t *d2w, uint16_t *d3w, uint8_t *x)
{
    uint32_t d1 = *d1p;
    uint16_t d4w = 3u;                              /* 0x005A96 / 0x005AB0 move.w #$3, d4 */

    do {                                            /* 0x005A9A..0x005AA6 / 0x005AB4..0x005AC0 */
        uint16_t lo;
        d1 = (d1 >> 4) | (d1 << 28);                /* ror.l #$4, d1 */
        lo = (uint16_t)d1;
        lo = (uint16_t)((lo << 4) | (lo >> 12));    /* rol.w #$4, d1 */
        roxr_w1(&lo, x);                            /* roxr.w #$1, d1 */
        roxl_w1(d2w, x);                            /* roxl.w #$1, d2 */
        roxr_w1(&lo, x);                            /* roxr.w #$1, d1 */
        roxl_w1(d3w, x);                            /* roxl.w #$1, d3 */
        d1 = (d1 & 0xFFFF0000u) | lo;
    } while (d4w-- != 0u);

    *d1p = d1;
}

int Pb_005AB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint8_t x = (uint8_t)((r->sr >> 4) & 1u);
    int first = 1;

    for (;;) {
        if (!first) {
            d2w = 0u;                               /* 0x005A8C clr.w d2 */
            d3w = 0u;                               /* 0x005A8E clr.w d3 */
            d1 = (uint32_t)rd16(m, a0) << 16;       /* 0x005A90..0x005A94 clr.l d1 ; move.w (a0)+, d1 ; swap d1 */
            a0 += 2u;
            decode_half(&d1, &d2w, &d3w, &x);       /* 0x005A96..0x005AA6 */
            d1 = (uint32_t)rd16(m, a0) << 16;       /* 0x005AAA..0x005AAE clr.l d1 ; move.w (a0)+, d1 ; swap d1 */
            a0 += 2u;
        }
        first = 0;

        decode_half(&d1, &d2w, &d3w, &x);           /* 0x005AB0..0x005AC0 */
        wr8(m, a1++, (uint8_t)d3w);                 /* 0x005AC4 move.b d3, (a1)+ */
        wr8(m, a1++, (uint8_t)d2w);                 /* 0x005AC6 move.b d2, (a1)+ */
        if (d0w-- == 0u) {                          /* 0x005AC8 dbra d0, $5a8c */
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;

    {
        uint32_t sp = r->a[7];
        r->d[1] = rd32(m, sp + 0u);                 /* 0x005ACC movem.l (a7)+, d1-d4/a1 */
        r->d[2] = rd32(m, sp + 4u);
        r->d[3] = rd32(m, sp + 8u);
        r->d[4] = rd32(m, sp + 12u);
        r->a[1] = rd32(m, sp + 16u);
        r->a[7] = sp + 24u;                         /* 0x005AD0 rts */
    }
    return 0;
}
