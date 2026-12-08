/* ROM 0x048290: fixed-point ratio lookup: if D1 > D0 (unsigned) compute
 * D0 = ((D0 << 10) * 65536) / D1 (divu.l, quotient in the low word, remainder
 * in the high word) and return the table word at $482A8 + quotient*2 in D0;
 * otherwise return 0. */
#include "gl_auto.h"

int Gl_048290(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint64_t dividend;
    uint32_t quotient, remainder;

    if (d1 > d0) {                                  /* 0x048290 cmp.l d0,d1 / bhi */
        d0 = (uint32_t)(d0 << 8);                   /* 0x048298 lsl.l #$8,d0 */
        d0 = (uint32_t)(d0 << 2);                   /* 0x04829A lsl.l #$2,d0 */

        /* 0x04829C divu.l d1,d0 : ED0:D0 / D1 -> quotient low word, remainder
         * high word; on overflow (quotient > 16 bits) D0 is unchanged. */
        dividend = (uint64_t)(int64_t)(int32_t)d0;  /* ED0 = sign extension of D0 */
        quotient = (uint32_t)(dividend / (uint64_t)d1);
        remainder = (uint32_t)(dividend % (uint64_t)d1);
        if (quotient <= 0xFFFFu)
            d0 = (remainder << 16) | quotient;

        /* 0x0482A0 move.w $482a8(pc,d0.w),d0 : base = extension word (0x482A2)
         * + displacement 6 = 0x482A8, index scaled by 2 */
        r->d[0] = rd16(m, 0x000482A8u + ((d0 & 0xFFFFu) * 2u));
    } else {
        r->d[0] = 0u;                               /* 0x048294 moveq #$0,d0 */
    }

    r->a[7] += 4u;                                  /* 0x048296 / 0x0482A6 rts */
    return 0;
}
