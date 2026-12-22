/* ROM 0x03BDA8: AI handlers 0x03BDA8-0x03BE0D (targets of the jump table 0x03BCAE), ending in 0x03B6E0 */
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
    return pc == 0x03BDA8u
        || pc == 0x03BDDCu;
}

int Kk_03BDA8(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

dispatch:
    switch (r->pc) {
    case 0x03BDDCu: goto L_03BDDC;   /* other entry of this span */
    case 0x03BE0Cu: goto L_03BE0C;
    default: goto L_03BDA8;
    }

L_03BDA8:
    push_long(m, r, 0x03BDACu);                                        /* 0x03BDA8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x03BDAC andi.w #$ff, d0 */
    r->a[0] = 0x03BCD0u;                                               /* 0x03BDB0 lea.l $3bcd0(pc), a0 */
    /* DATA 0x03BCD0-0x03BDA7: weight table: 6 entries of 16 words + jump target (last one all 0x00FF); the code starts again after it */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x03BDB4 move.w $13be(a5), d1 */
    /* DATA 0x03BCAE-0x03BCCF: jump table of 17 words read by 0x03BCA6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x03BDB8 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x03BDBA andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x03BDBE move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03BDC2 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03BDC4 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x03BDC6 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x03BDC8 add.w d1, d1 */
L_03BDCA:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x03BDCA sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x03BDCE bcs.b $3bdd6 */
        r->a[0] += 0x24u;                                              /* 0x03BDD0 lea.l $24(a0), a0 */
        goto L_03BDCA;                                                 /* 0x03BDD4 bra.b $3bdca */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x03BDD6 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x03BDDA jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_03BDDC:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x03BDDC tst.w ([$2c, a3], $1); 0x03BDE4 bmi.b $3bdf2 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x03B6E0u); /* 0x03BDE6 tst.w ([$30, a3], $1); 0x03BDEE bpl.w $3b6e0 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x03BDF2 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03BDF6 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x03BDFA beq.b $3be00 */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x03BDFC clr.w $58(a2) */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x03BE00 move.b #$ff, $67(a2) */
    push_long(m, r, 0x03BE0Cu);                                        /* 0x03BE06 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03BE0C:
    goto L_03BDDC;                                                     /* 0x03BE0C bra.b $3bddc */
}
