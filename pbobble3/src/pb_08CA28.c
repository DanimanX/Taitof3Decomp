/* ROM 0x08CA28: set object callback (A4) to 0x08CA30. */
#include "pb_auto.h"

int Pb_08CA28(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4], 0x0008CA30u);                  /* 0x08CA28 move.l #$8ca30, (a4) */
    r->a[7] += 4u;                                  /* 0x08CA2E rts */
    return 0;
}
