/* ROM 0x0D4DB6: load the first pair of parameters selected by object byte 0x63.
 * Fix: the bsr 0x0D4E0A pushes its return address 0x0D4DBA.
 * Fixed (stack compare): bsr 0x0D4E0A return address 0x0D4DBA was not pushed
 */
#include "bb_auto.h"

int Bb_0D4DB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    /* 0x0D4DB6 calls 0x0D4E0A, which immediately returns. */
    push_long(m, r, 0x000D4DBAu);                          /* 0x0D4DB6 bsr.w $d4e0a */
    r->a[7] += 4u;                                        /* 0x0D4E0A rts */
    r->d[2] = rd8(m, object + 0x63u) >> 6;                  /* 0x0D4DBA–0x0D4DC0 */
    uint32_t entry = 0x0D4DD8u + r->d[2] * 2u;
    wr8(m, object + 0x62u, rd8(m, entry));                 /* 0x0D4DC2 (NOPs at 0x0D4DC8/0x0D4DCA) */
    wr8(m, object + 0x61u, rd8(m, entry + 1u));            /* 0x0D4DCC (NOPs at 0x0D4DD2/0x0D4DD4) */
    r->a[7] += 4u;                                        /* 0x0D4DD6 */
    return 0;
}
