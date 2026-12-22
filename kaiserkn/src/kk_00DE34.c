/* ROM 0x00DE34: start speeds of a reaction to a hit thrown down (falls into 0x00DE50). */
#include "kk_auto.h"

int Kk_00DE34(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr32(m, a2 + 0x34u, 0x20000u);                                     /* 0x00DE34 move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00DE3C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFA0000u);                                  /* 0x00DE40 move.l #$fffa0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00DE48 move.l #$ffffc000, $40(a2) */
    r->pc = 0x00DE50u; return 0;
}
