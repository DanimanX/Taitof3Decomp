/* ROM 0x003C34: copy one word from (A3)+ into the object field $96(A4), skip the
 * next word of the script stream, then tail-merge at 0x3DBE, which saves the
 * advanced A3 pointer into $1C(A4) and returns:
 *
 *   003C34  move.w (a3)+,$96(a4)   ; word -> field, A3 += 2
 *   003C38  tst.w  (a3)+           ; skip a word, A3 += 2 (flags only)
 *   003C3A  bra.w  003DBE
 *   003DBE  move.l a3,$1c(a4)      ; script pointer -> field
 *   003DC0  rts
 *
 * A4 and the data registers are untouched; A3 ends 4 past its entry value and
 * the rts pops the caller's return address. */
#include "ea_auto.h"

int Ea_003C34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x0096u, rd16(m, a3));            /* 0x003C34 move.w (a3)+,$96(a4) */
    a3 += 2u;
    (void)rd16(m, a3);                             /* 0x003C38 tst.w (a3)+ */
    a3 += 2u;
    r->a[3] = a3;

    wr32(m, a4 + 0x001Cu, a3);                     /* 0x003DBE move.l a3,$1c(a4) */

    r->a[7] += 4u;                                 /* 0x003DC0 rts pops the caller's PC */
    return 0;
}
