/* ROM 0x0006AA: UNVERIFIED (in unver_ok.tsv; 0x0006AA falls inside 0x0006A8 lea.l $61c000.l, a0): test 0x2000 bytes of palette/color RAM at 0x61C000 via Pb_00072E, continuing to 0x0006C2. */
#include "pb_auto.h"

int Pb_0006AA(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061C000u;                          /* 0x0006A8 lea.l $61c000.l, a0 (0x0006AA is inside operand) */
    r->a[1] = 0x00000992u;                          /* 0x0006AE lea.l $992(pc), a1 ("MASK RAM ERROR") */
    r->d[0] = 0x00002000u;                          /* 0x0006B2 move.l #$2000, d0 */
    r->a[6] = 0x000006C2u;                          /* 0x0006B8 lea.l $6c2(pc), a6 */
    return Pb_00072E(m, r);                         /* 0x0006BC jmp $72e.l */
}
