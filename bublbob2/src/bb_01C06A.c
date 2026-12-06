/* ROM 0x01C06A: state 1 of the enemy state reaction 0x01C056: unless bit 1 of
 * +2 is set, restart script 3 of the object A6 (0x01BE54); then rejoin the
 * epilogue 0x01C118. */
#include "bb_auto.h"

int Bb_01C06A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 2u) & 0x02u)               /* 0x01C06A btst #1,$2(a6) ; 0x01C070 bne 0x01C118 */
        return 0;
    r->a[7] -= 4u; wr32(m, r->a[7], a6);       /* 0x01C074 pea (a6) */
    r->a[7] -= 2u; wr16(m, r->a[7], 3u);       /* 0x01C076 move.w #$3,-(a7) */
    push_long(m, r, 0x0001C07Eu);              /* 0x01C07A jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C07E adda.w #6,a7 */
    return 0;                                  /* 0x01C082 bra.w 0x01C118 */
}
