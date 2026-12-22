/* ROM 0x037014: AI handlers 0x037014-0x037079 (targets of the jump table 0x036F1A), ending in 0x0367D6 */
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
    return pc == 0x037014u
        || pc == 0x037048u;
}

int Kk_037014(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

dispatch:
    switch (r->pc) {
    case 0x037048u: goto L_037048;   /* other entry of this span */
    case 0x037078u: goto L_037078;
    default: goto L_037014;
    }

L_037014:
    push_long(m, r, 0x037018u);                                        /* 0x037014 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x037018 andi.w #$ff, d0 */
    r->a[0] = 0x036F3Cu;                                               /* 0x03701C lea.l $36f3c(pc), a0 */
    /* DATA 0x036F3C-0x037013: weight table: 6 entries of 16 words + jump target (last one all 0x00FF); the code starts again after it */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x037020 move.w $13be(a5), d1 */
    /* DATA 0x036F1A-0x036F3B: jump table of 17 words read by 0x036F12 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x037024 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x037026 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x03702A move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03702E add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x037030 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x037032 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x037034 add.w d1, d1 */
L_037036:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x037036 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x03703A bcs.b $37042 */
        r->a[0] += 0x24u;                                              /* 0x03703C lea.l $24(a0), a0 */
        goto L_037036;                                                 /* 0x037040 bra.b $37036 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x037042 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x037046 jmp (a0) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_037048:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x037048 tst.w ([$2c, a3], $1); 0x037050 bmi.b $3705e */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0367D6u); /* 0x037052 tst.w ([$30, a3], $1); 0x03705A bpl.w $367d6 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x03705E move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x037062 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x037066 beq.b $3706c */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x037068 clr.w $58(a2) */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x03706C move.b #$ff, $67(a2) */
    push_long(m, r, 0x037078u);                                        /* 0x037072 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037078:
    goto L_037048;                                                     /* 0x037078 bra.b $37048 */
}
