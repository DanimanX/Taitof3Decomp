/* ROM 0x032D38: build a downward-growing list of 8-byte-stride cells off A0 --
 * 22 alternating cells (an 11-entry tag word 0x7400/0x7C00/0xCC00 and a word
 * pulled from the table A4 points at, A4 pre-decrementing) followed by a final
 * cell that stores D5 with bit 11 forced on plus a 10-byte tail (table word,
 * D4 word, D1 long).  Only A0 (-0xC0), A4 (-0x18) and D5 (|0x800 in the low
 * word) change; SP is never touched, the rts just pops the caller's PC.
 *
 *   032D38  subq.l #$8,A0 ; move.w #$7400,(A0)
 *   032D3E  subq.l #$8,A0 ; move.w -(A4),(A0)
 *   ...     (11 tags / 11 table words, 23 subq.l #$8,A0 in total)
 *   032DA6  subq.l #$8,A0 ; ori.w #$800,D5 ; move.w D5,(A0)
 *   032DAE  move.l D1,-(A0) ; move.w D4,-(A0) ; move.w -(A4),-(A0)
 *   032DB4  rts
 */
#include "gl_auto.h"

int Gl_032D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint16_t w;

    a0 -= 8u;                                        /* 0x032D38 subq.l #$8,A0 */
    wr16(m, a0, 0x7400u);                            /* 0x032D3A move.w #$7400,(A0) */

    a0 -= 8u;                                        /* 0x032D3E subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D40 move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D42 subq.l #$8,A0 */
    wr16(m, a0, 0x7C00u);                            /* 0x032D44 move.w #$7C00,(A0) */

    a0 -= 8u;                                        /* 0x032D48 subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D4A move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D4C subq.l #$8,A0 */
    wr16(m, a0, 0xCC00u);                            /* 0x032D4E move.w #$CC00,(A0) */

    a0 -= 8u;                                        /* 0x032D52 subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D54 move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D56 subq.l #$8,A0 */
    wr16(m, a0, 0x7C00u);                            /* 0x032D58 move.w #$7C00,(A0) */

    a0 -= 8u;                                        /* 0x032D5C subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D5E move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D60 subq.l #$8,A0 */
    wr16(m, a0, 0x7C00u);                            /* 0x032D62 move.w #$7C00,(A0) */

    a0 -= 8u;                                        /* 0x032D66 subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D68 move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D6A subq.l #$8,A0 */
    wr16(m, a0, 0xCC00u);                            /* 0x032D6C move.w #$CC00,(A0) */

    a0 -= 8u;                                        /* 0x032D70 subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D72 move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D74 subq.l #$8,A0 */
    wr16(m, a0, 0x7C00u);                            /* 0x032D76 move.w #$7C00,(A0) */

    a0 -= 8u;                                        /* 0x032D7A subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D7C move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D7E subq.l #$8,A0 */
    wr16(m, a0, 0x7C00u);                            /* 0x032D80 move.w #$7C00,(A0) */

    a0 -= 8u;                                        /* 0x032D84 subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D86 move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D88 subq.l #$8,A0 */
    wr16(m, a0, 0xCC00u);                            /* 0x032D8A move.w #$CC00,(A0) */

    a0 -= 8u;                                        /* 0x032D8E subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D90 move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D92 subq.l #$8,A0 */
    wr16(m, a0, 0x7C00u);                            /* 0x032D94 move.w #$7C00,(A0) */

    a0 -= 8u;                                        /* 0x032D98 subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032D9A move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032D9C subq.l #$8,A0 */
    wr16(m, a0, 0x7C00u);                            /* 0x032D9E move.w #$7C00,(A0) */

    a0 -= 8u;                                        /* 0x032DA2 subq.l #$8,A0 */
    a4 -= 2u; wr16(m, a0, rd16(m, a4));              /* 0x032DA4 move.w -(A4),(A0) */

    a0 -= 8u;                                        /* 0x032DA6 subq.l #$8,A0 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x0800u);
                                                     /* 0x032DA8 ori.w #$800,D5 */
    wr16(m, a0, (uint16_t)d5);                       /* 0x032DAC move.w D5,(A0) */

    a0 -= 4u; wr32(m, a0, d1);                       /* 0x032DAE move.l D1,-(A0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d4);             /* 0x032DB0 move.w D4,-(A0) */
    a4 -= 2u; w = rd16(m, a4);                       /* 0x032DB2 move.w -(A4),-(A0) */
    a0 -= 2u; wr16(m, a0, w);                        /* 0x032DB2 (destination EA) */

    r->a[0] = a0;                                    /* 0x032DB4 rts: A0 = entry-0xC0 */
    r->a[4] = a4;                                    /* A4 = entry-0x18 (12 words read) */
    r->d[5] = d5;                                    /* D5 low word bit 11 set */
    r->a[7] = sp + 4u;                               /* the rts pops the caller's PC */
    return 0;
}
