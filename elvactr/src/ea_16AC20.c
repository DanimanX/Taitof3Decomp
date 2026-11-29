/* ROM 0x16AC20: object-callback stub — if the word at A4+0x5C equals 2,
 * re-arm the callback pointer at A4+0x1C with 0x16AC7A (a bare `rts` thunk);
 * either way fall through and return.
 *
 *   16AC20  cmpi.w  #$2, $5c(A4)
 *   16AC26  bne.b   $16AC30
 *   16AC28  move.l  #$16AC7A, $1c(A4)
 *   16AC30  rts
 *
 * No register is modified except A7 (the rts pops the caller's PC). */
#include "ea_auto.h"

int Ea_16AC20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    if (rd16(m, a4 + 0x5Cu) == 2u) {              /* 0x16AC20 cmpi.w #$2,$5c(A4) ; 0x16AC26 bne */
        wr32(m, a4 + 0x1Cu, 0x0016AC7Au);         /* 0x16AC28 move.l #$16AC7A,$1c(A4) */
    }

    r->a[7] = sp + 4u;                            /* 0x16AC30 rts pops the caller's PC */
    return 0;
}
