/* ROM 0x0308CA: AI handlers 0x0308CA-0x0309B9 (targets of the jump table 0x0304D6), ending in 0x02FDDE */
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
    return pc == 0x0308CAu
        || pc == 0x0308FEu
        || pc == 0x030916u
        || pc == 0x03092Eu;
}

int Kk_0308CA(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

dispatch:
    switch (r->pc) {
    case 0x0308FEu: goto L_0308FE;   /* other entry of this span */
    case 0x030916u: goto L_030916;   /* other entry of this span */
    case 0x03092Eu: goto L_03092E;   /* other entry of this span */
    case 0x030914u: goto L_030914;
    case 0x03092Cu: goto L_03092C;
    case 0x030994u: goto L_030994;
    case 0x0309A8u: goto L_0309A8;
    case 0x0309B6u: goto L_0309B6;
    default: goto L_0308CA;
    }

L_0308CA:
    push_long(m, r, 0x0308CEu);                                        /* 0x0308CA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x0308CE andi.w #$ff, d0 */
    r->a[0] = 0x0307F2u;                                               /* 0x0308D2 lea.l $307f2(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x0308D6 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x0308DA asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x0308DC andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x0308E0 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x0308E4 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x0308E6 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x0308E8 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x0308EA add.w d1, d1 */
L_0308EC:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x0308EC sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x0308F0 bcs.b $308f8 */
        r->a[0] += 0x24u;                                              /* 0x0308F2 lea.l $24(a0), a0 */
        goto L_0308EC;                                                 /* 0x0308F6 bra.b $308ec */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x0308F8 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x0308FC jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_0308FE:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x0308FE tst.l d6; 0x030900 bpl.w $2fdde */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030904 clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x030908 move.b #$ff, $67(a2) */
    push_long(m, r, 0x030914u);                                        /* 0x03090E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030914:
    goto L_0308FE;                                                     /* 0x030914 bra.b $308fe */
L_030916:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030916 tst.l d6; 0x030918 bpl.w $2fdde */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03091C clr.w $58(a2) */
    push_long(m, r, 0x030926u);                                        /* 0x030920 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03092Cu);                                        /* 0x030926 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03092C:
    goto L_030916;                                                     /* 0x03092C bra.b $30916 */
L_03092E:
    r->d[0] = 4u;                                                      /* 0x03092E moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x80u) {                                   /* 0x030930 cmpi.w #$80, d2; 0x030934 bls.b $30940 */
        if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) {                   /* 0x030936 tst.l $3c(a3); 0x03093A bpl.b $30940 */
            r->d[0] = 5u;                                              /* 0x03093C moveq #$5, d0 */
            goto L_03094A;                                             /* 0x03093E bra.b $3094a */
        }
    }
    if ((uint16_t)r->d[2] > 0x78u) goto L_030996;                      /* 0x030940 cmpi.w #$78, d2; 0x030944 bhi.b $30996 */
    r->d[0] = 6u;                                                      /* 0x030946 moveq #$6, d0 */
    goto L_030996;                                                     /* 0x030948 bra.b $30996 */
L_03094A:
    if ((int16_t)r->d[3] > 0x48) goto L_030996;                        /* 0x03094A cmpi.w #$48, d3; 0x03094E bgt.b $30996 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_030996;         /* 0x030950 tst.l $3c(a3); 0x030954 bpl.b $30996 */
L_030956:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030956 tst.l d6; 0x030958 bpl.w $2fdde */
    if ((uint16_t)r->d[2] > 0x58u) {                                   /* 0x03095C cmpi.w #$58, d2; 0x030960 bls.b $30984 */
        if ((uint16_t)r->d[2] < 0x7Eu) {                               /* 0x030962 cmpi.w #$7e, d2; 0x030966 bcc.b $30984 */
            if ((int16_t)r->d[3] <= 0x24) goto L_0309AC;               /* 0x030968 cmpi.w #$24, d3; 0x03096C ble.w $309ac */
            if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x030B7Cu); /* 0x030970 cmpi.w #$6, $5c(a3); 0x030976 beq.w $30b7c */
            if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x030E5Au); /* 0x03097A cmpi.w #$b, $5c(a3); 0x030980 beq.w $30e5a */
        }
    }
    push_long(m, r, 0x03098Au);                                        /* 0x030984 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03098A clr.w $58(a2) */
    push_long(m, r, 0x030994u);                                        /* 0x03098E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030994:
    goto L_030956;                                                     /* 0x030994 bra.b $30956 */
L_030996:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x030996 swap d0 */
    r->d[0] = set_word(r->d[0], 0x13u);                                /* 0x030998 move.w #$13, d0 */
    r->d[1] = 0x800054u;                                               /* 0x03099C move.l #$800054, d1 */
    push_long(m, r, 0x0309A8u);                                        /* 0x0309A2 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0309A8:
    return leave(r, 0x02FDDEu);                                        /* 0x0309A8 bra.w $2fdde */
L_0309AC:
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x0309AC move.w #$e, d0 */
    push_long(m, r, 0x0309B6u);                                        /* 0x0309B0 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0309B6:
    return leave(r, 0x02FDDEu);                                        /* 0x0309B6 bra.w $2fdde */
}
