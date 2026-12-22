/* ROM 0x031D82: AI handlers 0x031D82-0x031DAB (reached by call 0x031D88), ending in 0x030FBC, 0x032C46 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_031D82(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031D8Eu: goto L_031D8E;
    case 0x031DA8u: goto L_031DA8;
    default: goto L_031D82;
    }

L_031D82:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x031D82 move.w #$1, $58(a2) */
    push_long(m, r, 0x031D8Eu);                                        /* 0x031D88 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_031D8E:
    if ((r->d[6] & 0x80000000u) != 0u) goto L_031D82;                  /* 0x031D8E btst.b #$1f, d6; 0x031D92 bne.w $31d82 */
    if ((uint16_t)r->d[2] < 0x42u) return leave(r, 0x032C46u);         /* 0x031D96 cmpi.w #$42, d2; 0x031D9A bcs.w $32c46 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x031D9E move.w #$9, d0 */
    push_long(m, r, 0x031DA8u);                                        /* 0x031DA2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031DA8:
    return leave(r, 0x030FBCu);                                        /* 0x031DA8 bra.w $30fbc */
}
