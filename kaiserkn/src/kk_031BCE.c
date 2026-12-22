/* ROM 0x031BCE: AI handlers 0x031BCE-0x031C13 (targets of the weight table 0x03137A), ending in 0x030FBC, 0x030FFC */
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

int Kk_031BCE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031BE6u: goto L_031BE6;   /* other entry of this span */
    case 0x031BE4u: goto L_031BE4;
    case 0x031BF6u: goto L_031BF6;
    default: goto L_031BCE;
    }

L_031BCE:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x031BCE clr.w $58(a2) */
L_031BD2:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x030FBCu);             /* 0x031BD2 tst.l d6; 0x031BD4 bpl.w $30fbc */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x031BD8 move.b #$ff, $67(a2) */
    push_long(m, r, 0x031BE4u);                                        /* 0x031BDE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_031BE4:
    goto L_031BD2;                                                     /* 0x031BE4 bra.b $31bd2 */
L_031BE6:
    push_long(m, r, 0x031BECu);                                        /* 0x031BE6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x031BEC clr.w $58(a2) */
    push_long(m, r, 0x031BF6u);                                        /* 0x031BF0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_031BF6:
    push_long(m, r, 0x031BFCu);                                        /* 0x031BF6 jsr $3124a.l */
    if (Kk_03124A(m, r) < 0) return -1;
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031BFC tst.b d0; 0x031BFE beq.w $30ffc */
    if ((r->d[6] & 0x80000000u) != 0u) {                               /* 0x031C02 btst.b #$1f, d6; 0x031C06 beq.b $31c0c */
        goto L_031BE6;                                                 /* 0x031C08 bra.w $31be6 */
    }
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x031C0C clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x031C10 bra.w $30fbc */
}
