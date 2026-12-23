/* ROM 0x047AC8: unused reader of the pads: D0 = new presses (now and not before) of player 1 ($138e/$138f(a5)) << 8 and player 2 ($138a/$138b(a5)). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_047AC8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x138Fu);      /* 0x047AC8 move.b $138f(a5), d0 */
    r->d[0] ^= 0xFFu;                                                   /* 0x047ACC not.b d0 */
    r->d[0] &= 0xFFFFFF00u | rd8(m, r->a[5] + 0x138Eu);                 /* 0x047ACE and.b $138e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 8));              /* 0x047AD2 lsl.w #$8, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x138Bu);      /* 0x047AD4 move.b $138b(a5), d0 */
    r->d[0] ^= 0xFFu;                                                   /* 0x047AD8 not.b d0 */
    r->d[0] &= 0xFFFFFF00u | rd8(m, r->a[5] + 0x138Au);                 /* 0x047ADA and.b $138a(a5), d0 */
    return rts(m, r);                                                   /* 0x047ADE rts */
}
