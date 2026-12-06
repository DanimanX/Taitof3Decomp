/* ROM 0x0D4DE0: load the second pair of parameters selected by object byte 0x63.
 * Fix: the bsr 0x0D4E0A pushes its return address 0x0D4DE4.
 * Fixed (stack compare): bsr 0x0D4E0A return address 0x0D4DE4 was not pushed
 */
#include "bb_auto.h"

int Bb_0D4DE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    /* 0x0D4DE0 calls 0x0D4E0A, which immediately returns. */
    push_long(m, r, 0x000D4DE4u);                          /* 0x0D4DE0 bsr.w $d4e0a */
    r->a[7] += 4u;                                        /* 0x0D4E0A rts */
    r->d[2] = rd8(m, object + 0x63u) >> 6;                 /* 0x0D4DE4–0x0D4DEA */
    uint32_t entry = 0x0D4E02u + r->d[2] * 2u;
    wr8(m, object + 0x62u, rd8(m, entry));                 /* 0x0D4DEC (NOPs at 0x0D4DF2/0x0D4DF4) */
    wr8(m, object + 0x61u, rd8(m, entry + 1u));            /* 0x0D4DF6 (NOPs at 0x0D4DFC/0x0D4DFE) */
    r->a[7] += 4u;                                        /* 0x0D4E00 */
    return 0;
}
