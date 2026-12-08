/* ROM 0x032EA8: build a VDP-sprite-list block downward from A0 (24 eight-byte
 * slots: 11 alternating "attribute word / word popped off A4" pairs, then D5
 * with bit 11 set, D1 long, D4 word and a last word from A4). */
#include "gl_auto.h"

int Gl_032EA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];

    /* 0x032EA8 subq.l #$8,A0 ; 0x032EAA move.w #$7400,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7400u);
    /* 0x032EAE subq.l #$8,A0 ; 0x032EB0 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032EB2 subq.l #$8,A0 ; 0x032EB4 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032EB8 subq.l #$8,A0 ; 0x032EBA move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032EBC subq.l #$8,A0 ; 0x032EBE move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032EC2 subq.l #$8,A0 ; 0x032EC4 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032EC6 subq.l #$8,A0 ; 0x032EC8 move.w #$CC00,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032ECC subq.l #$8,A0 ; 0x032ECE move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032ED0 subq.l #$8,A0 ; 0x032ED2 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032ED6 subq.l #$8,A0 ; 0x032ED8 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032EDA subq.l #$8,A0 ; 0x032EDC move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032EE0 subq.l #$8,A0 ; 0x032EE2 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032EE4 subq.l #$8,A0 ; 0x032EE6 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032EEA subq.l #$8,A0 ; 0x032EEC move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032EEE subq.l #$8,A0 ; 0x032EF0 move.w #$CC00,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032EF4 subq.l #$8,A0 ; 0x032EF6 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032EF8 subq.l #$8,A0 ; 0x032EFA move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032EFE subq.l #$8,A0 ; 0x032F00 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032F02 subq.l #$8,A0 ; 0x032F04 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032F08 subq.l #$8,A0 ; 0x032F0A move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032F0C subq.l #$8,A0 ; 0x032F0E move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032F12 subq.l #$8,A0 ; 0x032F14 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032F16 subq.l #$8,A0 ; 0x032F18 ori.w #$800,D5 ; 0x032F1C move.w D5,(A0) */
    a0 -= 8u;
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x0800u);
    wr16(m, a0, (uint16_t)d5);

    /* 0x032F1E move.l D1,-(A0) */
    a0 -= 4u; wr32(m, a0, d1);
    /* 0x032F20 move.w D4,-(A0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);
    /* 0x032F22 move.w -(A4),-(A0) */
    a4 -= 2u; a0 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032F24 rts */
    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = sp + 4u;
    return 0;
}
