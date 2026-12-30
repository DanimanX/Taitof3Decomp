/* ROM 0x08E5EE: wait until A5-0x3F6 >= 0xA (re-arming A5-0x3DA to 0x08E5EE), then register sprites via Pb_08E6E4 and advance task PC to 0x08E604. */
#include "pb_auto.h"

int Pb_08E5EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0x000A) { /* 0x08E5EE..0x08E5F4 cmpi.w #$a, -$3f6(a5) ; blt.b $8e5e4 */
        wr32(m, a5 - 0x03DAu, 0x0008E5EEu);         /* 0x08E5E4 move.l #$8e5ee, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E5EC rts */
        return 0;
    }

    push_long(m, r, 0x0008E5FAu);                   /* 0x08E5F6 bsr.w $8e6e4 */
    if ((rc = Pb_08E6E4(m, r)) < 0) {
        return rc;
    }
    wr32(m, a5 - 0x03DAu, 0x0008E604u);             /* 0x08E5FA move.l #$8e604, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E602 rts */
    return 0;
}
