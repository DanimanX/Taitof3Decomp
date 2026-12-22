/* ROM 0x03AA94: AI handlers 0x03AA94-0x03AC0D (reached by call 0x03AA94), ending in 0x02A9E0, 0x03A03E, 0x03A640 */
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

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x03AA94u
        || pc == 0x03AAC6u
        || pc == 0x03AAF8u
        || pc == 0x03AB2Au
        || pc == 0x03ABC8u;
}

int Kk_03AA94(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

dispatch:
    switch (r->pc) {
    case 0x03AAC6u: goto L_03AAC6;   /* other entry of this span */
    case 0x03AAF8u: goto L_03AAF8;   /* other entry of this span */
    case 0x03AB2Au: goto L_03AB2A;   /* other entry of this span */
    case 0x03ABC8u: goto L_03ABC8;   /* other entry of this span */
    case 0x03AAF6u: goto L_03AAF6;
    case 0x03AB28u: goto L_03AB28;
    case 0x03AB40u: goto L_03AB40;
    case 0x03AB78u: goto L_03AB78;
    case 0x03AB86u: goto L_03AB86;
    case 0x03AB92u: goto L_03AB92;
    case 0x03AB9Eu: goto L_03AB9E;
    case 0x03ABA4u: goto L_03ABA4;
    case 0x03ABC4u: goto L_03ABC4;
    case 0x03AC04u: goto L_03AC04;
    case 0x03AC0Au: goto L_03AC0A;
    default: goto L_03AA94;
    }

L_03AA94:
    push_long(m, r, 0x03AA98u);                                        /* 0x03AA94 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x03AA98 andi.w #$ff, d0 */
    r->a[0] = 0x03A9E0u;                                               /* 0x03AA9C lea.l $3a9e0(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x03AAA0 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x03AAA4 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x03AAA6 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x03AAAA move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03AAAE add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03AAB0 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x03AAB2 add.w d4, d1 */
L_03AAB4:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1] * 2u); /* 0x03AAB4 sub.w (a0, d1.w * 2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1] * 2u)));
    if (!borrow) {                                                     /* 0x03AAB8 bcs.b $3aac0 */
        r->a[0] += 0x24u;                                              /* 0x03AABA lea.l $24(a0), a0 */
        goto L_03AAB4;                                                 /* 0x03AABE bra.b $3aab4 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x03AAC0 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x03AAC4 jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_03AAC6:
    push_long(m, r, 0x03AACCu);                                        /* 0x03AAC6 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= -0x50) return leave(r, 0x03A03Eu);         /* 0x03AACC cmpi.w #$ffb0, d0; 0x03AAD0 ble.w $3a03e */
    if ((int16_t)r->d[0] >= 0x1000) return leave(r, 0x03A03Eu);        /* 0x03AAD4 cmpi.w #$1000, d0; 0x03AAD8 bge.w $3a03e */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x03AADC move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03AAE0 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x03AAE4 beq.b $3aaea */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x03AAE6 clr.w $58(a2) */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x03AAEA move.b #$ff, $67(a2) */
    push_long(m, r, 0x03AAF6u);                                        /* 0x03AAF0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AAF6:
    goto L_03AAC6;                                                     /* 0x03AAF6 bra.b $3aac6 */
L_03AAF8:
    push_long(m, r, 0x03AAFEu);                                        /* 0x03AAF8 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= -0x50) return leave(r, 0x03A03Eu);         /* 0x03AAFE cmpi.w #$ffb0, d0; 0x03AB02 ble.w $3a03e */
    if ((int16_t)r->d[0] >= 0x1000) return leave(r, 0x03A03Eu);        /* 0x03AB06 cmpi.w #$1000, d0; 0x03AB0A bge.w $3a03e */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x03AB0E move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03AB12 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x03AB16 beq.b $3ab1c */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x03AB18 clr.w $58(a2) */
    }
    push_long(m, r, 0x03AB22u);                                        /* 0x03AB1C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03AB28u);                                        /* 0x03AB22 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AB28:
    goto L_03AAF8;                                                     /* 0x03AB28 bra.b $3aaf8 */
L_03AB2A:
    if (rd16(m, r->a[3] + 0x56u) != 0xAu) goto L_03AB44;               /* 0x03AB2A cmpi.w #$a, $56(a3); 0x03AB30 bne.b $3ab44 */
    push_long(m, r, 0x03AB36u);                                        /* 0x03AB32 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] >= 0x8000u) goto L_03AB44;                   /* 0x03AB36 cmpi.w #$8000, d0; 0x03AB3A bcc.b $3ab44 */
    push_long(m, r, 0x03AB40u);                                        /* 0x03AB3C jsr $3a5ea(pc) */
    return leave(r, 0x03A5EAu);
L_03AB40:
    if ((r->sr & 4u) == 0u) return leave(r, 0x03A640u);                /* 0x03AB40 bne.w $3a640 */
L_03AB44:
    push_long(m, r, 0x03AB4Au);                                        /* 0x03AB44 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03AB4A move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[0]);                    /* 0x03AB4C move.w d0, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x03AB4E subq.w #$4, d5 */
L_03AB50:
    push_long(m, r, 0x03AB56u);                                        /* 0x03AB50 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= -0x50) return leave(r, 0x03A03Eu);         /* 0x03AB56 cmpi.w #$ffb0, d0; 0x03AB5A ble.w $3a03e */
    if ((int16_t)r->d[0] >= 0x1000) return leave(r, 0x03A03Eu);        /* 0x03AB5E cmpi.w #$1000, d0; 0x03AB62 bge.w $3a03e */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) goto L_03AAF8;           /* 0x03AB66 cmp.w d5, d0; 0x03AB68 ble.b $3aaf8 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_03AB7A;           /* 0x03AB6A cmp.w d4, d0; 0x03AB6C ble.b $3ab7a */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03AB6E clr.w $58(a2) */
    push_long(m, r, 0x03AB78u);                                        /* 0x03AB72 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AB78:
    goto L_03AB50;                                                     /* 0x03AB78 bra.b $3ab50 */
L_03AB7A:
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_03AB96;               /* 0x03AB7A cmpi.w #$a, $56(a3); 0x03AB80 beq.b $3ab96 */
    push_long(m, r, 0x03AB86u);                                        /* 0x03AB82 jsr $3a526(pc) */
    return leave(r, 0x03A526u);
L_03AB86:
    if ((uint16_t)r->d[2] > 0x4Cu) return leave(r, 0x03A03Eu);         /* 0x03AB86 cmpi.w #$4c, d2; 0x03AB8A bhi.w $3a03e */
    push_long(m, r, 0x03AB92u);                                        /* 0x03AB8E jsr $3a668(pc) */
    return leave(r, 0x03A668u);
L_03AB92:
    return leave(r, 0x03A03Eu);                                        /* 0x03AB92 bra.w $3a03e */
L_03AB96:
    r->d[0] = 4u;                                                      /* 0x03AB96 moveq #$4, d0 */
    push_long(m, r, 0x03AB9Eu);                                        /* 0x03AB98 jsr $2aa22.l */
    return s_02AA22(m, r);
L_03AB9E:
    push_long(m, r, 0x03ABA4u);                                        /* 0x03AB9E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03ABA4:
    if ((r->d[7] & 0x80000000u) == 0u) return leave(r, 0x03A03Eu);     /* 0x03ABA4 btst.b #$1f, d7; 0x03ABA8 beq.w $3a03e */
    if (rd16(m, r->a[3] + 0x5Cu) != 9u) {                              /* 0x03ABAC cmpi.w #$9, $5c(a3); 0x03ABB2 beq.b $3abba */
        if ((uint16_t)r->d[2] > 0x70u) goto L_03AB9E;                  /* 0x03ABB4 cmpi.w #$70, d2; 0x03ABB8 bhi.b $3ab9e */
    }
    r->d[0] = set_word(r->d[0], 0x13u);                                /* 0x03ABBA move.w #$13, d0 */
    push_long(m, r, 0x03ABC4u);                                        /* 0x03ABBE jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03ABC4:
    return leave(r, 0x03A03Eu);                                        /* 0x03ABC4 bra.w $3a03e */
L_03ABC8:
    push_long(m, r, 0x03ABCEu);                                        /* 0x03ABC8 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03ABCE move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x10u));          /* 0x03ABD0 addi.w #$10, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x03ABD4 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x03ABD6 subq.w #$4, d5 */
L_03ABD8:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x03ABD8 tst.b ([$2c, a3], $1); 0x03ABE0 bmi.b $3abee */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x03A03Eu); /* 0x03ABE2 tst.b ([$30, a3], $1); 0x03ABEA bpl.w $3a03e */
    }
    push_long(m, r, 0x03ABF4u);                                        /* 0x03ABEE jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) goto L_03AAF8;           /* 0x03ABF4 cmp.w d5, d0; 0x03ABF6 ble.w $3aaf8 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_03AC06;           /* 0x03ABFA cmp.w d4, d0; 0x03ABFC ble.b $3ac06 */
    push_long(m, r, 0x03AC04u);                                        /* 0x03ABFE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AC04:
    goto L_03ABD8;                                                     /* 0x03AC04 bra.b $3abd8 */
L_03AC06:
    push_long(m, r, 0x03AC0Au);                                        /* 0x03AC06 jsr $3a548(pc) */
    return leave(r, 0x03A548u);
L_03AC0A:
    return leave(r, 0x03A03Eu);                                        /* 0x03AC0A bra.w $3a03e */
}
