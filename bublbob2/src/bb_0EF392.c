/* ROM 0x0EF392: object velocity step. Adds a signed word delta picked from the
 * 16-byte direction table at 0x0EF382 by the low nibble of the global byte
 * A5-0x735A (0x400CA6) to the word at +4; when the delta is non-zero the state
 * byte +0x1F is cleared. Table: 00 C0 40 00 FF 00 00 00 01 00 ... (0, -64,
 * +64, 0, -1, 0 ...).
 *
 *   0EF392  move.b A5-0x735A,D0 ; andi.w #$F,D0
 *   0EF39A  move.b 0EF382(PC,D0.W),D0 ; ext.w D0
 *   0EF3A0  add.w D0,$4(A0) ; tst.w D0 ; beq rts ; clr.b $1F(A0) ; rts */
#include "bb_auto.h"

int Bb_0EF392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t idx = (uint8_t)(rd8(m, r->a[5] - 0x735Au) & 0x0Fu); /* 0x0EF392-0x0EF398 */
    uint16_t w = (uint16_t)(int16_t)(int8_t)rd8(m, 0x000EF382u + idx); /* 0x0EF39A ext.w */

    wr16(m, a0 + 0x04u, (uint16_t)(rd16(m, a0 + 0x04u) + w)); /* 0x0EF3A0 add.w */
    r->d[0] = w;                                             /* ext.w clears 31..16 */
    if (w != 0u)                                             /* 0x0EF3A4 tst.w/beq */
        wr8(m, a0 + 0x1Fu, 0u);                              /* 0x0EF3A8 clr.b */
    r->a[7] += 4u;                                           /* 0x0EF3AC rts */
    return 0;
}
