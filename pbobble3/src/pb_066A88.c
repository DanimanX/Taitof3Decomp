/* ROM 0x066A88: copy (rows+1)x(cols+1) word tile rect from 8(A6) into 0x80-byte-strided byte pairs (attr_byte, tile_low) at C(A6) with attr byte 10(A6). */
#include "pb_auto.h"

int Pb_066A88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x066A88 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 32u;              /* 0x066A8C movem.l d1-d5/d7/a0-a1, -(a7) */
    uint32_t a0, a1;
    uint32_t d0 = r->d[0];
    uint16_t d1w, d2w, d3w, d5w, d7w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->d[5]);
    wr32(m, save_sp + 20u, r->d[7]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x066A90 movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 12u);                   /* 0x066A94 movea.l $c(a6), a1 */
    d3w = rd16(m, a6_frame + 16u);                  /* 0x066A98 move.w $10(a6), d3 */

    d2w = rd16(m, a0);                              /* 0x066A9C move.w (a0)+, d2 */
    a0 += 2u;
    d7w = rd16(m, a0);                              /* 0x066A9E move.w (a0)+, d7 */
    a0 += 2u;

    d5w = (uint16_t)(0x0080u - (uint16_t)(d7w + d7w)); /* 0x066AA0..0x066AA6 move.w d7,d5 ; add.w d5,d5 ; neg.w d5 ; addi.w #$80,d5 */

    while (1) {                                     /* 0x066AAA bra.b $66abc */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x066ABC dbra d2, $66aac */
        if (d2w == 0xFFFFu) {
            break;
        }
        d1w = d7w;                                  /* 0x066AAC move.w d7, d1 */
        while (1) {                                 /* 0x066AAE bra.b $66ab6 */
            d1w = (uint16_t)(d1w - 1u);             /* 0x066AB6 dbra d1, $66ab0 */
            if (d1w == 0xFFFFu) {
                break;
            }
            wr8(m, a1, (uint8_t)d3w);               /* 0x066AB0 move.b d3, (a1)+ */
            a1 += 1u;
            d0 = set_word(d0, rd16(m, a0));         /* 0x066AB2 move.w (a0)+, d0 */
            a0 += 2u;
            wr8(m, a1, (uint8_t)d0);                /* 0x066AB4 move.b d0, (a1)+ */
            a1 += 1u;
        }
        a1 += (uint32_t)(int32_t)(int16_t)d5w;      /* 0x066ABA adda.w d5, a1 */
    }

    r->d[0] = d0;
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x066AC0 movem.l (a7)+, d1-d5/d7/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->d[5] = rd32(m, save_sp + 16u);
    r->d[7] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x066AC4 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x066AC6 rts */
    return 0;
}
