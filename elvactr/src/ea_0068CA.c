/* ROM 0x0068CA: third entry of the bit-blit geometry table at 0x68B0 (reached
 * from 0x006866 via `movea.l (a2,d4.w*4),a2 ; jsr (a2)` when the top two bits
 * of the flags longword are 1: a 4bpp XOR blit with a NEGATIVE column stride).
 * It does not touch memory: it returns the per-column step D2.w = -4 and the
 * per-row step D3.w = 0x100 in registers and rewinds A1 to the last column of
 * the first row, A1 + D1.w*4 - 4 (brief extension word 0x14FC: index D1.w,
 * SCALE = 4, signed byte displacement -4). */
#include "ea_auto.h"

int Ea_0068CA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->d[2] = set_word(r->d[2], 0xFFFCu);            /* 0x0068CA move.w #$FFFC,D2 */
    r->d[3] = set_word(r->d[3], 0x0100u);            /* 0x0068CE move.w #$0100,D3 */
    /* 0x0068D2 lea.l -$4(A1,D1.w*4),A1 : A1 + (int16)D1.w * 4 - 4 */
    r->a[1] = r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[1] * 4 - 4);

    r->a[7] += 4u;                                   /* 0x0068D6 rts */
    return 0;
}
