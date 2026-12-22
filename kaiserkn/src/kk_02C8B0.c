/* ROM 0x02C8B0: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02C8B0(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x0002C8E4u: goto L_02C8E4;   /* other entry of this span */
    case 0x0002C914u: goto L_02C914;
    default: goto L_02C8B0;
    }

L_02C8B0:
    push_long(m, r, 0x0002C8B4u);                                        /* 0x02C8B0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x02C8B4 andi.w #$ff, d0 */
    /* DATA 0x02C806-0x02C80B: weights in the second 36-byte record indexed at $2c8d2. */
    r->a[0] = 0x0002C7D8u;                                               /* 0x02C8B8 lea.l $2c7d8(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x02C8BC move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x02C8C0 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x02C8C2 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x02C8C6 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x02C8CA add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x02C8CC add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x02C8CE add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x02C8D0 add.w d1, d1 */
L_02C8D2:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x02C8D2 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (!borrow) {                                                     /* 0x02C8D6 bcs.b $2c8de */
        r->a[0] += 0x24u;                                              /* 0x02C8D8 lea.l $24(a0), a0 */
        goto L_02C8D2;                                                 /* 0x02C8DC bra.b $2c8d2 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x02C8DE movea.l $20(a0), a0 */
    if (r->a[0] == 0x0002C8E4u) goto L_02C8E4;                                          /* 0x02C8E2 jmp (a0) */
    return leave(r, r->a[0]);
L_02C8E4:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x02C8E4 tst.w ([$2c, a3], $1); 0x02C8EC bmi.b $2c8fa */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0002C068u); /* 0x02C8EE tst.w ([$30, a3], $1); 0x02C8F6 bpl.w $2c068 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x02C8FA move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x02C8FE andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x02C902 beq.b $2c908 */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x02C904 clr.w $58(a2) */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x02C908 move.b #$ff, $67(a2) */
    push_long(m, r, 0x0002C914u);                                        /* 0x02C90E jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02C914:
    goto L_02C8E4;                                                     /* 0x02C914 bra.b $2c8e4 */
}
