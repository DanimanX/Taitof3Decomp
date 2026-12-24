/* ROM 0x00E678: shared routine (was private in 8 files) */
#include "kk_auto.h"

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

/* ROM 0x00E678 */
int Kk_00E678(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) >= 0) goto L_00E6C2;              /* 0x00E678..0x00E67C tst.w $60(a2) ; bpl.b $e6c2 */
    r->a[0] = 0x00E6F4u;                                               /* 0x00E67E..0x00E682 lea.l $e6f4(pc), a0 ; bra.b $e6a0 */
    return tail(m, r, Kk_00E6A0, 0x00E6A0u);
L_00E6C2:
    r->pc = rd32(m, r->a[7]);                                          /* 0x00E6C2 rts */
    r->a[7] += 4u;
    return 0;
}
