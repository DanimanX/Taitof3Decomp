/* ROM 0x0066D0: look up A4 = *(uint32_t *)(*(uint32_t *)(A2 + 0x24) + (int16_t)A2[0x5A] * 4). */
#include "kk_auto.h"

int Kk_0066D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = rd32(m, r->a[2] + 0x24u);                        /* 0x0066D0 movea.l $24(a2),a4 */
    uint16_t d0w = rd16(m, r->a[2] + 0x5Au);                       /* 0x0066D4 move.w $5a(a2),d0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[4] = rd32(m, (uint32_t)((int32_t)a4 + (int32_t)(int16_t)d0w * 4)); /* 0x0066D8 movea.l (a4,d0.w*4),a4 */
    r->a[7] += 4u;                                                 /* 0x0066DC rts */
    return 0;
}
