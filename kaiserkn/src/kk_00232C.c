/* ROM 0x00232C: format unsigned integer in D4 as 3 decimal tile words (hundreds/tens/ones) backwards into -(A0), then restore D4-D7. */
#include "kk_auto.h"

int Kk_00232C(const f3mem_t *m, f3regs_t *r)
{
    int i;

    r->d[7] = 0x00000064u;                                         /* 0x00232C moveq #$64, d7 */
    push_long(m, r, 0x00002330u);                                  /* 0x00232E bsr.b $233c */
    if (Kk_00233C(m, r) < 0)
        return -1;

    r->d[7] = 0x0000000Au;                                         /* 0x002330 moveq #$a, d7 */
    push_long(m, r, 0x00002334u);                                  /* 0x002332 bsr.b $233c */
    if (Kk_00233C(m, r) < 0)
        return -1;

    push_long(m, r, 0x00002336u);                                  /* 0x002334 bsr.b $2344 */
    Kk_002344(m, r);

    for (i = 4; i <= 7; i++) {                                     /* 0x002336 movem.l (a7)+, d4-d7 */
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x00233A rts */
    return 0;
}
