/* ROM 0x009418: unwind the menu frame and redraw it from row D7 (bra 0x009288), up to the yield
 * or up to the value handler of an item (0x0092EA), which runs in its own file */
#include "kk_auto.h"

int Kk_009418(const f3mem_t *m, f3regs_t *r)
{
    int i;

    r->a[7] = r->a[6];                                          /* 0x009418 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);             /* 0x00941A move.w d7, d0 */
    for (i = 2; i <= 7; i++) {                                  /* 0x00941C movem.l (a7)+, d2-d7/a0-a2 */
        r->d[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    for (i = 0; i <= 2; i++) {
        r->a[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    r->pc = 0x009288u;                                          /* 0x009420 bra.w $9288 */
    return Kk_009264(m, r);
}
