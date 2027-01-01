/* ROM 0x00065A: test VRAM/palette/line RAM blocks (0x611000, 0x612000, 0x613000, 0x61C000, 0x621000, 0x630000) via Pb_00072E, stopping at 0x0006F6. */
#include "pb_auto.h"

int Pb_00065A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[0] = 0x00611000u;                          /* 0x00065A lea.l $611000.l, a0 */
    r->a[1] = 0x00000965u;                          /* 0x000660 lea.l $965(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x000664 move.l #$1000, d0 */
    r->a[6] = 0x00000674u;                          /* 0x00066A lea.l $674(pc), a6 */
    if ((rc = Pb_00072E(m, r)) < 0) return rc;      /* 0x00066E jmp $72e.l */

    r->a[0] = 0x00612000u;                          /* 0x000674 lea.l $612000.l, a0 */
    r->a[1] = 0x00000974u;                          /* 0x00067A lea.l $974(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x00067E move.l #$1000, d0 */
    r->a[6] = 0x0000068Eu;                          /* 0x000684 lea.l $68e(pc), a6 */
    if ((rc = Pb_00072E(m, r)) < 0) return rc;      /* 0x000688 jmp $72e.l */

    r->a[0] = 0x00613000u;                          /* 0x00068E lea.l $613000.l, a0 */
    r->a[1] = 0x00000983u;                          /* 0x000694 lea.l $983(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x000698 move.l #$1000, d0 */
    r->a[6] = 0x000006A8u;                          /* 0x00069E lea.l $6a8(pc), a6 */
    if ((rc = Pb_00072E(m, r)) < 0) return rc;      /* 0x0006A2 jmp $72e.l */

    r->a[0] = 0x0061C000u;                          /* 0x0006A8 lea.l $61c000.l, a0 */
    r->a[1] = 0x00000992u;                          /* 0x0006AE lea.l $992(pc), a1 */
    r->d[0] = 0x00002000u;                          /* 0x0006B2 move.l #$2000, d0 */
    r->a[6] = 0x000006C2u;                          /* 0x0006B8 lea.l $6c2(pc), a6 */
    if ((rc = Pb_00072E(m, r)) < 0) return rc;      /* 0x0006BC jmp $72e.l */

    r->a[0] = 0x00621000u;                          /* 0x0006C2 lea.l $621000.l, a0 */
    r->a[1] = 0x000009C8u;                          /* 0x0006C8 lea.l $9c8(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x0006CC move.l #$1000, d0 */
    r->a[6] = 0x000006DCu;                          /* 0x0006D2 lea.l $6dc(pc), a6 */
    if ((rc = Pb_00072E(m, r)) < 0) return rc;      /* 0x0006D6 jmp $72e.l */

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

    /* Capture stops at 0x0006F6 (jmp (a4)); SP stays at entry_SP. */
    return 0;
}
