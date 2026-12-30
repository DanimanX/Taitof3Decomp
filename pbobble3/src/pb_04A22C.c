/* ROM 0x04A22C: clear 0x80 longs (512 bytes) at A5+0x99C and clear word A5+0x23A2. */
#include "pb_auto.h"

int Pb_04A22C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d7;

    r->a[7] = sp - 8u;                                  /* 0x04A22C movem.l d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    a0 = a5 + 0x099Cu;                                  /* 0x04A230 lea.l $99c(a5),a0 */
    d7 = 0x007Fu;                                       /* 0x04A234 move.w #$7f,d7 */
    do {                                                /* 0x04A238..0x04A23A */
        wr32(m, a0, 0u);                                /* 0x04A238 clr.l (a0)+ */
        a0 += 4u;
    } while (d7-- != 0u);                               /* 0x04A23A dbra d7,$4a238 */

    wr16(m, a5 + 0x23A2u, 0u);                          /* 0x04A23E clr.w $23a2(a5) */

    r->d[7] = rd32(m, r->a[7] + 0u);                    /* 0x04A242 movem.l (a7)+,d7/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                  /* 0x04A246 rts */
    return 0;
}
