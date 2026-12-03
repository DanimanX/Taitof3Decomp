/* ROM 0x0B043E: clear every item slot header except the slot in A4. */
#include "bb_auto.h"

int Bb_0B043E(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0480u);                 /* 0x0B043E movem.l d7/a2 */
    uint32_t slot = r->a[5] - 0x55B8u;         /* 0x0B0442 */
    for (unsigned i = 0; i < 72; ++i, slot += 0x40u) { /* 0x0B0446, 0x0B0450-0x0B0454 */
        if (slot != r->a[4])                  /* 0x0B044A-0x0B044C */
            wr32(m, slot, 0u);                /* 0x0B044E */
    }
    r->a[7] += 12u;                            /* 0x0B0458-0x0B045C */
    return 0;
}
