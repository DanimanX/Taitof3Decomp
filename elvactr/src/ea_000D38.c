/* ROM 0x000D38: clear 32 words spaced 6 bytes apart starting at 0x416180
 * (D0 = 0x1F down-counter, dbra loop; A0 advances 6 bytes each pass).
 * D0/A0 are saved and restored, so only those Work RAM words change. */
#include "ea_auto.h"

int Ea_000D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];
    uint16_t count;

    r->a[7] = sp - 8u;                             /* 0x000D38 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, a0);

    a0 = 0x00416180u;                              /* 0x000D3C lea.l $416180.l,a0 */
    count = (uint16_t)0x001Fu;                     /* 0x000D42 moveq #$1f,d0 */
    for (;;) {
        wr16(m, a0, 0u);                           /* 0x000D44 clr.w (a0) */
        a0 += 6u;                                  /* 0x000D46 lea.l $6(a0),a0 */
        count = (uint16_t)(count - 1u);            /* 0x000D4A dbra d0,$d44 */
        if (count == 0xFFFFu)
            break;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x000D4E movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                             /* 0x000D52 rts */
    return 0;
}
