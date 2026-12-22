/* ROM 0x034EF8: AI reaction to a projectile: if Kk_034ED2 says it is close go to 0x034CF0; else wait (0x034BEA) until its 4-frame projection is within the threshold, then start the move of table 0x034634 through Kk_034FB6. Every captured path ends at the frame yield 0x000A86. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_034EF8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034F10u: goto L_034F10;   /* no reference in the ROM: the game never gets here */
    case 0x034F08u: goto L_034F08;
    case 0x034F2Au: goto L_034F2A;
    case 0x034F48u: goto L_034F48;
    default: goto L_034EF8;
    }

L_034EF8:
    push_long(m, r, 0x034EFEu);                                        /* 0x034EF8 jsr $34ed2.l */
    if (Kk_034ED2(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x034CF0u; return Kk_034CF0(m, r); } /* 0x034EFE beq.w $34cf0 */
    push_long(m, r, 0x034F08u);                                        /* 0x034F02 jsr $34bea.l */
    r->pc = 0x034BEAu;
    if (Kk_034BEA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034F08:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x034F08 beq.w $337c8 */
    goto L_034F1A;                                                     /* 0x034F0C bra.w $34f1a */
L_034F10:   /* dead code after the bra, run only by the injected capture */
    push_long(m, r, 0x034F16u);                                        /* 0x034F10 jsr $34ed2.l */
    if (Kk_034ED2(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x034CF0u; return Kk_034CF0(m, r); } /* 0x034F16 beq.w $34cf0 */
L_034F1A:
    r->d[0] = set_word(r->d[0], 4u);                                   /* 0x034F1A move.w #$4, d0 */
    r->a[0] = 0x034634u;                                               /* 0x034F1E lea.l $34634.l, a0 */
    push_long(m, r, 0x034F2Au);                                        /* 0x034F24 jsr $34fb6.l */
    r->pc = 0x034FB6u;
    if (Kk_034FB6(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034F2A:
    push_long(m, r, 0x034F2Eu);                                        /* 0x034F2A jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x0337C8u);            /* 0x034F2E btst.b #$0, d0; 0x034F32 beq.w $337c8 */
    if ((uint16_t)r->d[2] > 0x50u) return leave(r, 0x0337C8u);         /* 0x034F36 cmpi.w #$50, d2; 0x034F3A bhi.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x034F3E move.w #$1f, d0 */
    push_long(m, r, 0x034F48u);                                        /* 0x034F42 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034F48:
    return leave(r, 0x0337C8u);                                        /* 0x034F48 bra.w $337c8 */
}
