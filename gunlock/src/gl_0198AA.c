/* ROM 0x0198AA: initialise layer 3 and run its first scroll update. */
#include "gl_auto.h"

int Gl_0198AA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0198F6u);                          /* 0x0198AA move.l */
    push_word(m, r, 1u);                                 /* 0x0198B0 move.w */
    push_long(m, r, 0x0198BAu);                          /* 0x0198B4 jsr */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0198BA addq.l */

    wr16(m, r->a[4] + 0x16u, 0x0203u);                /* 0x0198BC move.w */
    r->d[0] = 0x8000u;                                  /* 0x0198C2 move.l */
    r->d[1] = set_word(r->d[1], 0x5556u);             /* 0x0198C8 move.w */
    r->a[0] = 0x0198E8u;                                /* 0x0198CC lea */
    push_long(m, r, 0x0198D4u);                          /* 0x0198D0 jsr */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x0198DAu);                          /* 0x0198D4 jsr */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                     /* 0x0198DA st.b */
    wr32(m, r->a[4], 0x0196ACu);                        /* 0x0198DE move.l */
    return Gl_0196AC(m, r);                             /* 0x0198E4 bra.w */
}
