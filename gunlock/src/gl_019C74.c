/* ROM 0x019C74: initialise layer 2 and run its first scroll update. */
#include "gl_auto.h"

int Gl_019C74(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x0104u);                /* 0x019C74 move.w */
    r->d[0] = 0x30000u;                                  /* 0x019C7A move.l */
    r->d[1] = set_word(r->d[1], 0xC000u);             /* 0x019C80 move.w */
    r->a[0] = 0x019CA0u;                                /* 0x019C84 lea */
    push_long(m, r, 0x019C8Cu);                          /* 0x019C88 jsr */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x019C92u);                          /* 0x019C8C jsr */
    if (Gl_013048(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                     /* 0x019C92 st.b */
    wr32(m, r->a[4], 0x019A9Eu);                        /* 0x019C96 move.l */
    return Gl_019A9E(m, r);                             /* 0x019C9C bra.w */
}
