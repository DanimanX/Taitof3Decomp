/* ROM 0x0A8172: store +/-8 (word) into A4+0x52 depending on the sign of the
 * word at A4+0xAC:
 *
 *   0A8172  move.w #$FFF8,D0
 *   0A8176  tst.w  $AC(A4)
 *   0A817A  beq.b  $A817E
 *   0A817C  neg.w  D0
 *   0A817E  move.w D0,$52(A4)
 *   0A8182  rts
 *
 * Only D0 (low word) and the word at A4+0x52 change. */
#include "ea_auto.h"

int Ea_0A8172(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t d0w;

    d0w = 0xFFF8u;                                 /* 0x0A8172 move.w #$FFF8,D0 */
    if (rd16(m, a4 + 0x00ACu) != 0u) {             /* 0x0A8176 tst.w $AC(A4) ; 0x0A817A beq */
        d0w = (uint16_t)(0u - d0w);                /* 0x0A817C neg.w D0 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr16(m, a4 + 0x0052u, d0w);                    /* 0x0A817E move.w D0,$52(A4) */

    r->a[7] = sp + 4u;                             /* 0x0A8182 rts pops the return address */
    return 0;
}
