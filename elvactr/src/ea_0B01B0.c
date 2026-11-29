/* ROM 0x0B01B0: select the signed step +/-9 from the flag word at A4+0xAC
 * (0 -> -9, non-zero -> +9) into D0 and store its low word at A4+0x52, then
 * falls through the shared tail at 0x0B016C:
 *
 *   0B01B0  move.w #$FFF7,D0
 *   0B01B4  tst.w  $AC(A4)
 *   0B01B8  beq.b  0B016C
 *   0B01BA  neg.w  D0
 *   0B01BC  bra.b  0B016C
 *   0B016C  move.w D0,$52(A4)
 *   0B0170  rts
 *
 * Only D0 (low word) and the word at A4+0x52 change; every other register,
 * including the untouched high word of D0, is left as it was. */
#include "ea_auto.h"

int Ea_0B01B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = 0xFFF7u;                        /* 0x0B01B0 move.w #$FFF7,D0 */

    if (rd16(m, a4 + 0x00ACu) != 0u) {             /* 0x0B01B4..0x0B01B8 */
        d0w = (uint16_t)(0u - d0w);                /* 0x0B01BA neg.w D0 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;

    wr16(m, a4 + 0x0052u, d0w);                    /* 0x0B016C move.w D0,$52(A4) */
    r->a[7] += 4u;                                 /* 0x0B0170 rts pops the PC */
    return 0;
}
