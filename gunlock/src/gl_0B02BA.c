/* ROM 0x0B02BA: spawn helper - store the handler/return PC 0x0B02DC at A4+4,
 * set the word at A4+0x18 to 0x0200, then tail-call Gl_002C50 (the generic
 * object-spawn entry) with D0 = 0x5684 (low word only), D1 = 0x1E and
 * A0 = 0x0B1EDA (the object's data table). */
#include "gl_auto.h"

int Gl_0B02BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0B02BA  move.l #$b02dc, $4(a4)   -> 0x402274 */
    wr32(m, a4 + 0x0004u, 0x000B02DCu);

    /* 0x0B02C2  move.w #$200, $18(a4)    -> 0x402288 */
    wr16(m, a4 + 0x0018u, 0x0200u);

    /* 0x0B02C8  move.w #$5684, d0        (low word only) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x5684u;

    /* 0x0B02CC  moveq #$1e, d1 */
    r->d[1] = 0x0000001Eu;

    /* 0x0B02CE  lea.l $b1eda.l, a0 */
    r->a[0] = 0x000B1EDAu;

    /* 0x0B02D4  jsr $2c50.l  (callee pops the return address itself) */
    push_long(m, r, 0x000B02DAu);
    Gl_002C50(m, r);

    /* 0x0B02DA  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
