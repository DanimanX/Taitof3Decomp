/* ROM 0x064D4A: scan both active entry pointer lists (A5-0x632 and A5+0x2AA) via Pb_064D86 to find minimum vertical distance. */
#include "pb_auto.h"

int Pb_064D4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a5 = r->a[5];
    uint16_t d5w;

    r->a[7] = save_sp;                              /* 0x064D4A movem.l d3-d5, -(a7) */
    wr32(m, save_sp + 0u, r->d[3]);
    wr32(m, save_sp + 4u, r->d[4]);
    wr32(m, save_sp + 8u, r->d[5]);

    r->d[0] = set_word(r->d[0], 0u);                /* 0x064D4E clr.w d0 */
    r->d[1] = set_word(r->d[1], 0x7FFFu);           /* 0x064D50 move.w #$7fff, d1 */
    r->d[2] = set_word(r->d[2], 0u);                /* 0x064D54 clr.w d2 */

    d5w = rd16(m, a5 - 0x636u);                     /* 0x064D56 move.w -$636(a5), d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if ((int16_t)d5w >= 0) {                        /* 0x064D5A blt.b $64d64 */
        r->a[0] = a5 - 0x632u;                      /* 0x064D5C lea.l -$632(a5), a0 */
        push_long(m, r, 0x00064D64u);               /* 0x064D60 bsr.w $64d86 */
        if (Pb_064D86(m, r) < 0) {
            return -1;
        }
    }

    d5w = rd16(m, a5 + 0x2A6u);                     /* 0x064D64 move.w $2a6(a5), d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if ((int16_t)d5w >= 0) {                        /* 0x064D68 blt.b $64d72 */
        r->a[0] = a5 + 0x2AAu;                      /* 0x064D6A lea.l $2aa(a5), a0 */
        push_long(m, r, 0x00064D72u);               /* 0x064D6E bsr.w $64d86 */
        if (Pb_064D86(m, r) < 0) {
            return -1;
        }
    }

    r->d[3] = rd32(m, save_sp + 0u);                /* 0x064D72 movem.l (a7)+, d3-d5 */
    r->d[4] = rd32(m, save_sp + 4u);
    r->d[5] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x064D76 rts */
    return 0;
}
