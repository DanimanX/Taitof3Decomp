/* ROM 0x002EE4: clear the first word of 32 6-byte slots at 0x413000. */
#include "pb_auto.h"

int Pb_002EE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00413000u;                      /* 0x002EE8 lea.l $413000.l, a0 */
    uint16_t d0_w;

    r->a[7] = sp - 8u;                              /* 0x002EE4 movem.l d0/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    for (d0_w = 0x1Fu; ; d0_w--) {                  /* 0x002EEE..0x002EF6 */
        wr16(m, a0, 0u);                            /* 0x002EF0 clr.w (a0) */
        a0 += 6u;                                   /* 0x002EF2 lea.l $6(a0), a0 */
        if (d0_w == 0u) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x002EFA movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x002EFE rts */
    return 0;
}
