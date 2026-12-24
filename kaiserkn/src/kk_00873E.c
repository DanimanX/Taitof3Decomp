/* ROM 0x00873E: thunk (jmp $9424): leave a service menu - drop its frame, clear its box, rts. */
#include "kk_auto.h"

/* ROM 0x009424: unlk a6, restore D2-D7/A0-A2, fall into 0x00942A (clear the box). */
static int sKk_009424(const f3mem_t *m, f3regs_t *r)
{
    int i;

    r->a[7] = r->a[6];                                          /* 0x009424 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    for (i = 2; i <= 7; i++) {                                  /* 0x009426 movem.l (a7)+,d2-d7/a0-a2 */
        r->d[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    for (i = 0; i <= 2; i++) {
        r->a[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    return Kk_00942A(m, r);                                     /* 0x00942A fall through (its rts) */
}

int Kk_00873E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x009424u) { if (sKk_009424(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    return sKk_009424(m, r);                                    /* 0x00873E jmp $9424(pc) */
}
