/* ROM 0x0A3074: reset attract/demo state via Pb_08FD32 and set main state 0x41F772 to 0x19. */
#include "pb_auto.h"

int Pb_0A3074(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A307Au);                   /* 0x0A3074 jsr $8fd32.l */
    if (Pb_08FD32(m, r) < 0) return -1;

    wr16(m, 0x0041F772u, 0x0019u);                  /* 0x0A307A move.w #$19, $41f772.l */
    r->a[7] += 4u;                                  /* 0x0A3082 rts */
    return 0;
}
