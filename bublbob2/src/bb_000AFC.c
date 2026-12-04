/* ROM 0x000AFC: bump the state counter A5-0x3270, mark A5-0x326B = 1 and, when
 * the ROM boot flag at 0x000FFFFE is not 2 (it never is: 0x0003), take the
 * 0x000B5E path (the captured exit) instead of the 0x000B62 one. */
#include "bb_auto.h"

int Bb_000AFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x000AFC addq.w #$1,-0x3270(a5) */
    wr16(m, a5 - 0x3270u, (uint16_t)(rd16(m, a5 - 0x3270u) + 1u));
    wr8(m, a5 - 0x326Bu, 1u);                    /* 0x000B00 move.b #$1,-0x326b(a5) */
    /* 0x000B06 cmpi.w #$2,$ffffe.l ; bne.w $b5e (0x0003 != 2, so always taken) */
    if (rd16(m, 0x000FFFFEu) == 2u)
        return -1;                               /* 0x000B12 bra.w $b62 (not captured) */


    return 0;
}
