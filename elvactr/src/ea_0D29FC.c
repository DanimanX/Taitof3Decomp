/* ROM 0x0D29FC: copy 256 longwords (1 KiB) from ROM 0x0D25D8 into the gfx
 * RAM block at 0x61F000:
 *
 *   0D29FC  lea.l $61F000.l,a0
 *   0D2A02  lea.l $D25D8(pc),a1       ; e.g. 0D2A04 + (-0x42C)
 *   0D2A06  move.w #$FF,d0
 *   0D2A08  move.l (a1)+,(a0)+
 *   0D2A0C  dbra d0,$D2A08            ; 256 iterations
 *   0D2A10  rts
 *
 * A0/A1 walk the two blocks; D0.w ends at 0xFFFF (its high word is untouched);
 * nothing else changes. */
#include "ea_auto.h"

int Ea_0D29FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061F000u, a1 = 0x000D25D8u;   /* 0x0D29FC, 0x0D2A02 */
    uint16_t d0 = 0x00FFu;                          /* 0x0D2A06 */

    do {
        wr32(m, a0, rd32(m, a1));                   /* 0x0D2A08 move.l (a1)+,(a0)+ */
        a0 += 4u;
        a1 += 4u;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0D2A0C dbra d0 */
    } while (d0 != 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* rts */
    return 0;
}
