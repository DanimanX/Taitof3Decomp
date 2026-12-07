/* ROM 0x012FCC: Compute scaled shadow/sprite offsets D0 and D1 from layer index D5 and scale factor D2 */
#include "gl_auto.h"

int Gl_012FCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t d5w = (int16_t)(uint16_t)r->d[5];
    int16_t d2w = (int16_t)(uint16_t)r->d[2];
    int16_t tbl = (int16_t)rd16(m, (uint32_t)(0x012FF6 + (int32_t)d5w * 2)); /* 0x012FD0 */
    int32_t d0, d1;

    push_long(m, r, r->d[2]);                       /* 0x012FCC movem.l d2, -(a7) */
    d0 = (int32_t)tbl * (int32_t)d2w;               /* 0x012FD6 muls.w d2, d0 */
    d0 = (int32_t)((uint32_t)d0 << 8);              /* 0x012FD8 asl.l #8, d0 */

    d2w = (int16_t)(d2w & 0x00FE);                  /* 0x012FDA andi.w #$fe, d2 */
    d1 = 0x0071 * (int32_t)d2w;                     /* 0x012FDE..0x012FE2 muls.w d2, d1 */
    d1 = (int32_t)((uint32_t)d1 << 8);              /* 0x012FE4 asl.l #8, d1 */

    if (rd8(m, a5 - 0x5D51u) != 0u) {               /* 0x012FE6..0x012FEA */
        d0 = -d0;                                   /* 0x012FEC neg.l d0 */
        d1 = -d1;                                   /* 0x012FEE neg.l d1 */
    }

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x012FF0 movem.l (a7)+, d2 */
    r->a[7] = sp + 4u;                              /* 0x012FF4 rts */
    return 0;
}
