/* ROM 0x0305CC: AI handlers 0x0305CC-0x0305FF (targets of the jump table 0x0304D6) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0305CC(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    push_long(m, r, 0x0305D0u);                                        /* 0x0305CC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x0305D0 andi.w #$ff, d0 */
    r->a[0] = 0x0304F4u;                                               /* 0x0305D4 lea.l $304f4(pc), a0 */
    /* DATA 0x0304F4-0x0305CB: weight table: 6 entries of 16 words + jump target (last one all 0x00FF); the code starts again after it; read by 0x0305D4 lea */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x0305D8 move.w $13be(a5), d1 */
    /* DATA 0x0304D6-0x0304F3: jump table of 15 words read by 0x0304CE */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x0305DC asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x0305DE andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x0305E2 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x0305E6 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x0305E8 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x0305EA add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x0305EC add.w d1, d1 */
L_0305EE:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x0305EE sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x0305F2 bcs.b $305fa */
        r->a[0] += 0x24u;                                              /* 0x0305F4 lea.l $24(a0), a0 */
        goto L_0305EE;                                                 /* 0x0305F8 bra.b $305ee */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x0305FA movea.l $20(a0), a0 */
    return leave(r, r->a[0]);                                          /* 0x0305FE jmp (a0) */
}
