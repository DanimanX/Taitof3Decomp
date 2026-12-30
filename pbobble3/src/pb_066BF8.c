/* ROM 0x066BF8: format 32-bit unsigned integer into zero-padded ASCII tile words at dst with palette attr. */
#include "pb_auto.h"

int Pb_066BF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 24u;
    uint32_t d3, d4, d5, a0, d0;
    uint16_t d1_w, d2_w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x066BF8 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x066BFC movem.l d1-d5/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->d[5]);
    wr32(m, save_sp + 20u, r->a[0]);

    d3 = rd32(m, a6_frame + 0x08u);                 /* 0x066C00 move.l $8(a6), d3 */
    d1_w = rd16(m, a6_frame + 0x0Cu);               /* 0x066C04 move.w $c(a6), d1 */
    a0 = rd32(m, a6_frame + 0x0Eu);                 /* 0x066C08 movea.l $e(a6), a0 */
    d2_w = rd16(m, a6_frame + 0x12u);               /* 0x066C0C move.w $12(a6), d2 */
    d2_w = (uint16_t)(((d2_w & 0x003Fu) << 1) << 8);/* 0x066C10..0x066C16 */

    d0 = set_word(r->d[0], (uint16_t)(d1_w << 1));  /* 0x066C18..0x066C1A */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x066C1C adda.w d0, a0 */
    d1_w = (uint16_t)(d1_w - 1u);                   /* 0x066C1E subq.w #$1, d1 */
    d0 = a0;                                        /* 0x066C20 move.l a0, d0 */

    d4 = d3 & 0xFFFFu;                              /* 0x066C22..0x066C24 moveq #$0, d4 ; move.w d3, d4 */
    d3 >>= 16;                                      /* 0x066C26..0x066C28 clr.w d3 ; swap d3 */

    do {                                            /* 0x066C2A..0x066C66 */
        uint8_t ch;
        if ((uint16_t)d3 == 0u && (uint16_t)d4 == 0u) { /* 0x066C2A..0x066C32 */
            if (a0 == d0) {                         /* 0x066C36..0x066C38 cmpa.l d0, a0 ; beq */
                ch = (uint8_t)((uint8_t)d2_w + 0x30u); /* 0x066C60 addi.b #$30, d2 */
            } else {
                ch = 0x30u;                         /* 0x066C3C move.b #$30, d2 */
            }
        } else {
            uint32_t q3 = d3 / 10u;                 /* 0x066C44 divu.w #$a, d3 */
            uint32_t r3 = d3 % 10u;
            uint32_t q4, r4;

            d3 = (r3 << 16) | q3;
            d5 = d3 & 0xFFFF0000u;                  /* 0x066C48..0x066C4A */
            d4 += d5;                               /* 0x066C4C add.l d5, d4 */
            d3 = q3;                                /* 0x066C4E..0x066C52 */

            q4 = d4 / 10u;                          /* 0x066C54 divu.w #$a, d4 */
            r4 = d4 % 10u;
            d4 = (q4 << 16) | r4;                   /* 0x066C58 swap d4 */
            ch = (uint8_t)((uint8_t)d4 + 0x30u);    /* 0x066C5A, 0x066C60 */
            d4 = q4;                                /* 0x066C5C..0x066C5E */
        }
        d2_w = (uint16_t)((d2_w & 0xFF00u) | ch);
        a0 -= 2u;                                   /* 0x066C64 move.w d2, -(a0) */
        wr16(m, a0, d2_w);
    } while (d1_w-- != 0u);                         /* 0x066C66 dbra d1, $66c2a */

    r->d[0] = d0;
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x066C6A movem.l (a7)+, d1-d5/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->d[5] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x066C6E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x066C70 rts */
    return 0;
}
