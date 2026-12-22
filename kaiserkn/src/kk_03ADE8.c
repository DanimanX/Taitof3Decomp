/* ROM 0x03ADE8: AI handlers 0x03ADE8-0x03AE2D (reached by targets of the weight table 0x0x03ACB0), ending in 0x03A03E, 0x03AE5E */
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

int Kk_03ADE8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03ADFAu: goto L_03ADFA;
    case 0x03AE2Cu: goto L_03AE2C;
    default: goto L_03ADE8;
    }

L_03ADE8:
    r->d[0] = 0u;                                                      /* 0x03ADE8 moveq #$0, d0 */
    push_long(m, r, 0x03ADEEu);                                        /* 0x03ADEA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03ADEE andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 2u));             /* 0x03ADF2 addq.w #$2, d0 */
    push_long(m, r, 0x03ADFAu);                                        /* 0x03ADF4 jsr $2ad9e.l */
    return leave(r, 0x02AD9Eu);
L_03ADFA:
    if ((int16_t)r->d[0] > 0x50) {                                     /* 0x03ADFA cmpi.w #$50, d0; 0x03ADFE ble.b $3ae0c */
        if ((int16_t)r->d[1] > 0x40) return leave(r, 0x03AE5Eu);       /* 0x03AE00 cmpi.w #$40, d1; 0x03AE04 bgt.b $3ae5e */
        if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) return leave(r, 0x03AE5Eu); /* 0x03AE06 tst.l $3c(a3); 0x03AE0A bpl.b $3ae5e */
    }
L_03AE0C:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x03A03Eu);     /* 0x03AE0C btst.b #$1f, d6; 0x03AE10 beq.w $3a03e */
    if ((r->d[6] & 0x20000000u) != 0u) return leave(r, 0x03A03Eu);     /* 0x03AE14 btst.b #$1d, d6; 0x03AE18 bne.w $3a03e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03AE1C clr.w $58(a2) */
    push_long(m, r, 0x03AE26u);                                        /* 0x03AE20 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03AE2Cu);                                        /* 0x03AE26 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AE2C:
    goto L_03AE0C;                                                     /* 0x03AE2C bra.b $3ae0c */
}
