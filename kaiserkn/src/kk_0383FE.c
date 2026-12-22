/* ROM 0x0383FE: AI handlers 0x0383FE-0x038569 (targets of the jump table 0x038304), ending in 0x037B98 */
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

/* ROM 0x02AAB8 up to its first yield: save D0.w/D1/D4 and start the action in D0's high word. */
static int s_02AAB8(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                          /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                          /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02AABE swap d0 */
    push_long(m, r, 0x02AAC4u);                                        /* 0x02AAC0 jsr $2aa22(pc) */
    return s_02AA22(m, r);
}

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x0383FEu
        || pc == 0x038432u
        || pc == 0x038464u
        || pc == 0x038496u;
}

int Kk_0383FE(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

dispatch:
    switch (r->pc) {
    case 0x038432u: goto L_038432;   /* other entry of this span */
    case 0x038464u: goto L_038464;   /* other entry of this span */
    case 0x038496u: goto L_038496;   /* other entry of this span */
    case 0x038462u: goto L_038462;
    case 0x038494u: goto L_038494;
    case 0x0384D4u: goto L_0384D4;
    case 0x038516u: goto L_038516;
    case 0x038528u: goto L_038528;
    case 0x038534u: goto L_038534;
    case 0x03853Au: goto L_03853A;
    case 0x038558u: goto L_038558;
    case 0x038566u: goto L_038566;
    default: goto L_0383FE;
    }

L_0383FE:
    push_long(m, r, 0x038402u);                                        /* 0x0383FE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x038402 andi.w #$ff, d0 */
    r->a[0] = 0x038326u;                                               /* 0x038406 lea.l $38326(pc), a0 */
    /* DATA 0x038326-0x0383FD: weight table: 6 entries of 16 words + jump target (last one all 0x00FF); the code starts again after it */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x03840A move.w $13be(a5), d1 */
    /* DATA 0x038304-0x038325: jump table of 17 words read by 0x0382FC */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x03840E asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x038410 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x038414 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x038418 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03841A add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x03841C add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x03841E add.w d1, d1 */
L_038420:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x038420 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x038424 bcs.b $3842c */
        r->a[0] += 0x24u;                                              /* 0x038426 lea.l $24(a0), a0 */
        goto L_038420;                                                 /* 0x03842A bra.b $38420 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x03842C movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x038430 jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_038432:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x038432 tst.w ([$2c, a3], $1); 0x03843A bmi.b $38448 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x037B98u); /* 0x03843C tst.w ([$30, a3], $1); 0x038444 bpl.w $37b98 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x038448 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03844C andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x038450 beq.b $38456 */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x038452 clr.w $58(a2) */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x038456 move.b #$ff, $67(a2) */
    push_long(m, r, 0x038462u);                                        /* 0x03845C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038462:
    goto L_038432;                                                     /* 0x038462 bra.b $38432 */
L_038464:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x038464 tst.w ([$2c, a3], $1); 0x03846C bmi.b $3847a */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x037B98u); /* 0x03846E tst.w ([$30, a3], $1); 0x038476 bpl.w $37b98 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x03847A move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03847E andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x038482 beq.b $38488 */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x038484 clr.w $58(a2) */
    }
    push_long(m, r, 0x03848Eu);                                        /* 0x038488 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x038494u);                                        /* 0x03848E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038494:
    goto L_038464;                                                     /* 0x038494 bra.b $38464 */
L_038496:
    push_long(m, r, 0x03849Cu);                                        /* 0x038496 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03849C move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x10u));          /* 0x03849E addi.w #$10, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x0384A2 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x0384A4 subq.w #$4, d5 */
L_0384A6:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x0384A6 tst.b ([$2c, a3], $1); 0x0384AE bmi.b $384bc */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x037B98u); /* 0x0384B0 tst.b ([$30, a3], $1); 0x0384B8 bpl.w $37b98 */
    }
    push_long(m, r, 0x0384C2u);                                        /* 0x0384BC jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) goto L_038464;           /* 0x0384C2 cmp.w d5, d0; 0x0384C4 ble.b $38464 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_0384D6;           /* 0x0384C6 cmp.w d4, d0; 0x0384C8 ble.b $384d6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0384CA clr.w $58(a2) */
    push_long(m, r, 0x0384D4u);                                        /* 0x0384CE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0384D4:
    goto L_0384A6;                                                     /* 0x0384D4 bra.b $384a6 */
L_0384D6:
    push_long(m, r, 0x0384DAu);                                        /* 0x0384D6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0384DA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03855C;                        /* 0x0384DE beq.w $3855c */
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_03852C;               /* 0x0384E2 cmpi.w #$a, $56(a3); 0x0384E8 beq.b $3852c */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x0384EA move.b #$fd, $67(a2) */
    push_long(m, r, 0x0384F4u);                                        /* 0x0384F0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 3u;                                            /* 0x0384F4 andi.l #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x21u));          /* 0x0384FA addi.w #$21, d0 */
    r->d[0] = r->d[0] | 0x40000u;                                      /* 0x0384FE ori.l #$40000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x038504 move.l #$900030, d1 */
    r->d[4] = 0x800050u;                                               /* 0x03850A move.l #$800050, d4 */
    push_long(m, r, 0x038516u);                                        /* 0x038510 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_038516:
    if ((uint16_t)r->d[2] > 0x40u) return leave(r, 0x037B98u);         /* 0x038516 cmpi.w #$40, d2; 0x03851A bhi.w $37b98 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x03851E move.w #$33, d0 */
    push_long(m, r, 0x038528u);                                        /* 0x038522 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038528:
    return leave(r, 0x037B98u);                                        /* 0x038528 bra.w $37b98 */
L_03852C:
    r->d[0] = 4u;                                                      /* 0x03852C moveq #$4, d0 */
    push_long(m, r, 0x038534u);                                        /* 0x03852E jsr $2aa22.l */
    return s_02AA22(m, r);
L_038534:
    push_long(m, r, 0x03853Au);                                        /* 0x038534 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03853A:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x037B98u);             /* 0x03853A tst.l d7; 0x03853C bpl.w $37b98 */
    if (rd16(m, r->a[3] + 0x5Cu) != 9u) {                              /* 0x038540 cmpi.w #$9, $5c(a3); 0x038546 beq.b $3854e */
        if ((uint16_t)r->d[2] > 0x70u) goto L_038534;                  /* 0x038548 cmpi.w #$70, d2; 0x03854C bhi.b $38534 */
    }
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x03854E move.w #$23, d0 */
    push_long(m, r, 0x038558u);                                        /* 0x038552 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_038558:
    return leave(r, 0x037B98u);                                        /* 0x038558 bra.w $37b98 */
L_03855C:
    r->d[0] = set_word(r->d[0], 0x41u);                                /* 0x03855C move.w #$41, d0 */
    push_long(m, r, 0x038566u);                                        /* 0x038560 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038566:
    return leave(r, 0x037B98u);                                        /* 0x038566 bra.w $37b98 */
}
