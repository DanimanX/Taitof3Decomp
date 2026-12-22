/* ROM 0x036996: roll non-zero 2-bit PRNG count, check approach range 0x70 via Kk_02AC2E, check Kk_02AE04 and D6 flags (or A3+0x1A / A2+1 guard), and exit to 0x0367D6. */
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

/* ROM 0x02ABB0: walk forward/backward until |dx| reaches D0.w; up to its first yield. */
static int s_02ABB0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d2w = (uint16_t)r->d[2];
    if (d2w == d0w) return Kk_02A516(m, r);                            /* 0x02ABB0 cmp.w d0, d2; 0x02ABB4 beq.w $2a516 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02ABB8 / 0x02ABEC swap d0 */
    push_long(m, r, r->d[0]);                                          /* 0x02ABBA / 0x02ABEE move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, d2w > d0w ? 1u : 2u);                     /* 0x02ABF0 move.w #$1, $58(a2) / 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, d2w > d0w ? 0x02ABFAu : 0x02ABC6u);                /* 0x02ABF6 / 0x02ABC2 jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02AC2E: done (D0 = -1) when |D2.w| <= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC2E tst.w d2; 0x02AC32 neg.w d2 */
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC34 cmp.w d0, d2; 0x02AC36 bls.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC3A bra.w $2abb0 */
}

int Kk_036996(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0369B6u: goto L_0369B6;
    case 0x0369D6u: goto L_0369D6;
    case 0x036A04u: goto L_036A04;
    case 0x036AD2u: goto L_036AD2;
    default: goto L_036996;
    }

L_036996:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_036AA4;                 /* 0x036996 tst.w $1a(a3); 0x03699A bne.w $36aa4 */
    push_long(m, r, 0x0369A2u);                                        /* 0x03699E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0369A2 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_036996;                        /* 0x0369A6 beq.b $36996 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x0369A8 lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0369AA swap d0 */
    r->d[0] = set_word(r->d[0], 0x70u);                                /* 0x0369AC move.w #$70, d0 */
    push_long(m, r, 0x0369B6u);                                        /* 0x0369B0 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0369B6:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0367D6u);                /* 0x0369B6 beq.w $367d6 */
L_0369BA:
    if ((r->d[6] & 0x20000000u) != 0u) goto L_0369E0;                  /* 0x0369BA btst.b #$1d, d6; 0x0369BE bne.b $369e0 */
    push_long(m, r, 0x0369C4u);                                        /* 0x0369C0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_0369E0;                           /* 0x0369C4 bmi.b $369e0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x0369C6 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x0369CA add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x036A08u + (uint32_t)(int16_t)r->d[0])); /* 0x0369CC move.w $36a08(pc, d0.w), d0 */
    push_long(m, r, 0x0369D6u);                                        /* 0x0369D0 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_0369D6:
    push_long(m, r, 0x0369DAu);                                        /* 0x0369D6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_0369BA;                           /* 0x0369DA bmi.b $369ba */
    return leave(r, 0x0367D6u);                                        /* 0x0369DC bra.w $367d6 */
L_0369E0:
    push_long(m, r, 0x0369E6u);                                        /* 0x0369E0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0367D6u);           /* 0x0369E6 beq.w $367d6 */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0367D6u);     /* 0x0369EA btst.b #$1d, d6; 0x0369EE beq.w $367d6 */
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x0367D6u);      /* 0x0369F2 btst.b #$1a, d6; 0x0369F6 bne.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x0369FA move.w #$33, d0 */
    push_long(m, r, 0x036A04u);                                        /* 0x0369FE jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_036A04:
    return leave(r, 0x0367D6u);                                        /* 0x036A04 bra.w $367d6 */
L_036AA4:
    if ((uint16_t)r->d[2] >= 0x80u) return leave(r, 0x03697Au);        /* 0x036AA4 cmpi.w #$80, d2; 0x036AA8 bcc.w $3697a */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x036AAC move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x036AB0 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) return leave(r, 0x0367D6u);            /* 0x036AB4 bne.w $367d6 */
    r->d[0] = 0x22u;                                                   /* 0x036AB8 moveq #$22, d0 */
    r->d[0] = r->d[0] | 0x60000u;                                      /* 0x036ABA ori.l #$60000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x036AC0 move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                               /* 0x036AC6 move.l #$740048, d4 */
    push_long(m, r, 0x036AD2u);                                        /* 0x036ACC jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_036AD2:
    return leave(r, 0x0367D6u);                                        /* 0x036AD2 bra.w $367d6 */
}
