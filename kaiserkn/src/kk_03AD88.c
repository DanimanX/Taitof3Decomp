/* ROM 0x03AD88: AI handlers 0x03AD88-0x03ADB9 (reached by call 0x03AD88) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03AD88(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    push_long(m, r, 0x03AD8Cu);                                        /* 0x03AD88 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x03AD8C andi.w #$ff, d0 */
    r->a[0] = 0x03ACB0u;                                               /* 0x03AD90 lea.l $3acb0(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x03AD94 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x03AD98 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x03AD9A andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x03AD9E move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03ADA2 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03ADA4 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x03ADA6 add.w d4, d1 */
L_03ADA8:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1] * 2u); /* 0x03ADA8 sub.w (a0, d1.w * 2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1] * 2u)));
    if (!borrow) {                                                     /* 0x03ADAC bcs.b $3adb4 */
        r->a[0] += 0x24u;                                              /* 0x03ADAE lea.l $24(a0), a0 */
        goto L_03ADA8;                                                 /* 0x03ADB2 bra.b $3ada8 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x03ADB4 movea.l $20(a0), a0 */
    return leave(r, r->a[0]);                                          /* 0x03ADB8 jmp (a0) */
}
