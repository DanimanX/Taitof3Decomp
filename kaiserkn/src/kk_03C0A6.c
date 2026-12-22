/* ROM 0x03C0A6: AI handlers 0x03C0A6-0x03C185 (targets of the jump table 0x03BCAE), ending in 0x03B6E0 */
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

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x03C0A6u
        || pc == 0x03C0DAu
        || pc == 0x03C0F2u
        || pc == 0x03C10Au;
}

int Kk_03C0A6(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

dispatch:
    switch (r->pc) {
    case 0x03C0DAu: goto L_03C0DA;   /* other entry of this span */
    case 0x03C0F2u: goto L_03C0F2;   /* other entry of this span */
    case 0x03C10Au: goto L_03C10A;   /* other entry of this span */
    case 0x03C0F0u: goto L_03C0F0;
    case 0x03C108u: goto L_03C108;
    case 0x03C160u: goto L_03C160;
    case 0x03C174u: goto L_03C174;
    case 0x03C182u: goto L_03C182;
    default: goto L_03C0A6;
    }

L_03C0A6:
    push_long(m, r, 0x03C0AAu);                                        /* 0x03C0A6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x03C0AA andi.w #$ff, d0 */
    r->a[0] = 0x03BFCEu;                                               /* 0x03C0AE lea.l $3bfce(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x03C0B2 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x03C0B6 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x03C0B8 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x03C0BC move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03C0C0 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03C0C2 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x03C0C4 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x03C0C6 add.w d1, d1 */
L_03C0C8:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x03C0C8 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x03C0CC bcs.b $3c0d4 */
        r->a[0] += 0x24u;                                              /* 0x03C0CE lea.l $24(a0), a0 */
        goto L_03C0C8;                                                 /* 0x03C0D2 bra.b $3c0c8 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x03C0D4 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x03C0D8 jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_03C0DA:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C0DA tst.l d6; 0x03C0DC bpl.w $3b6e0 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C0E0 clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x03C0E4 move.b #$ff, $67(a2) */
    push_long(m, r, 0x03C0F0u);                                        /* 0x03C0EA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C0F0:
    goto L_03C0DA;                                                     /* 0x03C0F0 bra.b $3c0da */
L_03C0F2:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C0F2 tst.l d6; 0x03C0F4 bpl.w $3b6e0 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C0F8 clr.w $58(a2) */
    push_long(m, r, 0x03C102u);                                        /* 0x03C0FC jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03C108u);                                        /* 0x03C102 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C108:
    goto L_03C0F2;                                                     /* 0x03C108 bra.b $3c0f2 */
L_03C10A:
    r->d[0] = 4u;                                                      /* 0x03C10A moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x85u) {                                   /* 0x03C10C cmpi.w #$85, d2; 0x03C110 bls.b $3c116 */
        r->d[0] = 5u;                                                  /* 0x03C112 moveq #$5, d0 */
        goto L_03C120;                                                 /* 0x03C114 bra.b $3c120 */
    }
    if ((uint16_t)r->d[2] > 0x70u) goto L_03C162;                      /* 0x03C116 cmpi.w #$70, d2; 0x03C11A bhi.b $3c162 */
    r->d[0] = 6u;                                                      /* 0x03C11C moveq #$6, d0 */
    goto L_03C162;                                                     /* 0x03C11E bra.b $3c162 */
L_03C120:
    if ((int16_t)r->d[3] > 0x48) goto L_03C162;                        /* 0x03C120 cmpi.w #$48, d3; 0x03C124 bgt.b $3c162 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_03C162;         /* 0x03C126 tst.l $3c(a3); 0x03C12A bpl.b $3c162 */
L_03C12C:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C12C tst.l d6; 0x03C12E bpl.w $3b6e0 */
    if ((uint16_t)r->d[2] > 0x58u) {                                   /* 0x03C132 cmpi.w #$58, d2; 0x03C136 bls.b $3c150 */
        if ((uint16_t)r->d[2] < 0x7Eu) {                               /* 0x03C138 cmpi.w #$7e, d2; 0x03C13C bcc.b $3c150 */
            if ((int16_t)r->d[3] <= 0x18) goto L_03C178;               /* 0x03C13E cmpi.w #$18, d3; 0x03C142 ble.w $3c178 */
            if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03C2D0u); /* 0x03C146 cmpi.w #$6, $5c(a3); 0x03C14C beq.w $3c2d0 */
        }
    }
    push_long(m, r, 0x03C156u);                                        /* 0x03C150 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C156 clr.w $58(a2) */
    push_long(m, r, 0x03C160u);                                        /* 0x03C15A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C160:
    goto L_03C12C;                                                     /* 0x03C160 bra.b $3c12c */
L_03C162:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C162 swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                                /* 0x03C164 move.w #$22, d0 */
    r->d[1] = 0x800054u;                                               /* 0x03C168 move.l #$800054, d1 */
    push_long(m, r, 0x03C174u);                                        /* 0x03C16E jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C174:
    return leave(r, 0x03B6E0u);                                        /* 0x03C174 bra.w $3b6e0 */
L_03C178:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03C178 move.w #$1d, d0 */
    push_long(m, r, 0x03C182u);                                        /* 0x03C17C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C182:
    return leave(r, 0x03B6E0u);                                        /* 0x03C182 bra.w $3b6e0 */
}
