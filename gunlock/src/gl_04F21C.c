/* ROM 0x04F21C: test if |D0.l| <= A4+0x60 and |D1.l| <= A4+0x64 (returns D0=0 inside, D0=1 outside). */
#include "gl_auto.h"

int Gl_04F21C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x04F21C  tst.l d0 ; bpl.b $4f222 ; neg.l d0 */
    if ((int32_t)r->d[0] < 0)
        r->d[0] = 0u - r->d[0];
    /* 0x04F222  cmp.l $60(a4), d0 ; bgt.b $4f238 */
    if ((int32_t)r->d[0] > (int32_t)rd32(m, a4 + 0x60u)) {
        r->d[0] = 1u;                           /* 0x04F238 moveq #$1, d0 */
        r->a[7] += 4u;                          /* 0x04F23A rts */
        return 0;
    }

    /* 0x04F228  tst.l d1 ; bpl.b $4f22e ; neg.l d1 */
    if ((int32_t)r->d[1] < 0)
        r->d[1] = 0u - r->d[1];
    /* 0x04F22E  cmp.l $64(a4), d1 ; bgt.b $4f238 */
    if ((int32_t)r->d[1] > (int32_t)rd32(m, a4 + 0x64u)) {
        r->d[0] = 1u;                           /* 0x04F238 moveq #$1, d0 */
        r->a[7] += 4u;                          /* 0x04F23A rts */
        return 0;
    }

    r->d[0] = 0u;                               /* 0x04F234 moveq #$0, d0 */
    r->a[7] += 4u;                              /* 0x04F236 rts */
    return 0;
}
