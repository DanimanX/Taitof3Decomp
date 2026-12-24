/* ROM 0x0329DC: AI handlers 0x0329DC-0x032A63 (bmi 0329E6), ending in 0x030FBC */
/* DATA 0x0329D6-0x0329DB: command record (move 0x38, limits 0x80 and 0x40), loaded by lea.l at 0x032992 and read as (a0), 2(a0), 4(a0) */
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

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_0329D6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0329DCu: goto L_0329DC;
    case 0x032A46u: goto L_032A46;
    case 0x032A22u: goto L_032A22;
    case 0x032A42u: goto L_032A42;
    case 0x032A50u: goto L_032A50;
    default: goto L_0329D6;
    }

L_0329D6:
L_0329DC:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0329DC clr.w $138(a2) */
    push_long(m, r, 0x0329E6u);                                        /* 0x0329E0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x0329E6 bmi.w $329f4 */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x0329EA move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x0329F0 bra.w $30fbc */
    }
    if ((uint16_t)r->d[2] > 0x80u) goto L_032A46;                      /* 0x0329F4 cmpi.w #$80, d2; 0x0329F8 bhi.b $32a46 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_032A46;         /* 0x0329FA tst.l $3c(a3); 0x0329FE bpl.b $32a46 */
    push_long(m, r, 0x032A04u);                                        /* 0x032A00 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) goto L_032A46;                         /* 0x032A04 btst.b #$0, d0; 0x032A08 beq.w $32a46 */
    r->a[0] = 0x032A70u;                                               /* 0x032A0C lea.l $32a70.l, a0 */
L_032A12:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032A12 clr.w $58(a2) */
    push_long(m, r, 0x032A1Cu);                                        /* 0x032A16 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x032A22u);                                        /* 0x032A1C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032A22:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x032A22 btst.b #$1d, d6; 0x032A26 beq.w $30fbc */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_032A12;      /* 0x032A2A cmp.w $2(a0), d2; 0x032A2E bhi.w $32a12 */
    if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_032A12;      /* 0x032A32 cmp.w $4(a0), d3; 0x032A36 bhi.w $32a12 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x032A3A move.w (a0), d0 */
    push_long(m, r, 0x032A42u);                                        /* 0x032A3C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032A42:
    return leave(r, 0x030FBCu);                                        /* 0x032A42 bra.w $30fbc */
L_032A46:
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x032A46 move.w #$3d, d0 */
    push_long(m, r, 0x032A50u);                                        /* 0x032A4A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032A50:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x032A50 btst.b #$1f, d6; 0x032A54 beq.w $30fbc */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x032A58 btst.b #$1d, d6; 0x032A5C beq.w $30fbc */
    goto L_032A46;                                                     /* 0x032A60 bra.w $32a46 */
}
