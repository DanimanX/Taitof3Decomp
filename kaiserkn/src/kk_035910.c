/* ROM 0x035910: set action D0.w = 0x3C and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via 0x02A8A2 -> 0x000A86); trailing bra.w 0x0337C8 is after the yield. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035910(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03591Au: goto L_03591A;
    default: goto L_035910;
    }

L_035910:
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x035910 move.w #$3c, d0 */
    push_long(m, r, 0x03591Au);                                        /* 0x035914 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03591A:
    return leave(r, 0x0337C8u);                                        /* 0x03591A bra.w $337c8 */
}
