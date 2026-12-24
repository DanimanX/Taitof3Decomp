/* ROM 0x04ED84: last part of the glide step 0x04ED46 of the bird A2: move the vertical speed $18(a2) towards D0, add it to $8(a2) and draw */
#include "kk_auto.h"

int Kk_04ED84(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = rd32(m, r->a[2] + 0x18u);                                 /* 0x04ED84 move.l $18(a2),d1 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x04ED88 sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                        /* 0x04ED8A asr.l #4,d0 */
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x04ED8C add.l d0,d1 */
    wr32(m, r->a[2] + 0x18u, r->d[1]);                                  /* 0x04ED8E move.l d1,$18(a2) */
    wr32(m, r->a[2] + 0x8u, rd32(m, r->a[2] + 0x8u) + r->d[1]);         /* 0x04ED92 add.l d1,$8(a2) */
    return Kk_04F0A0(m, r);                                           /* 0x04ED96 bra $4f0a0 */
}
