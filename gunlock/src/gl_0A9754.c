/* ROM 0x0A9754: save D0/D1/A0, set D0=$4804, D1=$001E, A0=$000A99C0 and call the
 * 0x002C50 helper, then restore D0/D1/A0 and rts. */
#include "gl_auto.h"

int Gl_0A9754(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x0A9754  movem.l d0-d1/a0,-(a7)  -> SP-=12, push D0,D1,A0 */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    /* 0x0A9758  move.w #$4804,d0  (low word only) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4804u;

    /* 0x0A975C  move.w #$1e,d1    (low word only) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x001Eu;

    /* 0x0A9760  lea.l $a99c0.l,a0 */
    r->a[0] = 0x000A99C0u;

    /* 0x0A9766  jsr $2c50.l  (callee pops the return address itself) */
    push_long(m, r, 0x0A976Cu);
    Gl_002C50(m, r);

    /* 0x0A976C  movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);

    /* 0x0A9770  rts */
    r->a[7] = sp + 4u;
    return 0;
}
