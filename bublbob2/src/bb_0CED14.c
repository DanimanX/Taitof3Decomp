/* ROM 0x0CED14: spawn item 0x103 at (0xA0, 0) via 0x0AFC24, play sound 0x79, and clear object header (A6). */
#include "bb_auto.h"

int Bb_0CED14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_word(m, r, 0x0103u);                  /* 0x0CED14 */
    push_word(m, r, 0x00A0u);                  /* 0x0CED18 */
    push_word(m, r, 0x0000u);                  /* 0x0CED1C */
    push_long(m, r, 0x000CED26u);              /* 0x0CED20 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0CED26 */

    /* 0x0CED2A-0x0CED4A: 0x0079 != 0x008B, so sound only plays on the bypass branch. */
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 0x0079u);        /* 0x0CED4C */
        push_word(m, r, 0x0079u);              /* 0x0CED52 */
        push_long(m, r, 0x000CED5Cu);          /* 0x0CED56 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0CED5C */
    }
    wr32(m, a6, 0u);                           /* 0x0CED5E clr.l (a6) */
    r->a[7] += 4u;                             /* 0x0CED60 rts */
    return 0;
}
