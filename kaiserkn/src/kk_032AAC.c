/* ROM 0x032AAC: AI handlers 0x032AAC-0x032B7F (bcs 032A92), ending in 0x030FBC, 0x032C1A */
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

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x032AACu
        || pc == 0x032AECu
        || pc == 0x032B02u
        || pc == 0x032B4Eu;
}

int Kk_032AAC(const f3mem_t *m, f3regs_t *r)
{
dispatch:
    switch (r->pc) {
    case 0x032AECu: goto L_032AEC;   /* other entry of this span */
    case 0x032B02u: goto L_032B02;   /* other entry of this span */
    case 0x032B4Eu: goto L_032B4E;   /* other entry of this span */
    case 0x032ABCu: goto L_032ABC;
    case 0x032AE8u: goto L_032AE8;
    case 0x032AF8u: goto L_032AF8;
    case 0x032B2Au: goto L_032B2A;
    case 0x032B46u: goto L_032B46;
    default: goto L_032AAC;
    }

L_032AAC:
    push_long(m, r, 0x032AB2u);                                        /* 0x032AAC jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032AB2 clr.w $58(a2) */
    push_long(m, r, 0x032ABCu);                                        /* 0x032AB6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032ABC:
    if ((r->d[6] & 0x20000000u) != 0u) goto L_032AAC;                  /* 0x032ABC btst.b #$1d, d6; 0x032AC0 bne.b $32aac */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x030FBCu);         /* 0x032AC2 cmpi.w #$60, d2; 0x032AC6 bhi.w $30fbc */
    r->d[0] = 0xFBFB0000u;                                             /* 0x032ACA move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x032AD0 btst.b #$0, $d(a2); 0x032AD6 beq.b $32ade */
        r->d[0] = 0xF7F70000u;                                         /* 0x032AD8 move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x032ADE move.w #$8, d0 */
    push_long(m, r, 0x032AE8u);                                        /* 0x032AE2 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032AE8:
    return leave(r, 0x030FBCu);                                        /* 0x032AE8 bra.w $30fbc */
L_032AEC:
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                   /* 0x032AEC move.w #$1b, $58(a2) */
    push_long(m, r, 0x032AF8u);                                        /* 0x032AF2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032AF8:
    if ((r->d[6] & 0x20000000u) != 0u) goto L_032AEC;                  /* 0x032AF8 btst.b #$1d, d6; 0x032AFC bne.b $32aec */
    return leave(r, 0x030FBCu);                                        /* 0x032AFE bra.w $30fbc */
L_032B02:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032B02 clr.w $138(a2) */
    push_long(m, r, 0x032B0Cu);                                        /* 0x032B06 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x032B0C bmi.w $32b1a */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032B10 move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032B16 bra.w $30fbc */
    }
L_032B1A:
    push_long(m, r, 0x032B20u);                                        /* 0x032B1A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032B20 clr.w $58(a2) */
    push_long(m, r, 0x032B2Au);                                        /* 0x032B24 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032B2A:
    if ((uint16_t)r->d[2] >= 0x70u) {                                  /* 0x032B2A cmpi.w #$70, d2; 0x032B2E bcs.w $32b3c */
        if ((r->d[6] & 0x20000000u) != 0u) goto L_032B1A;              /* 0x032B32 btst.b #$1d, d6; 0x032B36 bne.b $32b1a */
        return leave(r, 0x030FBCu);                                    /* 0x032B38 bra.w $30fbc */
    }
    r->d[0] = set_word(r->d[0], 0x3Au);                                /* 0x032B3C move.w #$3a, d0 */
    push_long(m, r, 0x032B46u);                                        /* 0x032B40 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032B46:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032B46 clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x032B4A bra.w $30fbc */
L_032B4E:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032B4E clr.w $138(a2) */
    push_long(m, r, 0x032B58u);                                        /* 0x032B52 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x032B58 bmi.w $32b66 */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032B5C move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032B62 bra.w $30fbc */
    }
    if ((uint16_t)r->d[2] > 0xB8u) return leave(r, 0x032C1Au);         /* 0x032B66 cmpi.w #$b8, d2; 0x032B6A bhi.w $32c1a */
    push_long(m, r, 0x032B72u);                                        /* 0x032B6E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x032B72 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x032B76 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x032B78 add.w d0, d0 */
    r->a[0] = rd32(m, 0x032B80u + (uint32_t)(int16_t)r->d[0]);         /* 0x032B7A movea.l $32b80(pc, d0.w), a0 */
    r->pc = r->a[0];                                                   /* 0x032B7E jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
}
