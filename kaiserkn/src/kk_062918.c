/* ROM 0x062918: byte sign to mask. */
#include "kk_auto.h"

int Kk_062918(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[1] = 0; /* 0x062918 */
    if (r->d[0] & 0x80u) { /* 0x06291A..0x06291C */
        r->d[1] = set_word(r->d[1], 0); /* 0x062926 */
        r->a[7] += 4u; /* 0x06292A */
    } else {
        r->d[1] = 0xFFu; /* 0x062920 */
        r->a[7] += 4u; /* 0x062924 */
    }
    return 0;
}
