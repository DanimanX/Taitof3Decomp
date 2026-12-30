/* ROM 0x066B0A: clear rectangular 16-bit tilemap block at arg1 (stride 0x80 bytes) using (rows, cols) from *arg0. */
#include "pb_auto.h"

int Pb_066B0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                            /* 0x066B0A link.w a6, #$0 */
    uint32_t a0, a1;
    uint16_t d1_w, d2_w, d5_w, d7_w;

    wr32(m, a6_frame, r->a[6]);

    r->a[7] = a6_frame - 32u;                               /* 0x066B0E movem.l d1-d5/d7/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->d[5]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[0]);
    wr32(m, r->a[7] + 28u, r->a[1]);

    a0 = rd32(m, a6_frame + 8u);                            /* 0x066B12 movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 12u);                           /* 0x066B16 movea.l $c(a6), a1 */
    /* 0x066B1A moveq #$0, d3 */
    d2_w = rd16(m, a0);                                     /* 0x066B1C move.w (a0)+, d2 */
    a0 += 2u;
    d7_w = rd16(m, a0);                                     /* 0x066B1E move.w (a0)+, d7 */
    a0 += 2u;
    d5_w = d7_w;                                            /* 0x066B20 move.w d7, d5 */
    d5_w = (uint16_t)(d5_w + d5_w);                         /* 0x066B22 add.w d5, d5 */
    d5_w = (uint16_t)(-(int16_t)d5_w);                      /* 0x066B24 neg.w d5 */
    d5_w = (uint16_t)(d5_w + 0x0080u);                      /* 0x066B26 addi.w #$80, d5 */

    while (1) {                                             /* 0x066B2A bra.b $66b38 */
        d2_w = (uint16_t)(d2_w - 1u);                       /* 0x066B38 dbra d2, $66b2c */
        if (d2_w == 0xFFFFu) {
            break;
        }
        d1_w = d7_w;                                        /* 0x066B2C move.w d7, d1 */
        while (1) {                                         /* 0x066B2E bra.b $66b32 */
            d1_w = (uint16_t)(d1_w - 1u);                   /* 0x066B32 dbra d1, $66b30 */
            if (d1_w == 0xFFFFu) {
                break;
            }
            wr16(m, a1, 0u);                                /* 0x066B30 move.w d3, (a1)+ */
            a1 += 2u;
        }
        a1 = (uint32_t)((int32_t)a1 + (int16_t)d5_w);       /* 0x066B36 adda.w d5, a1 */
    }

    r->d[1] = rd32(m, r->a[7] + 0u);                        /* 0x066B3C movem.l (a7)+, d1-d5/d7/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->d[5] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[6] = rd32(m, a6_frame);                            /* 0x066B40 unlk a6 */
    r->a[7] = sp + 4u;                                      /* 0x066B42 rts */
    return 0;
}
