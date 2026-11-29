/* ROM 0x16A982: drop the object's step handler. The per-frame dispatcher at
 * 0x16A19C does `movea.l $f2(a4),a0 ; tst.l a0 ; beq $16a234`, so the long
 * pointer at A4+0xF2 selects (or disables) the handler this routine clears.
 * Two instructions, no register touched:
 *
 *   16A982  move.l #$0,$f2(a4)      (29 7C 00000000 00F2)
 *   16A98A  rts                     (4E 75)
 *
 * A sibling stub at 0x16A946 stores #$3731E at the same field, so the capture
 * seeds 0x41A0F2 with 0x0003731E and A4 = 0x41A000: the call must turn that
 * pointer into 0, which an empty translation cannot reproduce. */
#include "ea_auto.h"

int Ea_16A982(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr32(m, a4 + 0x00F2u, 0u);                     /* 0x16A982 move.l #$0,$f2(a4) */
    r->a[7] = sp + 4u;                             /* 0x16A98A rts */
    return 0;
}
