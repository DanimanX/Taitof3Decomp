/* ROM 0x05B18A: bounds test — D0 = 1 if |D0| > (A4+$60) or |D1| > (A4+$64), else D0 = 0 */
#include "gl_auto.h"

int Gl_05B18A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    int32_t lim;

    /* 0x05B18A  tst.l d0 ; bpl.b 0x05B190 ; neg.l d0   ->  D0 = |D0| */
    if ((int32_t)d0 < 0)
        d0 = 0u - d0;

    /* 0x05B190  cmp.l $60(a4),d0 ; bgt.b 0x05B1A6 */
    lim = (int32_t)rd32(m, a4 + 0x0060u);
    if ((int32_t)d0 > lim) {
        r->d[0] = 1u;                       /* 0x05B1A6  moveq #$1,d0 */
        r->a[7] = sp + 4u;                  /* 0x05B1A8  rts */
        return 0;
    }

    /* 0x05B196  tst.l d1 ; bpl.b 0x05B19C ; neg.l d1   ->  D1 = |D1| */
    if ((int32_t)d1 < 0)
        d1 = 0u - d1;

    /* 0x05B19C  cmp.l $64(a4),d1 ; bgt.b 0x05B1A6 */
    lim = (int32_t)rd32(m, a4 + 0x0064u);
    if ((int32_t)d1 > lim) {
        r->d[0] = 1u;                       /* 0x05B1A6  moveq #$1,d0 */
        r->a[7] = sp + 4u;                  /* 0x05B1A8  rts */
        return 0;
    }

    r->d[0] = 0u;                           /* 0x05B1A2  moveq #$0,d0 */
    r->a[7] = sp + 4u;                      /* 0x05B1A4  rts */
    return 0;
}
