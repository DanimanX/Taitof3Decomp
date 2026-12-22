/* ROM 0x0367D6: CPU fighter AI main loop head; resets SP from A2+0x120, calls Kk_036D42 (exits to 0x036F0E if D0=0), checks D6 bit 12 (exits to 0x036C42 if set), checks Kk_02AE04/Kk_02A770, rolls PRNG via Kk_001FFA, and dispatches through weighted jump table at 0x036832. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0367D6(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x0367D6 movea.l $120(a2), a7 */
    push_long(m, r, 0x0367DEu);                                        /* 0x0367DA jsr $36d42(pc) */
    if (Kk_036D42(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x036F0Eu);           /* 0x0367DE beq.w $36f0e */
    if ((r->d[6] & 0x1000u) != 0u) return leave(r, 0x036C42u);         /* 0x0367E2 btst.b #$c, d6; 0x0367E6 bne.w $36c42 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x0367EA move.b #$ff, $67(a2) */
    push_long(m, r, 0x0367F6u);                                        /* 0x0367F0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x0367F6 beq.b $367fe */
        push_long(m, r, 0x0367FEu);                                    /* 0x0367F8 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
    }
    push_long(m, r, 0x036802u);                                        /* 0x0367FE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x036802 andi.w #$ff, d0 */
    r->a[0] = 0x036832u;                                               /* 0x036806 lea.l $36832(pc), a0 */
    /* DATA 0x036832-0x03692D: 7 weight entries of 16 words + jump target (last one all 0x00FF); 0x03692E is the first target */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x03680A move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x03680E asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x036810 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x036814 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x036818 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03681A add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x03681C add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x03681E add.w d1, d1 */
L_036820:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x036820 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x036824 bcs.b $3682c */
        r->a[0] += 0x24u;                                              /* 0x036826 lea.l $24(a0), a0 */
        goto L_036820;                                                 /* 0x03682A bra.b $36820 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x03682C movea.l $20(a0), a0 */
    return leave(r, r->a[0]);                                          /* 0x036830 jmp (a0) */
}
