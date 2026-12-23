/* ROM 0x002924: queue the word fill (0x002CCE) with the value D1 of 0xE0 colours of the palette page being shown: D0 = count - 1,
 * A1 = 0x626200 + word A5-0x7EF8. No branch, jsr or pointer of the ROM goes to it (dead code between two routines; the capture enters there
 * by injection). */
#include "kk_auto.h"

int Kk_002924(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                  /* 0x002924 moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], 0x00DFu);                          /* 0x002926 move.w #$df, d0 */
    r->a[1] = 0x00626200u;                                         /* 0x00292A lea.l $626200.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x002930 adda.w -$7ef8(a5), a1 */
    r->pc = 0x00002CCEu;                                           /* 0x002934 bra.w $2cce */
    return 0;
}
