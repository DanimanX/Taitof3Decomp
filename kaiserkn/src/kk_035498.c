/* ROM 0x035498: AI handlers 0x035498-0x0354B3 (ptr targets of the jump table 0x03540E), ending in 0x03541E */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035498(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0354B0u: goto L_0354B0;
    default: goto L_035498;
    }

L_035498:
    r->a[0] = 0x03463Au;                                               /* 0x035498 lea.l $3463a.l, a0 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x03549E move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0354A2 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0354A4 move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x0354A6 move.l $2(a0), d1 */
    push_long(m, r, 0x0354B0u);                                        /* 0x0354AA jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0354B0:
    return leave(r, 0x03541Eu);                                        /* 0x0354B0 bra.w $3541e */
}
