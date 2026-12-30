/* ROM 0x0A3246: look up entry pointer from table 0x0A3262[RAM_41F77E] + (RAM_41F780 << 3) into A1. */
#include "pb_auto.h"

int Pb_0A3246(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t a1 = 0x000A3262u;                  /* 0x0A3246 lea.l $a3262.l, a1 */

    d0w = rd16(m, 0x0041F77Eu);                 /* 0x0A324C move.w $41f77e.l, d0 */
    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0A3252 movea.l (a1, d0.w * 4), a1 */
    d0w = (uint16_t)(rd16(m, 0x0041F780u) << 3); /* 0x0A3256-0x0A325C move.w $41f780.l, d0 ; lsl.w #$3, d0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;      /* 0x0A325E adda.w d0, a1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x0A3260 rts */
    return 0;
}
