/* ROM 0x014700: Synthetic entry in the pushed delay. Advance the two cyclic tables. */
#include "gl_auto.h"

int Gl_014700(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[1] |= 0xB9u;                         /* 0x014700 */
    r->d[0] |= 0xF2u;                         /* 0x014704 */
    r->a[7] += 2u;                            /* 0x014708 */
    r->a[2] += 8u;                            /* 0x01470A */
    if (r->a[2] >= 0x0147AAu)                 /* 0x01470C, 0x014712 */
        r->a[2] = 0x01472Au;                  /* 0x014714 */
    r->a[3] += 10u;                           /* 0x014718 */
    if (r->a[3] >= 0x01484Au)                 /* 0x01471C, 0x014722 */
        r->a[3] = 0x0147AAu;                  /* 0x014724 */
    r->pc = 0x0146B6u;                        /* 0x014728 */
    return 0;
}
