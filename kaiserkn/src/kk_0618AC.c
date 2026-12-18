/* ROM 0x0618AC: advance frame counter at A5+0x67BA and decrement A5+0x677E by 4 each tick. */
#include "kk_auto.h"

int Kk_0618AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 + 0x67BAu);                           /* 0x0618AC move.w $67ba(a5),d0 */

    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 1) {                                       /* 0x0618B0..0x0618B4 cmpi.w #1,d0 ; blt.w $618c2 */
        wr16(m, a5 + 0x677Eu, (uint16_t)(rd16(m, a5 + 0x677Eu) - 4u)); /* 0x0618B8 subq.w #4,$677e(a5) */
        wr16(m, a5 + 0x67BAu, 0u);                                 /* 0x0618BC move.w #0,$67ba(a5) */
    }
    wr16(m, a5 + 0x67BAu, (uint16_t)(rd16(m, a5 + 0x67BAu) + 1u)); /* 0x0618C2 addq.w #1,$67ba(a5) */

    r->a[7] += 4u;                                                 /* 0x0618C6 rts */
    return 0;
}
