/* ROM 0x00232E: enqueue 0xE1, 0xFF into the serial ring via Pb_002488 and drain it via Pb_0023F4. */
#include "pb_auto.h"

int Pb_00232E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[7] -= 2u;                                  /* 0x00232E move.b #$e1, -(a7) */
    wr8(m, r->a[7], 0xE1u);
    push_long(m, r, 0x00002336u);                   /* 0x002332 bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x002336 addq.l #$2, a7 */

    r->a[7] -= 2u;                                  /* 0x002338 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00002340u);                   /* 0x00233C bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x002340 addq.l #$2, a7 */

    do {                                            /* 0x002342..0x002348 */
        push_long(m, r, 0x00002346u);               /* 0x002342 bsr.w $23f4 */
        if ((rc = Pb_0023F4(m, r)) < 0) return rc;
    } while (r->d[0] != 0u);                        /* 0x002346-0x002348 tst.l d0 ; bne.b $2342 */

    r->a[7] += 4u;                                  /* 0x00234A rts */
    return 0;
}
