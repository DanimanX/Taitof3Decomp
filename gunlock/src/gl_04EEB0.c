/* ROM 0x04EEB0: bounds check — |D0| <= [A4+0x60] && |D1| <= [A4+0x64] ? D0=1 : D0=0 */
#include "gl_auto.h"

int Gl_04EEB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t lim0, lim1;

    /* 0x04EEB0 tst.l d0 / 0x04EEB2 bpl.b $4EEB6 / 0x04EEB4 neg.l d0 */
    if ((int32_t)d0 < 0)
        d0 = 0u - d0;

    /* 0x04EEB6 cmp.l $60(a4),d0 / 0x04EEBA bgt.b $4EECC */
    lim0 = rd32(m, a4 + 0x0060u);
    if ((int32_t)d0 > (int32_t)lim0) {
        r->d[0] = 1u;                               /* 0x04EECC moveq #$1,d0 */
        r->a[7] = sp + 4u;                          /* 0x04EECE rts */
        return 0;
    }

    /* 0x04EEBC tst.l d1 / 0x04EEBE bpl.b $4EEC2 / 0x04EEC0 neg.l d1 */
    if ((int32_t)d1 < 0)
        d1 = 0u - d1;

    /* 0x04EEC2 cmp.l $64(a4),d1 / 0x04EEC6 bgt.b $4EECC */
    lim1 = rd32(m, a4 + 0x0064u);
    if ((int32_t)d1 > (int32_t)lim1) {
        r->d[0] = 1u;                               /* 0x04EECC moveq #$1,d0 */
        r->a[7] = sp + 4u;                          /* 0x04EECE rts */
        return 0;
    }

    r->d[0] = 0u;                                   /* 0x04EEC8 moveq #$0,d0 */
    r->a[7] = sp + 4u;                              /* 0x04EECA rts */
    return 0;
}
