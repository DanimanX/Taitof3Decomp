/* ROM 0x03B0F0: AI handlers 0x03B0F0-0x03B169 (reached by call 0x03B0F0), ending in 0x03A03E, 0x03A5CC, 0x03A636 */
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

int Kk_03B0F0(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03B0F6u: goto L_03B0F6;
    case 0x03B0FEu: goto L_03B0FE;
    case 0x03B102u: goto L_03B102;
    case 0x03B12Eu: goto L_03B12E;
    case 0x03B14Cu: goto L_03B14C;
    case 0x03B168u: goto L_03B168;
    default: goto L_03B0F0;
    }

L_03B0F0:
    push_long(m, r, 0x03B0F6u);                                        /* 0x03B0F0 jsr $39fda.l */
    return leave(r, 0x039FDAu);
L_03B0F6:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B692u);                /* 0x03B0F6 beq.w $3b692 */
    push_long(m, r, 0x03B0FEu);                                        /* 0x03B0FA jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B0FE:
    push_long(m, r, 0x03B102u);                                        /* 0x03B0FE jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B102:
    push_long(m, r, 0x03B106u);                                        /* 0x03B102 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x6666u;                              /* 0x03B106 subi.w #$6666, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x6666u));
    if (borrow) goto L_03B130;                                         /* 0x03B10A bcs.b $3b130 */
    borrow = (uint16_t)r->d[0] < 0x6666u;                              /* 0x03B10C subi.w #$6666, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x6666u));
    if (borrow) goto L_03B14E;                                         /* 0x03B110 bcs.b $3b14e */
L_03B112:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x03A03Eu);    /* 0x03B112 cmpi.w #$4, $5c(a3); 0x03B118 bne.w $3a03e */
    if ((uint16_t)r->d[2] <= 0x48u) return leave(r, 0x03A5CCu);        /* 0x03B11C cmpi.w #$48, d2; 0x03B120 bls.w $3a5cc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B124 clr.w $58(a2) */
    push_long(m, r, 0x03B12Eu);                                        /* 0x03B128 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B12E:
    goto L_03B112;                                                     /* 0x03B12E bra.b $3b112 */
L_03B130:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x03A03Eu);    /* 0x03B130 cmpi.w #$4, $5c(a3); 0x03B136 bne.w $3a03e */
    if ((uint16_t)r->d[2] <= 0x60u) return leave(r, 0x03A636u);        /* 0x03B13A cmpi.w #$60, d2; 0x03B13E bls.w $3a636 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B142 clr.w $58(a2) */
    push_long(m, r, 0x03B14Cu);                                        /* 0x03B146 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B14C:
    goto L_03B130;                                                     /* 0x03B14C bra.b $3b130 */
L_03B14E:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x03A03Eu);    /* 0x03B14E cmpi.w #$4, $5c(a3); 0x03B154 bne.w $3a03e */
    push_long(m, r, 0x03B15Cu);                                        /* 0x03B158 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 3u);                                      /* 0x03B15C move.w #$3, $58(a2) */
    push_long(m, r, 0x03B168u);                                        /* 0x03B162 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B168:
    goto L_03B14E;                                                     /* 0x03B168 bra.b $3b14e */
}
