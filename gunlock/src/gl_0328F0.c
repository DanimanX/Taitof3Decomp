/* ROM 0x0328F0: emit a fixed 400-byte command block downwards from A0: 24
 * (immediate word, word pulled from the A4 table) pairs, then D5|0x800, D1,
 * D4 and one last table word; only A0, A4 and D5 change. */
#include "gl_auto.h"

/* 0x0328F2..0x0329D8: the 24 immediate words of the block; every one of them is
 * followed by a "move.w -(A4),(A0)" that pulls the next word from the table A4
 * points at (A4 walks down 2 bytes at a time, 24 words + the final one). */
static const uint16_t kWords[24] = {
    0x7400,   /* 0x0328F2 */
    0x7C00,   /* 0x0328FC */
    0x7C00,   /* 0x032906 */
    0x7C00,   /* 0x032910 */
    0xCC00,   /* 0x03291A */
    0x7C00,   /* 0x032924 */
    0x7C00,   /* 0x03292E */
    0x7C00,   /* 0x032938 */
    0x7C00,   /* 0x032942 */
    0xCC00,   /* 0x03294C */
    0x7C00,   /* 0x032956 */
    0x7C00,   /* 0x032960 */
    0x7C00,   /* 0x03296A */
    0x7C00,   /* 0x032974 */
    0xCC00,   /* 0x03297E */
    0x7C00,   /* 0x032988 */
    0x7C00,   /* 0x032992 */
    0x7C00,   /* 0x03299C */
    0x7C00,   /* 0x0329A6 */
    0xCC00,   /* 0x0329B0 */
    0x7C00,   /* 0x0329BA */
    0x7C00,   /* 0x0329C4 */
    0x7C00,   /* 0x0329CE */
    0x7C00    /* 0x0329D8 */
};

int Gl_0328F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t i;

    /* 0x0328F0..0x0329DE: 24 x { subq.l #$8,A0 ; move.w #imm,(A0) ;
     *                        subq.l #$8,A0 ; move.w -(A4),(A0) }            */
    for (i = 0; i < 24u; ++i) {
        a0 -= 8u;                                   /* subq.l #$8,A0        */
        wr16(m, a0, kWords[i]);                     /* move.w #imm,(A0)     */
        a0 -= 8u;                                   /* subq.l #$8,A0        */
        a4 -= 2u;                                   /* move.w -(A4),(A0)    */
        wr16(m, a0, rd16(m, a4));
    }

    a0 -= 8u;                                       /* 0x0329E0 subq.l #$8,A0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |             /* 0x0329E2 ori.w #$800,D5 */
              (uint16_t)(r->d[5] | 0x0800u);
    wr16(m, a0, (uint16_t)r->d[5]);                 /* 0x0329E6 move.w D5,(A0) */

    a0 -= 4u;                                       /* 0x0329E8 move.l D1,-(A0) */
    wr32(m, a0, r->d[1]);

    a0 -= 2u;                                       /* 0x0329EA move.w D4,-(A0) */
    wr16(m, a0, (uint16_t)r->d[4]);

    a4 -= 2u;                                       /* 0x0329EC move.w -(A4),-(A0) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;                                   /* 0x603560 - 0x190 */
    r->a[4] = a4;                                   /* 0x000C93A4 - 0x32  */
    r->a[7] = sp + 4u;                              /* 0x0329EE rts pops the caller's PC */
    return 0;
}
