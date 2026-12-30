/* ROM 0x066B6E: format 32-bit value 8(A6) as C(A6) hex digits at E(A6) as (2*attr, ascii_char) pairs, returning dst end ptr in D0. */
#include "pb_auto.h"

int Pb_066B6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 20u;
    uint32_t d7, a0;
    uint16_t d1w, d3w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x066B6E link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x066B72 movem.l d1-d3/d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    d7 = rd32(m, a6_frame + 8u);                    /* 0x066B76 move.l $8(a6), d7 */
    d1w = rd16(m, a6_frame + 0x0Cu);                /* 0x066B7A move.w $c(a6), d1 */
    a0 = rd32(m, a6_frame + 0x0Eu);                 /* 0x066B7E movea.l $e(a6), a0 */
    d3w = rd16(m, a6_frame + 0x12u);                /* 0x066B82 move.w $12(a6), d3 */
    d3w = (uint16_t)((d3w + d3w) & 0x003Eu);        /* 0x066B86..0x066B88 add.w d3, d3 ; andi.w #$3e, d3 */

    a0 += (uint32_t)(int32_t)(int16_t)(d1w + d1w);  /* 0x066B8C..0x066B90 */
    r->d[0] = a0;                                   /* 0x066B92 move.l a0, d0 */

    for (;;) {
        uint16_t nib;
        d1w = (uint16_t)(d1w - 1u);                 /* 0x066B94 subq.w #$1, d1 */
        if ((int16_t)d1w < 0) {                     /* 0x066B96 blt.b $66bb6 */
            break;
        }
        nib = (uint16_t)(d7 & 0x000Fu);             /* 0x066B98..0x066B9A move.w d7, d2 ; andi.w #$f, d2 */
        if ((int16_t)nib < 0x0A) {                  /* 0x066B9E..0x066BA2 cmpi.w #$a, d2 ; bge.b $66baa */
            nib = (uint16_t)(nib + 0x0030u);        /* 0x066BA4 addi.w #$30, d2 */
        } else {
            nib = (uint16_t)(nib + 0x0037u);        /* 0x066BAA addi.w #$37, d2 */
        }
        a0 -= 1u;                                   /* 0x066BAE move.b d2, -(a0) */
        wr8(m, a0, (uint8_t)nib);
        a0 -= 1u;                                   /* 0x066BB0 move.b d3, -(a0) */
        wr8(m, a0, (uint8_t)d3w);
        d7 >>= 4;                                   /* 0x066BB2 lsr.l #$4, d7 */
    }

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x066BB6 movem.l (a7)+, d1-d3/d7/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x066BBA unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x066BBC rts */
    return 0;
}
