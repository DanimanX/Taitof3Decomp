/* ROM 0x032E0C: build a downward-growing command/display list through A0, emitting fixed 16-bit command words (0x7400/0x7c00/0xcc00) interleaved with 16-bit values consumed from the A4 table, then append a D5 flag word, a D1 long, a D4 word and a final A4 word. */
#include "gl_auto.h"

int Gl_032E0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];

    a0 -= 8u; wr16(m, a0, 0x7400u);                 /* 0x032E0C subq #8,a0 ; 0x032E0E move.w #$7400,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E12 subq #8,a0 ; 0x032E14 move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E16 subq #8,a0 ; 0x032E18 move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E1C subq #8,a0 ; 0x032E1E move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E20 subq #8,a0 ; 0x032E22 move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E26 subq #8,a0 ; 0x032E28 move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E2A subq #8,a0 ; 0x032E2C move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E30 subq #8,a0 ; 0x032E32 move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0xcc00u);                 /* 0x032E34 subq #8,a0 ; 0x032E36 move.w #$cc00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E3A subq #8,a0 ; 0x032E3C move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E3E subq #8,a0 ; 0x032E40 move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E44 subq #8,a0 ; 0x032E46 move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E48 subq #8,a0 ; 0x032E4A move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E4E subq #8,a0 ; 0x032E50 move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E52 subq #8,a0 ; 0x032E54 move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E58 subq #8,a0 ; 0x032E5A move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E5C subq #8,a0 ; 0x032E5E move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E62 subq #8,a0 ; 0x032E64 move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0xcc00u);                 /* 0x032E66 subq #8,a0 ; 0x032E68 move.w #$cc00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E6C subq #8,a0 ; 0x032E6E move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E70 subq #8,a0 ; 0x032E72 move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E76 subq #8,a0 ; 0x032E78 move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E7A subq #8,a0 ; 0x032E7C move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E80 subq #8,a0 ; 0x032E82 move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E84 subq #8,a0 ; 0x032E86 move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E8A subq #8,a0 ; 0x032E8C move.w -(a4),(a0) */
    a0 -= 8u; wr16(m, a0, 0x7c00u);                 /* 0x032E8E subq #8,a0 ; 0x032E90 move.w #$7c00,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032E94 subq #8,a0 ; 0x032E96 move.w -(a4),(a0) */
    a0 -= 8u;                                       /* 0x032E98 subq #8,a0 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 | 0x0800u); /* 0x032E9A ori.w #$800,d5 (low word only) */
    wr16(m, a0, (uint16_t)d5);                      /* 0x032E9E move.w d5,(a0) */
    a0 -= 4u; wr32(m, a0, d1);                      /* 0x032EA0 move.l d1,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);            /* 0x032EA2 move.w d4,-(a0) */
    a4 -= 2u; a0 -= 2u; wr16(m, a0, rd16(m, a4));   /* 0x032EA4 move.w -(a4),-(a0) */

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
