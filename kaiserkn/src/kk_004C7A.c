/* ROM 0x004C7A: if D7 >= 0 and word at A5+0x13A4 == 4, clear byte at A5+0x5F08 */
#include "kk_auto.h"

int Kk_004C7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int32_t  d7 = (int32_t)(int16_t)r->d[7];

    /* 0x004C7A  tst.w d7 */
    if (d7 < 0)
        goto do_clear;                          /* 0x004C7C  bmi.b $4C88 */

    /* 0x004C7E  cmpi.w #$4, $13A4(A5) */
    if (rd16(m, a5 + 0x13A4u) != 4u)
        {                /* 0x004C84  beq.b $4C88 */
            r->a[7] = sp + 4u;   /* 0x004C86  rts */
            return 0;
        }

do_clear:
    /* 0x004C88  sf.b $5F08(A5) */
    wr8(m, a5 + 0x5F08u, 0u);

    /* 0x004C8C  rts */
    r->a[7] = sp + 4u;
    return 0;
}
