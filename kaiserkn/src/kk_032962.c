/* ROM 0x032968: AI handlers 0x032968-0x0329CF (bmi 032972), ending in 0x030FBC, 0x032A46 */
/* DATA 0x032962-0x032967: command record (move 0x38, limits 0x80 and 0x40), loaded by lea.l at 0x03291A and read as (a0), 2(a0), 4(a0) */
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

int Kk_032962(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032968u: goto L_032968;
    case 0x0329ACu: goto L_0329AC;
    case 0x0329CCu: goto L_0329CC;
    default: goto L_032962;
    }

L_032962:
L_032968:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032968 clr.w $138(a2) */
    push_long(m, r, 0x032972u);                                        /* 0x03296C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x032972 bmi.w $32980 */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032976 move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x03297C bra.w $30fbc */
    }
    if ((uint16_t)r->d[2] >= 0x85u) {                                  /* 0x032980 cmpi.w #$85, d2; 0x032984 bcs.w $32992 */
        r->a[0] = 0x0329D0u;                                           /* 0x032988 lea.l $329d0.l, a0 */
        return leave(r, 0x032A46u);                                    /* 0x03298E bra.w $32a46 */
    }
    r->a[0] = 0x0329D6u;                                               /* 0x032992 lea.l $329d6.l, a0 */
    goto L_03299C;                                                     /* 0x032998 bra.w $3299c */
L_03299C:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03299C clr.w $58(a2) */
    push_long(m, r, 0x0329A6u);                                        /* 0x0329A0 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x0329ACu);                                        /* 0x0329A6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0329AC:
    if ((r->d[6] & 0x20u) == 0u) return leave(r, 0x030FBCu);           /* 0x0329AC btst.b #$5, d6; 0x0329B0 beq.w $30fbc */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_03299C;      /* 0x0329B4 cmp.w $2(a0), d2; 0x0329B8 bhi.w $3299c */
    if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_03299C;      /* 0x0329BC cmp.w $4(a0), d3; 0x0329C0 bhi.w $3299c */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0329C4 move.w (a0), d0 */
    push_long(m, r, 0x0329CCu);                                        /* 0x0329C6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0329CC:
    return leave(r, 0x030FBCu);                                        /* 0x0329CC bra.w $30fbc */
}
