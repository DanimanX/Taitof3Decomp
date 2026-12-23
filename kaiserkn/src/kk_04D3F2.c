/* ROM 0x04D3F2: unused: average of the $5e92(a5) bytes at $5d9a(a5), times 50 (the sum is only kept in 8 bits). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_04D3F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t q, n;

    r->a[0] = r->a[5] + 0x5D9Au;                                        /* 0x04D3F2 lea.l $5d9a(a5), a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[5] + 0x5E92u)));/* 0x04D3F6 move.w $5e92(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x04D3FA subq.w #$1, d1 */
    r->d[0] = 0u;                                                       /* 0x04D3FC moveq #$0, d0 */
L_04D3FE:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((r->d[0] + rd8(m, r->a[0])) & 0xFFu);/* 0x04D3FE add.b (a0)+, d0 */
    r->a[0] += 1u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x04D400 dbra d1, $4d3fe */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_04D3FE;
    r->d[0] = (r->d[0] & 0xFFFFu) * 0x64u;                              /* 0x04D404 mulu.w #$64, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[5] + 0x5E92u)));/* 0x04D408 move.w $5e92(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));         /* 0x04D40C add.w d1, d1 */
    n = r->d[1] & 0xFFFFu;
    if (n == 0u) return -1;                              /* division by zero trap */ /* a zero divide is an endless trap of the game */
    q = r->d[0] / n;                                                    /* 0x04D40E divu.w d1, d0 */
    r->d[0] = ((r->d[0] % n) << 16) | q;                 /* at most 25500 / 2: it always fits */
    return rts(m, r);                                                   /* 0x04D410 rts */
}
