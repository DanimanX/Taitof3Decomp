/* ROM 0x034D76: AI handlers 0x034D76-0x034DA3 (reached by call 0x034D7A), ending in 0x0337C8, 0x036714, 0x036722 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_034D76(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034D80u: goto L_034D80;
    default: goto L_034D76;
    }

L_034D76:
    r->d[0] = set_word(r->d[0], 0x1Eu);                                /* 0x034D76 move.w #$1e, d0 */
    push_long(m, r, 0x034D80u);                                        /* 0x034D7A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034D80:
    if ((r->d[6] & 0x80000000u) != 0u) return leave(r, 0x0337C8u);     /* 0x034D80 btst.b #$1f, d6; 0x034D84 bne.w $337c8 */
    if ((uint16_t)r->d[2] > 0x76u) return leave(r, 0x0337C8u);         /* 0x034D88 cmpi.w #$76, d2; 0x034D8C bhi.w $337c8 */
    if ((uint16_t)r->d[2] > 0x71u) return leave(r, 0x03673Eu);         /* 0x034D90 cmpi.w #$71, d2; 0x034D94 bhi.w $3673e */
    if ((uint16_t)r->d[2] > 0x54u) return leave(r, 0x036714u);         /* 0x034D98 cmpi.w #$54, d2; 0x034D9C bhi.w $36714 */
    return leave(r, 0x036722u);                                        /* 0x034DA0 bra.w $36722 */
}
