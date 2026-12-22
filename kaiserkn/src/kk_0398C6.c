/* ROM 0x0398C6: AI handlers 0x0398C6-0x0399B1 (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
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
    return pc == 0x0398C6u
        || pc == 0x0398FAu
        || pc == 0x039912u
        || pc == 0x03992Au;
}

int Kk_0398C6(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

dispatch:
    switch (r->pc) {
    case 0x0398FAu: goto L_0398FA;   /* other entry of this span */
    case 0x039912u: goto L_039912;   /* other entry of this span */
    case 0x03992Au: goto L_03992A;   /* other entry of this span */
    case 0x039910u: goto L_039910;
    case 0x039928u: goto L_039928;
    case 0x03997Eu: goto L_03997E;
    case 0x0399A0u: goto L_0399A0;
    case 0x0399AEu: goto L_0399AE;
    default: goto L_0398C6;
    }

L_0398C6:
    push_long(m, r, 0x0398CAu);                                        /* 0x0398C6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x0398CA andi.w #$ff, d0 */
    r->a[0] = 0x0397EEu;                                               /* 0x0398CE lea.l $397ee(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x0398D2 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x0398D6 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x0398D8 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x0398DC move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x0398E0 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x0398E2 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x0398E4 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x0398E6 add.w d1, d1 */
L_0398E8:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x0398E8 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x0398EC bcs.b $398f4 */
        r->a[0] += 0x24u;                                              /* 0x0398EE lea.l $24(a0), a0 */
        goto L_0398E8;                                                 /* 0x0398F2 bra.b $398e8 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x0398F4 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x0398F8 jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_0398FA:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x0398FA tst.l d6; 0x0398FC bpl.w $38eba */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039900 clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x039904 move.b #$ff, $67(a2) */
    push_long(m, r, 0x039910u);                                        /* 0x03990A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039910:
    goto L_0398FA;                                                     /* 0x039910 bra.b $398fa */
L_039912:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x039912 tst.l d6; 0x039914 bpl.w $38eba */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039918 clr.w $58(a2) */
    push_long(m, r, 0x039922u);                                        /* 0x03991C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x039928u);                                        /* 0x039922 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039928:
    goto L_039912;                                                     /* 0x039928 bra.b $39912 */
L_03992A:
    r->d[0] = 4u;                                                      /* 0x03992A moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x85u) {                                   /* 0x03992C cmpi.w #$85, d2; 0x039930 bls.b $39934 */
        r->d[0] = 5u;                                                  /* 0x039932 moveq #$5, d0 */
    }
    if ((int16_t)r->d[3] > 0x48) goto L_039980;                        /* 0x039934 cmpi.w #$48, d3; 0x039938 bgt.b $39980 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_039980;         /* 0x03993A tst.l $3c(a3); 0x03993E bpl.b $39980 */
L_039940:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x039940 tst.l d6; 0x039942 bpl.w $38eba */
    if ((uint16_t)r->d[2] > 0x58u) {                                   /* 0x039946 cmpi.w #$58, d2; 0x03994A bls.b $3996e */
        if ((uint16_t)r->d[2] < 0x7Eu) {                               /* 0x03994C cmpi.w #$7e, d2; 0x039950 bcc.b $3996e */
            if ((int16_t)r->d[3] <= 0x20) goto L_0399A4;               /* 0x039952 cmpi.w #$20, d3; 0x039956 ble.w $399a4 */
            if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x039ADAu); /* 0x03995A cmpi.w #$6, $5c(a3); 0x039960 beq.w $39ada */
            if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x039E80u); /* 0x039964 cmpi.w #$b, $5c(a3); 0x03996A beq.w $39e80 */
        }
    }
    push_long(m, r, 0x039974u);                                        /* 0x03996E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039974 clr.w $58(a2) */
    push_long(m, r, 0x03997Eu);                                        /* 0x039978 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03997E:
    goto L_039940;                                                     /* 0x03997E bra.b $39940 */
L_039980:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039980 swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                                /* 0x039982 move.w #$22, d0 */
    r->d[1] = r->d[0];                                                 /* 0x039986 move.l d0, d1 */
    push_long(m, r, 0x03998Cu);                                        /* 0x039988 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x03998C andi.l #$1, d0 */
    r->d[0] = r->d[0] | r->d[1];                                       /* 0x039992 or.l d1, d0 */
    r->d[1] = 0x800054u;                                               /* 0x039994 move.l #$800054, d1 */
    push_long(m, r, 0x0399A0u);                                        /* 0x03999A jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0399A0:
    return leave(r, 0x038EBAu);                                        /* 0x0399A0 bra.w $38eba */
L_0399A4:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x0399A4 move.w #$2e, d0 */
    push_long(m, r, 0x0399AEu);                                        /* 0x0399A8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0399AE:
    return leave(r, 0x038EBAu);                                        /* 0x0399AE bra.w $38eba */
}
