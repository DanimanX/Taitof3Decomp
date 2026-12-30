/* ROM 0x005A7C: decode D0*8+1 4bpp sprite/tile rows from (A0)+ into 2bpp character RAM at 0x61E000 + (D1.w << 4). */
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

int Pb_005A7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint8_t x = 0u;

    r->a[7] = save_sp;                              /* 0x005A7C movem.l d1-d4/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->a[1]);

    d0w = (uint16_t)(d0w << 3);                     /* 0x005A86 lsl.w #$3, d0 */
    d1w = (uint16_t)(d1w << 4);                     /* 0x005A88 lsl.w #$4, d1 */
    a1 = (uint32_t)((int32_t)0x0061E000 + (int32_t)(int16_t)d1w); /* 0x005A80..0x005A8A lea $61e000, a1 ; adda.w d1, a1 */

    do {                                            /* 0x005A8C..0x005AC8 dbra d0, $5a8c */
        uint16_t d2w = 0u;                          /* 0x005A8C clr.w d2 */
        uint16_t d3w = 0u;                          /* 0x005A8E clr.w d3 */
        int half;

        for (half = 0; half < 2; half++) {          /* 0x005A90..0x005AA6 and 0x005AAA..0x005AC0 */
            uint32_t d1 = (uint32_t)rd16(m, a0) << 16; /* clr.l d1 ; move.w (a0)+, d1 ; swap d1 */
            uint16_t d4w = 3u;
            a0 += 2u;

            do {
                uint16_t lo;
                d1 = (d1 >> 4) | (d1 << 28);        /* ror.l #$4, d1 */
                lo = (uint16_t)d1;
                lo = (uint16_t)((lo << 4) | (lo >> 12)); /* rol.w #$4, d1 */
                roxr_w1(&lo, &x);                   /* roxr.w #$1, d1 */
                roxl_w1(&d2w, &x);                  /* roxl.w #$1, d2 */
                roxr_w1(&lo, &x);                   /* roxr.w #$1, d1 */
                roxl_w1(&d3w, &x);                  /* roxl.w #$1, d3 */
                d1 = (d1 & 0xFFFF0000u) | lo;
            } while (d4w-- != 0u);
        }

        wr8(m, a1++, (uint8_t)d3w);                 /* 0x005AC4 move.b d3, (a1)+ */
        wr8(m, a1++, (uint8_t)d2w);                 /* 0x005AC6 move.b d2, (a1)+ */
    } while (d0w-- != 0u);                          /* 0x005AC8 dbra d0, $5a8c */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x005ACC movem.l (a7)+, d1-d4/a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x005AD0 rts */
    return 0;
}
