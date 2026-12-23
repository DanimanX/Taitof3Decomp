/* ROM 0x01E92E: unused step of a move: when the frame at (a4) is the one in $62(a2), move the fighter by the next word of (a1), mirrored by its side. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_01E92E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                      /* 0x01E92E move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, r->a[2] + 0x62u)) return leave(r, 0x01E948u);/* 0x01E932 cmp.w $62(a2), d0 ; 0x01E936 bne.b $1e948 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                      /* 0x01E938 move.w (a1)+, d0 */
    r->a[1] += 2u;
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_01E944;             /* 0x01E93A btst.b #$0, $c(a2) ; 0x01E940 bne.b $1e944 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - r->d[0]));              /* 0x01E942 neg.w d0 */
L_01E944:
    wr16(m, r->a[2] + 4u, (uint16_t)(rd16(m, r->a[2] + 4u) + r->d[0])); /* 0x01E944 add.w d0, $4(a2) */
    return leave(r, 0x01E948u);
}
