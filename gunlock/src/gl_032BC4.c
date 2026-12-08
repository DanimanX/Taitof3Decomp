/* ROM 0x032BC4: build a VDP-sprite-list block downward from A0 (40 eight-byte
 * slots: 19 alternating "attribute word / word popped off A4" pairs, then D5
 * with bit 11 set, D1 long, D4 word and a last word from A4). */
#include "gl_auto.h"

int Gl_032BC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];

    /* 0x032BC4 subq.l #$8,A0 ; 0x032BC6 move.w #$7400,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7400u);
    /* 0x032BCA subq.l #$8,A0 ; 0x032BCC move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032BCE subq.l #$8,A0 ; 0x032BD0 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032BD4 subq.l #$8,A0 ; 0x032BD6 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032BD8 subq.l #$8,A0 ; 0x032BDA move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032BDE subq.l #$8,A0 ; 0x032BE0 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032BE2 subq.l #$8,A0 ; 0x032BE4 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032BE8 subq.l #$8,A0 ; 0x032BEA move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032BEC subq.l #$8,A0 ; 0x032BEE move.w #$CC00,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032BF2 subq.l #$8,A0 ; 0x032BF4 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032BF6 subq.l #$8,A0 ; 0x032BF8 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032BFC subq.l #$8,A0 ; 0x032BFE move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C00 subq.l #$8,A0 ; 0x032C02 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C06 subq.l #$8,A0 ; 0x032C08 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C0A subq.l #$8,A0 ; 0x032C0C move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C10 subq.l #$8,A0 ; 0x032C12 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C14 subq.l #$8,A0 ; 0x032C16 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C1A subq.l #$8,A0 ; 0x032C1C move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C1E subq.l #$8,A0 ; 0x032C20 move.w #$CC00,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032C24 subq.l #$8,A0 ; 0x032C26 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C28 subq.l #$8,A0 ; 0x032C2A move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C2E subq.l #$8,A0 ; 0x032C30 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C32 subq.l #$8,A0 ; 0x032C34 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C38 subq.l #$8,A0 ; 0x032C3A move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C3C subq.l #$8,A0 ; 0x032C3E move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C42 subq.l #$8,A0 ; 0x032C44 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C46 subq.l #$8,A0 ; 0x032C48 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C4C subq.l #$8,A0 ; 0x032C4E move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C50 subq.l #$8,A0 ; 0x032C52 move.w #$CC00,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032C56 subq.l #$8,A0 ; 0x032C58 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C5A subq.l #$8,A0 ; 0x032C5C move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C60 subq.l #$8,A0 ; 0x032C62 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C64 subq.l #$8,A0 ; 0x032C66 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C6A subq.l #$8,A0 ; 0x032C6C move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C6E subq.l #$8,A0 ; 0x032C70 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C74 subq.l #$8,A0 ; 0x032C76 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C78 subq.l #$8,A0 ; 0x032C7A move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032C7E subq.l #$8,A0 ; 0x032C80 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C82 subq.l #$8,A0 ; 0x032C84 ori.w #$800,D5 ; 0x032C88 move.w D5,(A0) */
    a0 -= 8u;
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x0800u);
    wr16(m, a0, (uint16_t)d5);

    /* 0x032C8A move.l D1,-(A0) */
    a0 -= 4u; wr32(m, a0, d1);
    /* 0x032C8C move.w D4,-(A0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);
    /* 0x032C8E move.w -(A4),-(A0) */
    a4 -= 2u; a0 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032C90 rts */
    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = sp + 4u;
    return 0;
}
