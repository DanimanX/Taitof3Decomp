/* ROM 0x02D630: store render buffer write cursor A1 to A5-0xA8A */
#include "gl_auto.h"

int Gl_02D630(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[5] - 0x0A8Au, r->a[1]);                /* 0x02D630 move.l a1, -$a8a(a5) */
    r->a[7] += 4u;                                      /* 0x02D634 rts */
    return 0;
}
