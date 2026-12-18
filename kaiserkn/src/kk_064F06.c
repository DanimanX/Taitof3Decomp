/* ROM 0x064F06: queue a palette upload of 0x1F+1 colors at slot 0x0380 from ROM 0x064CC4 via 0x0027FA. */
#include "kk_auto.h"

int Kk_064F06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 12u;                                            /* 0x064F06 movem.l d5/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    r->a[0] = 0x00064CC4u;                                         /* 0x064F0A lea.l $64cc4(pc),a0 */
    r->d[0] = 0x0380001Fu;                                         /* 0x064F0E move.l #$380001f,d0 */
    push_long(m, r, 0x00064F1Au);                                  /* 0x064F14 jsr $27fa.l */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }

    r->d[5] = rd32(m, r->a[7] + 0u);                               /* 0x064F1A movem.l (a7)+,d5/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x064F1E rts */
    return 0;
}
