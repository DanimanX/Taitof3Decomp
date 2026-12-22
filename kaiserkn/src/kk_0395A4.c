/* ROM 0x0395A4: AI handlers 0x0395A4-0x039609 (targets of the jump table 0x0394AA), ending in 0x038EBA */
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
    return pc == 0x0395A4u
        || pc == 0x0395D8u;
}

int Kk_0395A4(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

dispatch:
    switch (r->pc) {
    case 0x0395D8u: goto L_0395D8;   /* other entry of this span */
    case 0x039608u: goto L_039608;
    default: goto L_0395A4;
    }

L_0395A4:
    push_long(m, r, 0x0395A8u);                                        /* 0x0395A4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x0395A8 andi.w #$ff, d0 */
    r->a[0] = 0x0394CCu;                                               /* 0x0395AC lea.l $394cc(pc), a0 */
    /* DATA 0x0394CC-0x0395A3: weight table: 6 entries of 16 words + jump target (last one all 0x00FF); the code starts again after it */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x0395B0 move.w $13be(a5), d1 */
    /* DATA 0x0394AA-0x0394CB: jump table of 17 words read by 0x0394A2 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x0395B4 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x0395B6 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x0395BA move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x0395BE add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x0395C0 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x0395C2 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x0395C4 add.w d1, d1 */
L_0395C6:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x0395C6 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x0395CA bcs.b $395d2 */
        r->a[0] += 0x24u;                                              /* 0x0395CC lea.l $24(a0), a0 */
        goto L_0395C6;                                                 /* 0x0395D0 bra.b $395c6 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x0395D2 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x0395D6 jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_0395D8:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x0395D8 tst.w ([$2c, a3], $1); 0x0395E0 bmi.b $395ee */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x038EBAu); /* 0x0395E2 tst.w ([$30, a3], $1); 0x0395EA bpl.w $38eba */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x0395EE move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x0395F2 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x0395F6 beq.b $395fc */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x0395F8 clr.w $58(a2) */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x0395FC move.b #$ff, $67(a2) */
    push_long(m, r, 0x039608u);                                        /* 0x039602 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039608:
    goto L_0395D8;                                                     /* 0x039608 bra.b $395d8 */
}
