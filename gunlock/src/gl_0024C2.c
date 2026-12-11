/* ROM 0x0024C2: Draw the inline string and resume the caller at the next even address. */
#include "gl_auto.h"

int Gl_0024C2(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                             /* 0x0024C2 */
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++);                     /* 0x0024C4 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                      /* 0x0024C6 */
            break;
        push_long(m, r, 0x0024CEu);                         /* 0x0024CA */
        if (Gl_00252A(m, r) < 0)
            return -1;
    }                                                       /* 0x0024CE */

    r->d[0] = (r->a[1] + 1u) & ~1u;                        /* 0x0024D0..0x0024D4 */
    wr32(m, r->a[7], r->d[0]);                               /* 0x0024D8 */
    r->a[7] += 4u;                                          /* 0x0024DA */
    return 0;
}
