/* ROM 0x05E63E: initialize 8-byte fade/timer slot from table 0x05E6FE[D0[31:24]] with limit D0[23:16], step D0.w, current D1.w, and target D1[31:16]. */
#include "kk_auto.h"

int Kk_05E63E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t d0w, d2w, d3w;
    uint32_t a0;

    /* 0x05E63E movem.l d0-d3/a0,-(a7) */
    wr32(m, sp - 20u, d0);
    wr32(m, sp - 16u, d1);
    wr32(m, sp - 12u, r->d[2]);
    wr32(m, sp - 8u, r->d[3]);
    wr32(m, sp - 4u, r->a[0]);

    d2w = (uint16_t)d0;                                            /* 0x05E642 move.w d0,d2 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x05E644 swap d0 */
    d3w = (uint16_t)d0;                                            /* 0x05E646 move.w d0,d3 */
    d0w = (uint16_t)d0 & 0xFF00u;                                  /* 0x05E648 andi.w #$ff00,d0 */
    d0w = (uint16_t)((d0w << 8) | (d0w >> 8));                     /* 0x05E64C rol.w #$8,d0 */
    d3w &= 0x00FFu;                                                /* 0x05E64E andi.w #$ff,d3 */
    d0w = (uint16_t)(d0w << 2);                                    /* 0x05E652..0x05E654 add.w d0,d0 ; add.w d0,d0 */

    a0 = rd32(m, 0x0005E6FEu + (uint32_t)(int32_t)(int16_t)d0w);   /* 0x05E656..0x05E65C lea $5e6fe.l,a0 ; movea.l (a0,d0.w),a0 */
    wr8(m, a0 + 0u, 0u);                                           /* 0x05E660 move.b #$0,(a0) */
    wr8(m, a0 + 1u, (uint8_t)d3w);                                 /* 0x05E664 move.b d3,$1(a0) */
    wr16(m, a0 + 2u, d2w);                                         /* 0x05E668 move.w d2,$2(a0) */
    wr16(m, a0 + 4u, (uint16_t)d1);                                /* 0x05E66C move.w d1,$4(a0) */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x05E670 swap d1 */
    wr16(m, a0 + 6u, (uint16_t)d1);                                /* 0x05E672 move.w d1,$6(a0) */

    /* 0x05E676..0x05E67A movem.l (a7)+,d0-d3/a0 ; rts */
    r->a[7] = sp + 4u;
    return 0;
}
