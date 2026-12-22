/* ROM 0x02E03C: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02E03C(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x0002E070u: goto L_02E070;   /* other entry of this span */
    case 0x0002E086u: goto L_02E086;
    default: goto L_02E03C;
    }

L_02E03C:
    push_long(m, r, 0x0002E040u);                                        /* 0x02E03C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x02E040 andi.w #$ff, d0 */
    r->a[0] = 0x0002DF64u;                                               /* 0x02E044 lea.l $2df64(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x02E048 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x02E04C asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x02E04E andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x02E052 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x02E056 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x02E058 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x02E05A add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x02E05C add.w d1, d1 */
L_02E05E:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x02E05E sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x02E062 bcs.b $2e06a */
        r->a[0] += 0x24u;                                              /* 0x02E064 lea.l $24(a0), a0 */
        goto L_02E05E;                                                 /* 0x02E068 bra.b $2e05e */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x02E06A movea.l $20(a0), a0 */
    if (r->a[0] == 0x0002E070u) goto L_02E070;                                          /* 0x02E06E jmp (a0) */
    return leave(r, r->a[0]);
L_02E070:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E070 tst.l d6; 0x02E072 bpl.w $2d4d8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E076 clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x02E07A move.b #$ff, $67(a2) */
    push_long(m, r, 0x0002E086u);                                        /* 0x02E080 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E086:
    goto L_02E070;                                                     /* 0x02E086 bra.b $2e070 */
}
