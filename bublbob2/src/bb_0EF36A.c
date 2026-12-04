/* ROM 0x0EF36A: object "wander" step. Clears the state byte +0x1F, then adds a
 * byte delta to +0xE picked from the 4-byte table at 0x0EF3AE by the low
 * nibble of the global direction byte A5-0x735A (0x400CA6), doubled:
 * table {00 FF 01 00} -> 0, -2, +2, 0.
 *
 *   0EF36A  clr.b $1F(A0)
 *   0EF36E  move.b A5-0x735A,D0 ; andi.w #$F,D0
 *   0EF376  move.b 0EF3AE(PC,D0.W),D0     (table read from ROM, any index)
 *   0EF37A  add.b D0,D0 ; add.b D0,$E(A0) ; rts */
#include "bb_auto.h"

int Bb_0EF36A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t idx = (uint8_t)(rd8(m, r->a[5] - 0x735Au) & 0x0Fu); /* 0x0EF36E-0x0EF374 */
    uint8_t v = (uint8_t)(rd8(m, 0x000EF3AEu + idx) << 1);      /* 0x0EF376-0x0EF37A */

    wr8(m, a0 + 0x1Fu, 0u);                                    /* 0x0EF36A clr.b */
    wr8(m, a0 + 0x0Eu, (uint8_t)(rd8(m, a0 + 0x0Eu) + v));      /* 0x0EF37C add.b */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)v;            /* low byte, hi word kept */
    r->a[7] += 4u;                                             /* 0x0EF380 rts */
    return 0;
}
