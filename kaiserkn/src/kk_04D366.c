/* ROM 0x04D366: particle state: grow for 16 frames, then end (0x04D2D4) */
#include "kk_auto.h"

int Kk_04D366(const f3mem_t *m, f3regs_t *r)
{

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                    /* 0x04D366 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 1));   /* 0x04D368 lsr.w #$1, d0 */
    wr16(m, r->a[6] + 0x1Eu, (uint16_t)r->d[0]);                       /* 0x04D36A move.w d0, $1e(a6) */
    r->d[3] += r->d[1];                                                /* 0x04D36E add.l d1, d3 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x04D370 addq.w #$1, d5 */
    if ((uint16_t)r->d[5] >= 0x0010u) { r->pc = 0x0004D2D4u; return 0; } /* 0x04D372..0x04D376 cmpi.w #$10, d5 ; bcc.w $4d2d4 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04D37A rts  */
    return 0;
}
