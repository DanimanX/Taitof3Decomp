/* ROM 0x036792: task segment; set D0.w to 0x0E and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via jsr $A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_036792(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03679Cu: goto L_03679C;
    default: goto L_036792;
    }

L_036792:
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x036792 move.w #$e, d0 */
    push_long(m, r, 0x03679Cu);                                        /* 0x036796 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03679C:
    return leave(r, 0x0337C8u);                                        /* 0x03679C bra.w $337c8 */
}
