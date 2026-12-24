/* ROM 0x007C16: enqueue sound effect D0.w (offset by +0xF0 if A2+0x14 != 6) via 0x096D0A. */
#include "kk_auto.h"

int Kk_007C16(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0_w = (uint16_t)r->d[0];

    if (rd16(m, r->a[2] + 0x14u) != 6u) {                          /* 0x007C16..0x007C1C */
        d0_w = (uint16_t)(d0_w + 0x00F0u);                         /* 0x007C1E addi.w #$f0,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    }
    push_word(m, r, d0_w);                                         /* 0x007C22 move.w d0,-(a7) */
    push_long(m, r, 0x00007C2Au);                                  /* 0x007C24 jsr $96d0a.l */
    if (Kk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                 /* 0x007C2A addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* 0x007C2C rts */
    return 0;
}
