/* ROM 0x0ABEDA: queue two palette copies through 0x002C50 (0x2384 from
 * 0x0AC0A6 and 0x2404 from 0x0AC38E, 0x1E entries each). */
#include "gl_auto.h"

int Gl_0ABEDA(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2384u;    /* 0x0ABEDA move.w #$2384,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x001Eu;    /* 0x0ABEDE moveq #$1e,d1 */
    r->a[0] = 0x000AC0A6u;                           /* 0x0ABEE0 lea $ac0a6.l,a0 */
    push_long(m, r, 0x0ABEECu);                      /* 0x0ABEE6 jsr $2c50.l */
    Gl_002C50(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2404u;    /* 0x0ABEEC move.w #$2404,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x001Eu;    /* 0x0ABEF0 moveq #$1e,d1 */
    r->a[0] = 0x000AC38Eu;                           /* 0x0ABEF2 lea $ac38e.l,a0 */
    push_long(m, r, 0x0ABEFEu);                      /* 0x0ABEF8 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[7] += 4u;                                   /* 0x0ABEFE rts */
    return 0;
}
