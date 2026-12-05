/* ROM 0x09DBFC: draw the two "stage start" text sprites. Sets up two 0x20-byte
 * sprite records at A5-0x6BB8 (0x401448): visible (0x80), zero, tile 0x3D8 /
 * 0x3D9, x 0x5C / 0x94, y 0x74, the attribute byte copied from A5+0x23D5 into
 * +0xE and a cleared +0x12, then queues them and calls the text printer helper
 * 0x01B4C2 with the string at 0x09DDB6.
 * The capture is taken at 0x09DC72 (the jsr 0x01C87E, which yields a frame),
 * so the translation stops there. */
#include "bb_auto.h"

int Bb_09DBFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = a5 - 0x6BB8u;
    uint8_t attr = rd8(m, a5 + 0x23D5u);

    r->a[7] += 10u;                                /* 0x09DBFC adda.w #$a,a7 */

    r->a[6] = a6;                                  /* 0x09DC00 lea -$6bb8(a5),a6 */
    wr8(m, a6, 0x80u);                             /* 0x09DC08 move.b #$80,(a6) */
    wr16(m, a6 + 0x10u, 0u);                       /* 0x09DC0C */
    wr16(m, a6 + 0x06u, 0x005Cu);                  /* 0x09DC12 */
    wr16(m, a6 + 0x0Au, 0x0074u);                  /* 0x09DC18 */
    wr16(m, a6 + 0x04u, 0x03D8u);                  /* 0x09DC1E */
    wr8(m, a6 + 0x0Eu, attr);                      /* 0x09DC24 move.b $23d5(a5),$e(a6) */
    wr16(m, a6 + 0x12u, 0u);                       /* 0x09DC2E */

    a6 += 0x20u;                                   /* 0x09DC34 adda.w #$20,a6 */
    r->a[6] = a6;
    wr8(m, a6, 0x80u);                             /* 0x09DC38 */
    wr16(m, a6 + 0x10u, 0u);                       /* 0x09DC3C */
    wr16(m, a6 + 0x06u, 0x0094u);                  /* 0x09DC42 */
    wr16(m, a6 + 0x0Au, 0x0074u);                  /* 0x09DC48 */
    wr16(m, a6 + 0x04u, 0x03D9u);                  /* 0x09DC4E */
    wr8(m, a6 + 0x0Eu, attr);                      /* 0x09DC54 */
    wr16(m, a6 + 0x12u, 0u);                       /* 0x09DC5E */

    r->a[7] -= 4u;                                 /* 0x09DC64 pea $9ddb6(pc) */
    wr32(m, r->a[7], 0x0009DDB6u);
    push_long(m, r, 0x0009DC6Eu);                  /* 0x09DC68 jsr 0x01B4C2 */
    /* 0x01B4C2's own movem.l d0/a0,-(a7) frame lands above this routine's
     * entry SP, so it is part of the compared state: Bb_01B4C2 only moves SP
     * and does not store the two registers, write them here. */
    wr32(m, r->a[7] - 8u, r->d[0]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    if (Bb_01B4C2(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x09DC6E adda.w #$4,a7 */
    return 0;                                      /* stop at 0x09DC72 (captured exit) */
}
