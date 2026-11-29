/* ROM 0x0C7832: fill a 12-byte motion record at A0 from four word arguments
 * pushed on the stack: dst word -> +0, frame count -> +2, the "from" value's
 * high word with 0x8000 in the low word -> +4, and the 16.16 step
 * ((to-from)<<16 / count) -> +8.  D0-D2 are saved and restored. */
#include "ea_auto.h"

int Ea_0C7832(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t s8, s10;
    uint16_t arg0, arg1;

    r->a[7] = sp - 12u;                               /* 0x0C7832 movem.l d0-d2,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    sp = r->a[7];                                     /* args now at sp+0x10.. */

    arg0 = rd16(m, sp + 0x10u);                       /* 0x0C7836 move.w $10(a7),(a0) */
    wr16(m, a0 + 0u, arg0);

    d0 = 0u;                                          /* 0x0C783A moveq #0,d0 */
    arg1 = rd16(m, sp + 0x12u);                       /* 0x0C783C move.w $12(a7),d0 */
    d0 = (d0 & 0xFFFF0000u) | arg1;
    wr16(m, a0 + 0x02u, arg1);                        /* 0x0C7840 move.w d0,$2(a0) */

    s8 = rd32(m, sp + 0x14u);                         /* 0x0C7844 move.l $14(a7),d1 */
    d1 = s8 & 0xFFFF0000u;                            /* 0x0C7848 clr.w d1 */
    s10 = rd32(m, sp + 0x16u);                        /* 0x0C784A move.l $16(a7),d2 */
    d2 = s10 & 0xFFFF0000u;                           /* 0x0C784E clr.w d2 */
    d2 = d2 - d1;                                     /* 0x0C7850 sub.l d1,d2 */

    if (d0 != 0u) {                                   /* 0x0C7852 divs.l d0,d2 */
        int64_t q = (int64_t)(int32_t)d2 / (int64_t)(int32_t)d0;
        if (q >= -2147483648LL && q <= 2147483647LL)
            d2 = (uint32_t)(int64_t)q;                /* 32/32: quotient, remainder dropped */
    }
    wr32(m, a0 + 0x08u, d2);                          /* 0x0C7856 move.l d2,$8(a0) */

    d1 = (d1 & 0xFFFF0000u) | 0x8000u;                /* 0x0C785A move.w #$8000,d1 */
    wr32(m, a0 + 0x04u, d1);                          /* 0x0C785E move.l d1,$4(a0) */

    r->d[0] = rd32(m, sp + 0x00u);                    /* 0x0C7862 movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, sp + 0x04u);
    r->d[2] = rd32(m, sp + 0x08u);
    r->a[7] = sp + 0x0Cu + 4u;                        /* rts pops the return address */
    return 0;
}
