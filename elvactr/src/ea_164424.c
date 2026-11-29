/* ROM 0x164424: store the constant 0xFFFC into the 16-bit selector word at A5+0x1C10 (0x409C10). */
#include "ea_auto.h"

int Ea_164424(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1C10u, 0xFFFCu);   /* 0x164424 move.w #$fffc,$1c10(a5) */

    r->a[7] += 4u;                    /* 0x16442A rts pops the caller's PC */
    return 0;
}
