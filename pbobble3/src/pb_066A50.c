/* ROM 0x066A50: clear a (rows, cols) rectangle of longs in a 64-long-wide plane at A1 using dimensions at A0. */
#include "pb_auto.h"

int Pb_066A50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x066A50 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 36u;
    uint32_t a0, a1;
    uint16_t d1w, d2w, d5w, d7w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x066A54 movem.l d1-d7/a0-a1, -(a7) */
    for (int i = 0; i < 7; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->d[i + 1]);
    }
    wr32(m, save_sp + 28u, r->a[0]);
    wr32(m, save_sp + 32u, r->a[1]);

    a0 = rd32(m, a6_frame + 8u);                        /* 0x066A58 movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 12u);                       /* 0x066A5C movea.l $c(a6), a1 */
    d2w = rd16(m, a0);                                  /* 0x066A60 move.w (a0)+, d2 */
    a0 += 2u;
    d7w = rd16(m, a0);                                  /* 0x066A62 move.w (a0)+, d7 */
    a0 += 2u;

    d5w = d7w;                                          /* 0x066A64 move.w d7, d5 */
    d5w = (uint16_t)(d5w << 2);                         /* 0x066A66 lsl.w #2, d5 */
    d5w = (uint16_t)(0u - d5w);                         /* 0x066A68 neg.w d5 */
    d5w = (uint16_t)(d5w + 0x0100u);                    /* 0x066A6A addi.w #$100, d5 */

    for (;;) {
        d2w = (uint16_t)(d2w - 1u);                     /* 0x066A6E subq.w #1, d2 */
        if ((int16_t)d2w < 0) {                         /* 0x066A70 blt.b $66a80 */
            break;
        }
        d1w = d7w;                                      /* 0x066A72 move.w d7, d1 */
        for (;;) {
            d1w = (uint16_t)(d1w - 1u);                 /* 0x066A74 subq.w #1, d1 */
            if ((int16_t)d1w < 0) {                     /* 0x066A76 blt.b $66a7c */
                break;
            }
            wr32(m, a1, 0u);                            /* 0x066A78 clr.l (a1)+ */
            a1 += 4u;
        }
        a1 += (uint32_t)(int32_t)(int16_t)d5w;          /* 0x066A7C adda.w d5, a1 */
    }

    for (int i = 0; i < 7; i++) {                       /* 0x066A80 movem.l (a7)+, d1-d7/a0-a1 */
        r->d[i + 1] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[1] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x066A84 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x066A86 rts */
    return 0;
}
