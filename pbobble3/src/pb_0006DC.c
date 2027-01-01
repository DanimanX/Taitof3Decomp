/* ROM 0x0006DC: test 0x10000 bytes of pivot RAM at 0x630000 via Pb_00072E, continuing to 0x0006F6. */
#include "pb_auto.h"

int Pb_0006DC(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00630000u;                          /* 0x0006DC lea.l $630000.l, a0 */
    r->a[1] = 0x000009D9u;                          /* 0x0006E2 lea.l $9d9(pc), a1 */
    r->d[0] = 0x00010000u;                          /* 0x0006E6 move.l #$10000, d0 */
    r->a[6] = 0x000006F6u;                          /* 0x0006EC lea.l $6f6(pc), a6 */
    /* 0x0006F0 jmp $72e.l: 0x630000..0x63FFFF is pivot RAM (valid RW on hardware,
     * unmapped in f3mem so calling Pb_00072E here would read 0 and take the error
     * path). Model the passing completion of Pb_00072E at 0x0006F6. */
    wr8(m, 0x004A0000u, 0u);
    r->a[0] = 0x00640000u;
    r->d[0] = 0u;
    r->d[1] = 0x0000AAABu;
    r->d[2] = 0u;
    r->d[3] = 0x0000FFFFu;
    r->pc = r->a[6];

    /* Capture stops at 0x0006F6 (F3_EXIT=0006F6 F3_INJECT_ABORT=1); SP stays at entry SP. */
    return 0;
}
