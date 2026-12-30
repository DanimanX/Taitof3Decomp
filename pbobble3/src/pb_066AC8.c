/* ROM 0x066AC8: draw horizontally-flipped (rows, cols) tilemap block from arg0 to arg1 (stride 0x80 bytes) with attribute arg2 (bit 6 toggled). */
#include "pb_auto.h"

int Pb_066AC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x066AC8 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 32u;
    uint32_t a0, a1;
    uint16_t d1_w, d2_w, d3_w, d5_w, d7_w;

    wr32(m, a6_frame, r->a[6]);

    r->a[7] = save_sp;                              /* 0x066ACC movem.l d1-d5/d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->d[5]);
    wr32(m, save_sp + 20u, r->d[7]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x066AD0 movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 12u);                   /* 0x066AD4 movea.l $c(a6), a1 */
    d3_w = rd16(m, a6_frame + 16u);                 /* 0x066AD8 move.w $10(a6), d3 */
    d2_w = rd16(m, a0);                             /* 0x066ADC move.w (a0)+, d2 */
    a0 += 2u;
    d7_w = rd16(m, a0);                             /* 0x066ADE move.w (a0)+, d7 */
    a0 += 2u;

    d5_w = d7_w;                                    /* 0x066AE0 move.w d7, d5 */
    d5_w = (uint16_t)(d5_w + d5_w);                 /* 0x066AE2 add.w d5, d5 */
    a1 = (uint32_t)((int32_t)a1 + (int16_t)d5_w);   /* 0x066AE4 adda.w d5, a1 */
    d5_w = (uint16_t)(d5_w + 0x0080u);              /* 0x066AE6 addi.w #$80, d5 */
    d3_w ^= 0x0040u;                                /* 0x066AEA bchg.b #$6, d3 */

    for (;;) {
        d2_w = (uint16_t)(d2_w - 1u);               /* 0x066AEE subq.w #$1, d2 */
        if ((int16_t)d2_w < 0) {                    /* 0x066AF0 blt.b $66b02 */
            break;
        }
        d1_w = d7_w;                                /* 0x066AF2 move.w d7, d1 */
        for (;;) {
            d1_w = (uint16_t)(d1_w - 1u);           /* 0x066AF4 subq.w #$1, d1 */
            if ((int16_t)d1_w < 0) {                /* 0x066AF6 blt.b $66afe */
                break;
            }
            a1 -= 1u;                               /* 0x066AF8 move.b (a0)+, -(a1) */
            wr8(m, a1, rd8(m, a0));
            a0 += 1u;
            a1 -= 1u;                               /* 0x066AFA move.b d3, -(a1) */
            wr8(m, a1, (uint8_t)d3_w);
        }
        a1 = (uint32_t)((int32_t)a1 + (int16_t)d5_w); /* 0x066AFE adda.w d5, a1 */
    }

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x066B02 movem.l (a7)+, d1-d5/d7/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->d[5] = rd32(m, save_sp + 16u);
    r->d[7] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x066B06 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x066B08 rts */
    return 0;
}
