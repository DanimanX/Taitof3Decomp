/* ROM 0x0336E4: AI handlers 0x0336E4-0x033721 (bra 032D32), ending in 0x030FBC, 0x032A46, 0x03374C */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0336E4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0336EEu: goto L_0336EE;   /* other entry of this span */
    case 0x03370Cu: goto L_03370C;   /* other entry of this span */
    case 0x0336F8u: goto L_0336F8;
    case 0x033716u: goto L_033716;
    default: goto L_0336E4;
    }

L_0336E4:
    r->a[0] = 0x031F64u;                                               /* 0x0336E4 lea.l $31f64.l, a0 */
    return leave(r, 0x03374Cu);                                        /* 0x0336EA bra.w $3374c */
L_0336EE:
    r->d[0] = set_word(r->d[0], 0x41u);                                /* 0x0336EE move.w #$41, d0 */
    push_long(m, r, 0x0336F8u);                                        /* 0x0336F2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0336F8:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x0336F8 btst.b #$1f, d6; 0x0336FC beq.w $30fbc */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x033700 btst.b #$1d, d6; 0x033704 beq.w $30fbc */
    return leave(r, 0x032A46u);                                        /* 0x033708 bra.w $32a46 */
L_03370C:
    r->d[0] = set_word(r->d[0], 0x41u);                                /* 0x03370C move.w #$41, d0 */
    push_long(m, r, 0x033716u);                                        /* 0x033710 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033716:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x033716 btst.b #$1d, d6; 0x03371A beq.w $30fbc */
    return leave(r, 0x032A46u);                                        /* 0x03371E bra.w $32a46 */
}
