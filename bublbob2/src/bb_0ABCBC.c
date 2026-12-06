/* ROM 0x0ABCBC: item A4 enters state 0x13: play sound 0x79 (unless muted/demo
 * condition holds), show item (bit 7 of +1), set hit box 0x1717, tile +4 = d2,
 * timer 0x708, score 0x288, and set flag A5+0x1FB = 1.
 *
 * Fixed (stack check): the fall-through path's transient move.w #$79,-(a7) at
 * 0x0ABCD0 (the cmpi #$8b/addq/bne at 0x0ABCD4-0x0ABCDC always branches over the
 * sound) now writes SP-2 as the ROM does. */
#include "bb_auto.h"

int Bb_0ABCBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x0ABCBC..0ABCEE: play sound 0x79 unless demo/active check skips it */
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 0x0079u);        /* 0x0ABCDE */
        push_word(m, r, 0x0079u);              /* 0x0ABCE4 */
        push_long(m, r, 0x000ABCEEu);          /* 0x0ABCE8 jsr 0xf42e6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0ABCEE addq.l #2,a7 */
    } else {
        push_word(m, r, 0x0079u);              /* 0x0ABCD0 move.w #$79,-(a7) */
        /* 0x0ABCD4 cmpi.w #$8b,(a7) ; 0x0ABCD8 adda.w #$2,a7: never equal,
         * 0x0ABCDC bne 0x0ABCF0 skips the store and the call. */
        r->a[7] += 2u;
    }
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABCF0 */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABCF6 */
    wr16(m, a4 + 4u, (uint16_t)r->d[2]);       /* 0x0ABCFC */
    wr16(m, a4 + 0x26u, 0x0708u);              /* 0x0ABD00 */
    wr16(m, a4 + 0x12u, 0x0288u);              /* 0x0ABD06 */
    wr8(m, a5 + 0x01FBu, 1u);                  /* 0x0ABD0C */
    wr8(m, a4 + 0x24u, 0x13u);                 /* 0x0ABD12 */
    r->a[7] += 4u;                             /* 0x0ABD18 rts */
    return 0;
}
