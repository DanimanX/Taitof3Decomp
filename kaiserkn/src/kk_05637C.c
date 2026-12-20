/* ROM 0x05637C: compute D6.w = A5[-0x1E84] - A5[-0x1E68] + 0x30 and return via jmp (A0). */
#include "kk_auto.h"

int Kk_05637C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w = rd16(m, a5 - 0x1E84u);                          /* 0x05637C move.w -$1e84(a5), d6 */
    d6w = (uint16_t)(d6w - rd16(m, a5 - 0x1E68u));                 /* 0x056380 sub.w -$1e68(a5), d6 */
    d6w = (uint16_t)(d6w + 0x0030u);                               /* 0x056384 addi.w #$30, d6 */
    r->d[6] = set_word(r->d[6], d6w);
    r->pc = r->a[0];                                               /* 0x056388 jmp (a0) */
    return 0;
}
