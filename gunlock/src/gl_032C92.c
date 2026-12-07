/* ROM 0x032C92: build a 0x100-byte record downward from A0 - 31 eight-byte slots (16-bit tag, then a 16-bit value pulled from the descending table at A4), then push D1 (long), D4 (word) and one more A4 word, with D5 bit 11 set. */
#include "gl_auto.h"

int Gl_032C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];

    /* 0x032C92 subq.l #$8,A0 ; 0x032C94 move.w #$7400,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7400u);
    /* 0x032C98 subq.l #$8,A0 ; 0x032C9A move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032C9C subq.l #$8,A0 ; 0x032C9E move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032CA2 subq.l #$8,A0 ; 0x032CA4 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032CA6 subq.l #$8,A0 ; 0x032CA8 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032CAC subq.l #$8,A0 ; 0x032CAE move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032CB0 subq.l #$8,A0 ; 0x032CB2 move.w #$CC00,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032CB6 subq.l #$8,A0 ; 0x032CB8 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032CBA subq.l #$8,A0 ; 0x032CBC move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032CC0 subq.l #$8,A0 ; 0x032CC2 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032CC4 subq.l #$8,A0 ; 0x032CC6 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032CCA subq.l #$8,A0 ; 0x032CCC move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032CCE subq.l #$8,A0 ; 0x032CD0 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032CD4 subq.l #$8,A0 ; 0x032CD6 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032CD8 subq.l #$8,A0 ; 0x032CDA move.w #$CC00,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032CDE subq.l #$8,A0 ; 0x032CE0 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032CE2 subq.l #$8,A0 ; 0x032CE4 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032CE8 subq.l #$8,A0 ; 0x032CEA move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032CEC subq.l #$8,A0 ; 0x032CEE move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032CF2 subq.l #$8,A0 ; 0x032CF4 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032CF6 subq.l #$8,A0 ; 0x032CF8 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032CFC subq.l #$8,A0 ; 0x032CFE move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032D00 subq.l #$8,A0 ; 0x032D02 move.w #$CC00,(A0) */
    a0 -= 8u; wr16(m, a0, 0xCC00u);
    /* 0x032D06 subq.l #$8,A0 ; 0x032D08 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032D0A subq.l #$8,A0 ; 0x032D0C move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032D10 subq.l #$8,A0 ; 0x032D12 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032D14 subq.l #$8,A0 ; 0x032D16 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032D1A subq.l #$8,A0 ; 0x032D1C move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));
    /* 0x032D1E subq.l #$8,A0 ; 0x032D20 move.w #$7C00,(A0) */
    a0 -= 8u; wr16(m, a0, 0x7C00u);
    /* 0x032D24 subq.l #$8,A0 ; 0x032D26 move.w -(A4),(A0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032D28 subq.l #$8,A0 ; 0x032D2A ori.w #$800,D5 ; 0x032D2E move.w D5,(A0) */
    a0 -= 8u;
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x0800u);
    wr16(m, a0, (uint16_t)d5);

    /* 0x032D30 move.l D1,-(A0) */
    a0 -= 4u; wr32(m, a0, d1);
    /* 0x032D32 move.w D4,-(A0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);
    /* 0x032D34 move.w -(A4),-(A0) */
    a4 -= 2u; a0 -= 2u; wr16(m, a0, rd16(m, a4));

    /* 0x032D36 rts */
    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = sp + 4u;
    return 0;
}
