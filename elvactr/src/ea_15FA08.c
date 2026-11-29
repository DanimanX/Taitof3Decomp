/* ROM 0x15FA08: detach an object reference and free it: call 0x0A6954, which
 * reads the pointer at 4(A4) and, if non-zero, pushes that node onto the free
 * list rooted at A5-$AE8 (clearing its state byte at 0x13 and the slot at
 * 4(A4)); then clear 4(A4) again unconditionally and return.
 *
 *   15FA08  jsr $a6954.l
 *   15FA0E  move.l #$0,$4(a4)
 *   15FA16  rts
 *
 * The callee leaves D0 = the old pointer, A0/A1 = free-list head / freed node
 * when the pointer was non-zero; this routine touches no other register. */
#include "ea_auto.h"

int Ea_15FA08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x15FA0Eu);                     /* 0x15FA08 jsr $a6954.l */
    Ea_0A6954(m, r);                               /* pops the return address */

    wr32(m, a4 + 4u, 0u);                           /* 0x15FA0E move.l #$0,$4(a4) */
    r->a[7] += 4u;                                  /* 0x15FA16 rts */
    return 0;
}
