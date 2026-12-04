/* ROM 0x0EF3B2: diagonal wander step. Splits the low nibble of the global
 * direction byte A5-0x735A (0x400CA6) into two 2-bit indices (bfextu offset 30
 * = bits 1-0 into D1, offset 28 = bits 3-2 into D0), looks each up in the
 * 4-byte table at 0x0EF3AE ({00 FF 01 00} = 0, -1, +1, 0), scales by 8 unless
 * the flip flag A5-0x735C (0x400CA4) is set, and adds the results to the x/y
 * words +6/+0xA. Clears the state byte +0x1F.
 *
 *   0EF3B2  clr.b $1F(A0)
 *   0EF3B6  move.b A5-0x735A,D0
 *   0EF3BA  bfextu D0{30:2},D1 ; move.b 0EF3AE(PC,D1.W),D1 ; ext.w D1
 *   0EF3C4  bfextu D0{28:2},D0 ; move.b 0EF3AE(PC,D0.W),D0 ; ext.w D0
 *   0EF3CE  tst.b A5-0x735C ; bne ; asl.w #3,D0 ; asl.w #3,D1
 *   0EF3D8  add.w D0,$6(A0) ; add.w D1,$A(A0) ; rts */
#include "bb_auto.h"

int Bb_0EF3B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x735Au); /* 0x0EF3B6 */
    uint16_t dy = (uint16_t)(int16_t)(int8_t)rd8(m, 0x000EF3AEu + (d0 & 3u)); /* D1 from bits 1-0 */
    uint16_t dx = (uint16_t)(int16_t)(int8_t)rd8(m, 0x000EF3AEu + ((d0 >> 2) & 3u)); /* D0 from bits 3-2 */

    if (rd8(m, r->a[5] - 0x735Cu) == 0u) {              /* 0x0EF3CE tst.b/bne */
        dx = (uint16_t)(dx << 3);                       /* 0x0EF3D4 asl.w #3,d0 */
        dy = (uint16_t)(dy << 3);                       /* 0x0EF3D6 asl.w #3,d1 */
    }
    wr8(m, a0 + 0x1Fu, 0u);                             /* 0x0EF3B2 clr.b */
    wr16(m, a0 + 0x06u, (uint16_t)(rd16(m, a0 + 0x06u) + dx)); /* 0x0EF3D8 */
    wr16(m, a0 + 0x0Au, (uint16_t)(rd16(m, a0 + 0x0Au) + dy)); /* 0x0EF3DC */
    r->d[1] = dy;                                       /* bfextu cleared 31..16, ext.w 15..8 */
    r->d[0] = dx;
    r->a[7] += 4u;                                      /* 0x0EF3E0 rts */
    return 0;
}
