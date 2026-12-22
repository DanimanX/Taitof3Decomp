/* ROM 0x02AB9A: the two ways 0x02AB66 goes on for one more frame: keep walking (0x02AB9A), or, once D2 is negative, stand with
 * command 0 (0x02AB9C) in the wait loop of 0x02AB1E. The task resumes at 0x02AB7C or 0x02AB4E. */
#include "kk_auto.h"

int Kk_02AB9A(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x02AB9Cu) {
        wr16(m, r->a[2] + 0x58u, 0u);                                /* 0x02AB9C clr.w $58(a2) */
        push_long(m, r, 0x02AB4Eu);                                  /* 0x02ABA0 bra.b $2ab4a ; 0x02AB4A jsr $2a8a2(pc) */
    } else {
        push_long(m, r, 0x02AB7Cu);                                  /* 0x02AB9A bra.b $2ab78 ; 0x02AB78 jsr $2a8a2(pc) */
    }
    r->pc = 0x02A8A2u;
    return Kk_02A8A2(m, r);                                          /* yields at 0x000A86 */
}
