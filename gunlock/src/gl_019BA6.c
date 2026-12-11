/* ROM 0x019BA6: initialise layer 0 and run its first scroll update. */
#include "gl_auto.h"

int Gl_019BA6(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x0205u);                /* 0x019BA6 move.w */
    r->d[0] = 0x18000u;                                  /* 0x019BAC move.l */
    r->d[1] = set_word(r->d[1], 0x999Au);             /* 0x019BB2 move.w */
    r->a[0] = 0x019BD2u;                                /* 0x019BB6 lea */
    push_long(m, r, 0x019BBEu);                          /* 0x019BBA jsr */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x019BC4u);                          /* 0x019BBE jsr */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                     /* 0x019BC4 st.b */
    wr32(m, r->a[4], 0x01995Cu);                        /* 0x019BC8 move.l */
    return Gl_01995C(m, r);                             /* 0x019BCE bra.w */
}
