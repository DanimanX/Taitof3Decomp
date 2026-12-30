/* ROM 0x08CA30: release sprite slot A4+0x2C via Pb_08BD66 and clear object callback (A4). */
#include "pb_auto.h"

int Pb_08CA30(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x00E7u);                       /* 0x08CA30 move.w #$e7,-(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08CA34 move.w #$0,-(a7) */
    push_word(m, r, rd16(m, r->a[4] + 0x2Cu));      /* 0x08CA38 move.w $2c(a4),-(a7) */

    push_long(m, r, 0x08CA42u);                     /* 0x08CA3C jsr $8bd66.l */
    if (Pb_08BD66(m, r) < 0) {
        return -1;
    }

    r->a[7] += 6u;                                  /* 0x08CA42 lea.l $6(a7),a7 */
    wr32(m, r->a[4], 0u);                           /* 0x08CA46 clr.l (a4) */
    r->a[7] += 4u;                                  /* 0x08CA48 rts */
    return 0;
}
