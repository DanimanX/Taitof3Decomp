/* ROM 0x0359BA: branch to Kk_0358B6 if D2.w > 0x85 (unsigned) or A3+0x62 > 4 (signed); else set D0.w=9 and call Kk_02A96A (yields at 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0359BA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0359D6u: goto L_0359D6;
    default: goto L_0359BA;
    }

L_0359BA:
    if ((uint16_t)r->d[2] > 0x85u) { r->pc = 0x0358B6u; return Kk_0358B6(m, r); } /* 0x0359BA cmpi.w #$85, d2; 0x0359BE bhi.w $358b6 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 4) { r->pc = 0x0358B6u; return Kk_0358B6(m, r); } /* 0x0359C2 cmpi.w #$4, $62(a3); 0x0359C8 bgt.w $358b6 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x0359CC move.w #$9, d0 */
    push_long(m, r, 0x0359D6u);                                        /* 0x0359D0 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0359D6:
    return leave(r, 0x0337C8u);                                        /* 0x0359D6 bra.w $337c8 */
}
