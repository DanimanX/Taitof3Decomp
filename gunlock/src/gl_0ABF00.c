/* ROM 0x0ABF00: queue two palette copies through 0x002C50 (0x2484 from
 * 0x0AC3CC with 0x1E entries, 0x0404 from 0x0AC40A with 0x0E entries). */
#include "gl_auto.h"

int Gl_0ABF00(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2484u;    /* 0x0ABF00 move.w #$2484,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x001Eu;    /* 0x0ABF04 moveq #$1e,d1 */
    r->a[0] = 0x000AC3CCu;                           /* 0x0ABF06 lea $ac3cc.l,a0 */
    push_long(m, r, 0x0ABF12u);                      /* 0x0ABF0C jsr $2c50.l */
    Gl_002C50(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0404u;    /* 0x0ABF12 move.w #$404,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;    /* 0x0ABF16 moveq #$e,d1 */
    r->a[0] = 0x000AC40Au;                           /* 0x0ABF18 lea $ac40a.l,a0 */
    push_long(m, r, 0x0ABF24u);                      /* 0x0ABF1E jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[7] += 4u;                                   /* 0x0ABF24 rts */
    return 0;
}
