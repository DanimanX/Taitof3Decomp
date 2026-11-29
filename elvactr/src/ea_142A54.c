/* ROM 0x142A54: animation state 0 of a sprite-frame record - if the signed
 * word at (A0) is negative, switch the record to state 1 by storing 1 into
 * A1+0x8:
 *
 *   142A54  tst.w (a0)          ; sign test of the block's first word
 *   142A56  bpl.b $142A60       ; non-negative -> leave the record alone
 *   142A5A  move.w #$1,$8(a1)   ; -> state 1 (0x142A62), the frame timer
 *   142A60  rts
 *
 * No other register or memory byte changes. */
#include "ea_auto.h"

int Ea_142A54(const f3mem_t *m, f3regs_t *r)
{
    int16_t v = (int16_t)rd16(m, r->a[0]);          /* 0x142A54 tst.w (a0) */

    if (v < 0)                                      /* 0x142A56 bpl.b */
        wr16(m, r->a[1] + 0x0008u, 1u);             /* 0x142A5A move.w #$1,$8(a1) */
    r->a[7] += 4u;                                  /* 0x142A60 rts */
    return 0;
}
