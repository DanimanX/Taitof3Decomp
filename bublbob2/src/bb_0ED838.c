/* ROM 0x0ED838: clear the 64 queued memory-copy slots. */
#include "bb_auto.h"

int Bb_0ED838(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] - 0x7D5Cu;             /* 0x0ED838 */
    for (unsigned i = 0; i < 0x200u; ++i) {   /* 0x0ED83C / 0x0ED842 */
        wr16(m, r->a[0], 0u);                /* 0x0ED840 */
        r->a[0] += 2u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu; /* 0x0ED83C / 0x0ED842 */
    r->a[7] += 4u;                            /* 0x0ED846 */
    return 0;
}
