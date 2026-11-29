/* ROM 0x15E000: set the word field at A4+0xD4 to 8 — one of the nine tiny
 * setters 0x15DFC0..0x15E018 (values 0..11) that the object-script table at
 * 0x15DDC0 stores as long pointers next to a routine address:
 *
 *   15E000  move.w #$8,$d4(a4)
 *   15E006  rts
 *
 * No data register or address register (other than the rts popping A7) is
 * touched; the only effect is the Work RAM word at A4+0xD4. */
#include "ea_auto.h"

int Ea_15E000(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x00D4u, 8u);                /* 0x15E000 */
    r->a[7] += 4u;                                 /* 0x15E006 the rts pops the return address */
    return 0;
}
