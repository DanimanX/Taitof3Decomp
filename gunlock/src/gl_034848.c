/* ROM 0x034848: build a display-list / command buffer by writing 32 pairs of
 * (constant, table-word) at A0-8 intervals, then append a final 8-byte entry
 * from D1/D4/D5 and the last A4 word. */
#include "gl_auto.h"

int Gl_034848(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];

    /* 0x034848: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x03484A: move.w #$7700, (a0) */
    wr16(m, a0, 0x7700);

    /* 0x03484E: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034850: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x034852: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034854: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034858: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x03485A: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x03485C: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x03485E: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034862: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034864: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x034866: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034868: move.w #$cf00, (a0) */
    wr16(m, a0, 0xCF00);

    /* 0x03486C: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x03486E: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x034870: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034872: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034876: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034878: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x03487A: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x03487C: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034880: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034882: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x034884: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034886: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x03488A: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x03488C: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x03488E: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034890: move.w #$cf00, (a0) */
    wr16(m, a0, 0xCF00);

    /* 0x034894: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034896: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x034898: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x03489A: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x03489E: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348A0: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348A2: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348A4: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x0348A8: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348AA: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348AC: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348AE: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x0348B2: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348B4: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348B6: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348B8: move.w #$cf00, (a0) */
    wr16(m, a0, 0xCF00);

    /* 0x0348BC: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348BE: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348C0: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348C2: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x0348C6: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348C8: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348CA: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348CC: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x0348D0: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348D2: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348D4: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348D6: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x0348DA: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348DC: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348DE: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348E0: move.w #$cf00, (a0) */
    wr16(m, a0, 0xCF00);

    /* 0x0348E4: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348E6: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348E8: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348EA: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x0348EE: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348F0: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348F2: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348F4: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x0348F8: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348FA: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x0348FC: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x0348FE: move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034902: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034904: move.w (a4)+, (a0) */
    wr16(m, a0, rd16(m, a4)); a4 += 2;

    /* 0x034906: subq.l #$8, a0 */
    a0 -= 8;
    /* 0x034908: ori.w #$b00, d5 */
    d5 |= 0x0B00;
    /* 0x03490C: move.w d5, (a0) */
    wr16(m, a0, (uint16_t)d5);

    /* 0x03490E: move.l d1, -(a0) */
    a0 -= 4;
    wr32(m, a0, d1);

    /* 0x034910: move.w d4, -(a0) */
    a0 -= 2;
    wr16(m, a0, (uint16_t)d4);

    /* 0x034912: move.w (a4), -(a0) */
    a0 -= 2;
    wr16(m, a0, rd16(m, a4));

    /* 0x034914: rts */
    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
