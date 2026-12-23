/* ROM 0x033A6C: unused CPU tests in front of 0x033A82 and 0x033A96: the opponent inside the box of the record 0x0345B0 (0x033A6C), or at least 0x80 away (0x033A8E); else 0x033AAC. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_033A6C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033A8Eu: goto L_033A8E;
    default: goto L_033A6C;
    }
L_033A6C:
    r->a[0] = 0x000345B0u;                                              /* 0x033A6C lea.l $345b0.l, a0 */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) return leave(r, 0x033AACu);/* 0x033A72 cmp.w $2(a0), d2 ; 0x033A76 bhi.w $33aac */
    if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) return leave(r, 0x033AACu);/* 0x033A7A cmp.w $4(a0), d3 ; 0x033A7E bhi.w $33aac */
    return leave(r, 0x033A82u);
L_033A8E:
    if ((uint16_t)r->d[2] < 0x80u) return leave(r, 0x033AACu);          /* 0x033A8E cmpi.w #$80, d2 ; 0x033A92 bcs.w $33aac */
    return leave(r, 0x033A96u);
}
