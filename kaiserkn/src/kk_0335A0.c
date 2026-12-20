/* ROM 0x0335A0: fighter AI state segment: load animation params from 0x031EF8 and call Kk_02AA50 (which yields 1 frame at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

int Kk_0335A0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000335A0u:
        goto L_0335A0;
    default:
        /* 0x0335B8..0x0335DA (no capture reaches it yet, not counted) */
        return -1;
    }

L_0335A0:
    /* 0x0335A0  move.w #$6, d0 */
    r->d[0] = set_word(r->d[0], 0x0006u);
    /* 0x0335A4  swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x0335A6  lea.l $31ef8.l, a0 */
    r->a[0] = 0x00031EF8u;
    /* 0x0335AC  move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));
    /* 0x0335AE  move.l $2(a0), d1 */
    r->d[1] = rd32(m, r->a[0] + 2u);
    /* 0x0335B2  jsr $2aa50.l */
    push_long(m, r, 0x000335B8u);
    return Kk_02AA50(m, r);
}
