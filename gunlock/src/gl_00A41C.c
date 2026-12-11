/* ROM 0x00A41C: look up signed cosine/table word at 0x00A66C - (D0 & 0xFF) * 2 and sign-extend to D0.l. */
#include "gl_auto.h"

int Gl_00A41C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);       /* 0x00A41C andi.w #$ff, d0 */
    int16_t neg_idx = (int16_t)(0u - idx);              /* 0x00A424 neg.w d0 */
    uint32_t base = 0x0000A66Cu;                        /* 0x00A420 lea.l $a66c(pc), a0 */
    int16_t val = (int16_t)rd16(m, base + (uint32_t)((int32_t)neg_idx * 2)); /* 0x00A426 move.w (a0, d0.w * 2), d0 */

    r->a[0] = base;
    r->d[0] = (uint32_t)(int32_t)val;                   /* 0x00A42A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x00A42C rts */
    return 0;
}
