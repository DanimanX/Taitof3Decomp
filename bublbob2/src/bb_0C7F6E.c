/* ROM 0x0C7F6E: place the following effect A6 twelve pixels below its parent
 * (jump table 0x0C7F5E of 0x0C7F12). */
#include "bb_auto.h"

int Bb_0C7F6E(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[6] + 6u, (uint16_t)(rd16(m, r->a[6] + 6u) + 0u));  /* 0x0C7F6E addi.w #$0,$6(a6) */
    wr16(m, r->a[6] + 0xAu, (uint16_t)(rd16(m, r->a[6] + 0xAu) + 0xCu)); /* 0x0C7F74 addi.w #$c,$a(a6) */
    r->a[7] += 4u;                                                   /* 0x0C7F7A rts */
    return 0;
}
