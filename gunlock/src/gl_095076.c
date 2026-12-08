/* ROM 0x095076: walk 11 records of 0x1E bytes starting at A4+0xA0 and subtract
 * one (word-wise) from D0 for every record whose first word equals 2. */
#include "gl_auto.h"

int Gl_095076(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = r->a[4] + 0x000000A0u;   /* 0x095076 lea.l $a0(a4),a0 */
    int i;

    for (i = 0; i < 11; i++) {            /* 0x09507A move.w #$b,d1 ; 0x09508A dbra */
        if (rd16(m, p) == 2u) {           /* 0x09507E cmpi.w #$2,(a0) */
            uint32_t lo = (r->d[0] & 0xFFFFu) - 1u;          /* 0x095084 subq.w #1,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | lo;
        }
        p += 0x001Eu;                     /* 0x095086 lea.l $1e(a0),a0 */
    }

    /* 0x09508E tst.w d0 : condition codes only, D0 itself is left alone.
     * The capture shows D1 and A0 unchanged across the call, so the loop
     * bookkeeping lives in this frame, not in the 68k registers. */
    r->a[7] = r->a[7] + 4u;               /* 0x095090 rts */
    return 0;
}
