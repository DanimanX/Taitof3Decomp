/* ROM 0x019716: start the follow-up task and park the layer callback. */
#include "gl_auto.h"

int Gl_019716(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x019730u);                         /* 0x019716 */
    push_word(m, r, 1u);                                /* 0x01971C */
    push_long(m, r, 0x019726u);                         /* 0x019720 */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x019726 */
    wr32(m, r->a[4], 0x01972Eu);                        /* 0x019728 */
    r->a[7] += 4u;                                     /* 0x01972E */
    return 0;
}
