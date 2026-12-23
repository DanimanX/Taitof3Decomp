/* ROM 0x038EBA: AI decision loop entry; reset task SP from A2+0x120, run reaction check Kk_039304, handle D6 bit 12 or roll RNG via Kk_001FFA (optional Kk_02A770) and dispatch through weighted table at 0x038F18. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_038EBA(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    if (r->pc == 0x038F12u) goto L_038F12;                               /* the neighbour's copy of the loop ends here */

    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x038EBA movea.l $120(a2), a7 */
    push_long(m, r, 0x038EC2u);                                        /* 0x038EBE jsr $39304(pc) */
    if (Kk_039304(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03949Eu);           /* 0x038EC2 beq.w $3949e */
    if ((r->d[6] & 0x1000u) != 0u) return leave(r, 0x039252u);         /* 0x038EC6 btst.b #$c, d6; 0x038ECA bne.w $39252 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x038ECE move.b #$ff, $67(a2) */
    push_long(m, r, 0x038ED8u);                                        /* 0x038ED4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x038ED8 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x038EDC beq.b $38ee4 */
        push_long(m, r, 0x038EE4u);                                    /* 0x038EDE jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
    }
    push_long(m, r, 0x038EE8u);                                        /* 0x038EE4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x038EE8 andi.w #$ff, d0 */
    r->a[0] = 0x038F18u;                                               /* 0x038EEC lea.l $38f18(pc), a0 */
    /* DATA 0x038F18-0x039013: 7 weight entries of 16 words + jump target (last one all 0x00FF); 0x039014 is the first target */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x038EF0 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x038EF4 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x038EF6 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x038EFA move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x038EFE add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x038F00 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x038F02 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x038F04 add.w d1, d1 */
L_038F06:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x038F06 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x038F0A bcs.b $38f12 */
        r->a[0] += 0x24u;                                              /* 0x038F0C lea.l $24(a0), a0 */
        goto L_038F06;                                                 /* 0x038F10 bra.b $38f06 */
    }
L_038F12:
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x038F12 movea.l $20(a0), a0 */
    return leave(r, r->a[0]);                                          /* 0x038F16 jmp (a0) */
}
