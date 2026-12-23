/* ROM 0x06FD86: compare directions by the sign of their byte difference. */
#include "kk_auto.h"

int Kk_06FD86(const f3mem_t *m, f3regs_t *r)
{
    uint8_t diff = (uint8_t)(r->d[0] - r->d[1]); /* 0x06FD86 */
    (void)m;
    if (!diff) { /* 0x06FD88 */
        r->d[0] = 0; /* 0x06FD8A */
        r->a[7] += 4u; /* 0x06FD8C */
    } else if (diff & 128u) { /* 0x06FD8E */
        r->d[0] = 1; /* 0x06FD96 */
        r->a[7] += 4u; /* 0x06FD98 */
    } else {
        r->d[0] = set_word(r->d[0], 0xFFFFu); /* 0x06FD90 */
        r->a[7] += 4u; /* 0x06FD94 */
    }
    return 0;
}
