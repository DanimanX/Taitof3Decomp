/* ROM 0x039FC8: call helper 0x1FFA, then clamp D0 to 0..63 */
#include "kk_auto.h"

int Kk_039FC8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x039FC8  jsr $1FFA */
    push_long(m, r, 0x039FCC);
    Kk_001FFA(m, r);

    /* 0x039FCC  andi.w #$7F, D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0x007Fu));

    /* 0x039FD0  subi.w #$3F, D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)(r->d[0] - 0x003Fu));

    /* 0x039FD4  bmi.b $39FD8 — branch if result was negative (bit 15 set) */
    if (r->d[0] & 0x8000u) {
        /* 0x039FD8  rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x039FD6  moveq #$0, D0 */
    r->d[0] = 0u;

    /* 0x039FD8  rts */
    r->a[7] += 4u;
    return 0;
}
