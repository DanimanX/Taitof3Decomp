/* ROM 0x006F62: look up *(uint32_t *)A4 in the 12-byte entry table at 0x006C34 and return its index in D0.w (and entry ptr in A0). */
#include "pb_auto.h"

int Pb_006F62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d1 = rd32(m, r->a[4]);                 /* 0x006F66 move.l (a4), d1 */
    uint32_t a0 = 0x00006C34u;                      /* 0x006F68 lea.l $6c34(pc), a0 */
    uint32_t d0 = 0u;                               /* 0x006F6C moveq #$0, d0 */

    r->a[7] = sp - 8u;                              /* 0x006F62 movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    for (;;) {
        uint32_t d2 = rd32(m, a0 + 4u);             /* 0x006F6E move.l $4(a0), d2 */
        if ((int32_t)d2 < 0) {                      /* 0x006F72 bmi.w $6f84 */
            break;
        }
        if (d2 == d1) {                             /* 0x006F76-0x006F78 cmp.l d1, d2 ; beq.w $6f84 */
            break;
        }
        d0 = set_word(d0, (uint16_t)(d0 + 1u));     /* 0x006F7C addq.w #$1, d0 */
        a0 += 0x0Cu;                                /* 0x006F7E lea.l $c(a0), a0 */
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x006F84 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x006F88 rts */
    return 0;
}
