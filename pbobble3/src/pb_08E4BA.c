/* ROM 0x08E4BA: decrement frame delay counter D7; while non-negative, re-arm
 * coroutine pointer at A5-0x3DA to 0x08E4BA and return, otherwise initialize
 * A5+0x2FD2 = 0x1A4, A5-0x3F6 = 0, and advance coroutine pointer to 0x08E4D4. */
#include "pb_auto.h"

int Pb_08E4BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);       /* 0x08E4BA dbra d7, $8e4b0 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E4BAu);         /* 0x08E4B0 move.l #$8e4ba, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E4B8 rts */
        return 0;
    }

    wr16(m, a5 + 0x2FD2u, 0x01A4u);                 /* 0x08E4BE move.w #$1a4, $2fd2(a5) */
    wr16(m, a5 - 0x03F6u, 0x0000u);                 /* 0x08E4C4 move.w #$0, -$3f6(a5) */
    wr32(m, a5 - 0x03DAu, 0x0008E4D4u);             /* 0x08E4CA move.l #$8e4d4, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E4D2 rts */
    return 0;
}
