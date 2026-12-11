/* ROM 0x0ACDE2: Load two foreground tilemaps and set their scroll registers. */
#include "gl_auto.h"

int Gl_0ACDE2(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 4u, 0x0ACE24u); /* 0x0ACDE2 */
    r->a[2] = 0x0B0FAAu; /* 0x0ACDEA */
    r->a[3] = 0x612000u; /* 0x0ACDF0 */
    push_long(m, r, 0x0ACDFCu); /* 0x0ACDF6 */
    if (Gl_013090(m, r) < 0)
        return -1;

    r->a[2] = 0x0B10D8u; /* 0x0ACDFC */
    r->a[3] = 0x610000u; /* 0x0ACE02 */
    push_long(m, r, 0x0ACE0Eu); /* 0x0ACE08 */
    if (Gl_013090(m, r) < 0)
        return -1;

    wr32(m, 0x4000C4u, 0x400000u); /* 0x0ACE0E */
    wr32(m, 0x4000C0u, 0x400000u); /* 0x0ACE18 */
    r->a[7] += 4u; /* 0x0ACE22 */
    return 0;
}
