/* ROM 0x032F86: build a downward-growing command/parameter buffer at A0:
 * five (constant, *A4++) word records at 8-byte stride, then a tail record
 * (D5|0x800 word, D1 long, D4 word, *A4++ word). */
#include "gl_auto.h"

int Gl_032F86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint16_t w;

    a0 -= 8;                                   /* 0x032F86 subq.l #$8,a0   */
    wr16(m, a0, 0x7400u);                      /* 0x032F88 move.w #$7400,(a0) */

    a0 -= 8;                                   /* 0x032F8C subq.l #$8,a0   */
    a4 -= 2u; w = rd16(m, a4);                 /* 0x032F8E move.w -(a4),(a0) */
    wr16(m, a0, w);

    a0 -= 8;                                   /* 0x032F90 subq.l #$8,a0   */
    wr16(m, a0, 0xCC00u);                      /* 0x032F92 move.w #$CC00,(a0) */

    a0 -= 8;                                   /* 0x032F96 subq.l #$8,a0   */
    a4 -= 2u; w = rd16(m, a4);                 /* 0x032F98 move.w -(a4),(a0) */
    wr16(m, a0, w);

    a0 -= 8;                                   /* 0x032F9A subq.l #$8,a0   */
    wr16(m, a0, 0x7C00u);                      /* 0x032F9C move.w #$7C00,(a0) */

    a0 -= 8;                                   /* 0x032FA0 subq.l #$8,a0   */
    a4 -= 2u; w = rd16(m, a4);                 /* 0x032FA2 move.w -(a4),(a0) */
    wr16(m, a0, w);

    a0 -= 8;                                   /* 0x032FA4 subq.l #$8,a0   */
    wr16(m, a0, 0xCC00u);                      /* 0x032FA6 move.w #$CC00,(a0) */

    a0 -= 8;                                   /* 0x032FAA subq.l #$8,a0   */
    a4 -= 2u; w = rd16(m, a4);                 /* 0x032FAC move.w -(a4),(a0) */
    wr16(m, a0, w);

    a0 -= 8;                                   /* 0x032FAE subq.l #$8,a0   */
    wr16(m, a0, 0x7C00u);                      /* 0x032FB0 move.w #$7C00,(a0) */

    a0 -= 8;                                   /* 0x032FB4 subq.l #$8,a0   */
    a4 -= 2u; w = rd16(m, a4);                 /* 0x032FB6 move.w -(a4),(a0) */
    wr16(m, a0, w);

    a0 -= 8;                                   /* 0x032FB8 subq.l #$8,a0   */
    d5 |= 0x800u;                              /* 0x032FBA ori.w #$800,d5  */
    wr16(m, a0, (uint16_t)d5);                 /* 0x032FBE move.w d5,(a0)  */

    a0 -= 4u;                                  /* 0x032FC0 move.l d1,-(a0) */
    wr32(m, a0, d1);

    a0 -= 2u;                                  /* 0x032FC2 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)d4);

    a4 -= 2u; a0 -= 2u; w = rd16(m, a4);       /* 0x032FC4 move.w -(a4),-(a0) */
    wr16(m, a0, w);

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = sp + 4u;                         /* 0x032FC6 rts pops PC */
    return 0;
}
