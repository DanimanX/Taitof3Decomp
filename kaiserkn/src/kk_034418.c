/* ROM 0x034418: set D0.w to 0x1F and call Kk_02A96A (yields 1 frame via jsr $A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_034418(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034422u: goto L_034422;
    case 0x03443Eu: goto L_03443E;
    default: goto L_034418;
    }

L_034418:
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x034418 move.w #$1f, d0 */
    push_long(m, r, 0x034422u);                                        /* 0x03441C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034422:
    push_long(m, r, 0x034428u);                                        /* 0x034422 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x034428 beq.w $337c8 */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x0337C8u);         /* 0x03442C cmpi.w #$60, d2; 0x034430 bhi.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x034434 move.w #$37, d0 */
    push_long(m, r, 0x03443Eu);                                        /* 0x034438 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03443E:
    return leave(r, 0x0337C8u);                                        /* 0x03443E bra.w $337c8 */
}
