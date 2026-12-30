/* ROM 0x098D76: set state handler pointer (A6) to 0x00098D7E. */
#include "pb_auto.h"

int Pb_098D76(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x00098D7Eu);              /* 0x098D76 move.l #$98d7e, (a6) */
    r->a[7] += 4u;                              /* 0x098D7C rts */
    return 0;
}
