/* ROM 0x0146AE: Initialize palette sequences and queue the first palette after resuming. */
#include "gl_auto.h"

int Gl_0146AE(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = 0x1472Au;                                 /* 0x0146AE */
    r->a[3] = 0x147AAu;                                 /* 0x0146B2 */
    push_word(m, r, 1u);                                /* 0x0146B6 */
    push_long(m, r, 0x146C0u);                          /* 0x0146BA */
    if (Gl_0014F2(m, r) < 0) return -1;
    if (r->pc != 0x146C0u) return 0;
    r->a[7] += 2u;                                      /* 0x0146C0 */
    r->d[1] = 3u;                                       /* 0x0146C2 */
    r->d[0] = set_word(r->d[0], 0x226Cu);               /* 0x0146C4 */
    r->a[0] = r->a[2];                                  /* 0x0146C8 */
    push_long(m, r, 0x146CEu);                          /* 0x0146CA */
    if (Gl_002C50(m, r) < 0) return -1;
    push_word(m, r, 1u);                                /* 0x0146CE */
    push_long(m, r, 0x146D8u);                          /* 0x0146D2 */
    if (Gl_0014F2(m, r) < 0) return -1;
    return r->pc == 0x146D8u ? -1 : 0;
}
