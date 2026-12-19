/* ROM 0x0402B6: zero-fill a block of D0 longs starting at A0 + signed offset from A5-0x7EF8 */
#include "kk_auto.h"

int Kk_0402B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t addr;
    int32_t  offset;
    int32_t  i;

    /* 0x0402B6  adda.w -$7ef8(a5), a0 */
    offset = (int16_t)rd16(m, a5 - 0x7EF8u);
    addr   = a0 + (uint32_t)offset;

    /* 0x0402BA  move.w #$df, d1  (loop counter = 0xDF = 223) */
    /* 0x0402BE  move.w d0, (a0)+ */
    /* 0x0402C0  dbra d1, $402BE  (loop 224 times: 223 down to 0) */
    for (i = 0; i < 224; i++) {
        wr16(m, addr, (uint16_t)d0);
        addr += 2u;
    }

    /* 0x0402C4  rts */
    r->a[0] = addr;
    /* DBRA decrements D1 to -1 (0xFFFFFFFF). The high word is preserved from entry. */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
