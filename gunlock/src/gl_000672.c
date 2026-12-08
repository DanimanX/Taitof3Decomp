/* ROM 0x000672: expand one packed RGB555 word read from (A1)+ into a packed
 * 24-bit colour and store it at (A0)+.
 *
 *   000672  D0 = (A1)+ ; D1 = D0 ; D2 = D0
 *   000678  D0 &= 0x7c00 ; rol.w #8  -> byte offset 0..0x7c
 *   00067e  D1 = (D1 & 0x3e0) >> 5   (red 5 bits, 0..31)
 *   000684  D2 =  D2 & 0x1f          (blue 5 bits, 0..31)
 *   000688  D0 = (0x6a0,PC,D0.w)     long table, high byte of the result
 *   00068c  D0 += (0x720,PC,D1.w*4)  long table, middle byte
 *   000694  D0 += (0x7a0,PC,D2.w*4)  long table, low byte
 *   00069c  (A0)+ = D0 ; rts
 *
 * The three tables are 32 entries each and contiguous (0x6a0, 0x720, 0x7a0),
 * the same non-linear 0,0x2e,0x34,.. ramp shifted by 16/8/0 bits.  Only D0
 * (whole long), D1/D2 (low word), A0 and A1 change. */
#include "gl_auto.h"

int Gl_000672(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint16_t w = rd16(m, a1);                      /* 0x000672 move.w (a1)+,d0 */
    uint16_t d1 = (uint16_t)(w & 0x03E0u);         /* 0x000674/0x00067e */
    uint16_t d2 = (uint16_t)(w & 0x001Fu);         /* 0x000676/0x000684 */
    uint32_t idx0 = (uint32_t)((w & 0x7C00u) >> 8); /* 0x000678 andi + 0x00067c rol.w #8 */

    a1 += 2u;
    d1 = (uint16_t)(d1 >> 5);                      /* 0x000682 lsr.w #5,d1 */

    r->d[0] = rd32(m, 0x0006A0u + idx0)            /* 0x000688 move.l (0x6a0,pc,d0.w),d0 */
            + rd32(m, 0x000720u + (uint32_t)d1 * 4u)  /* 0x00068c add.l (0x720,pc,d1.w*4),d0 */
            + rd32(m, 0x0007A0u + (uint32_t)d2 * 4u); /* 0x000694 add.l (0x7a0,pc,d2.w*4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;

    wr32(m, a0, r->d[0]);                          /* 0x00069c move.l d0,(a0)+ */
    r->a[0] = a0 + 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x00069e rts */
    return 0;
}
