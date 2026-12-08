/* ROM 0x0ABEB0: register two object entries (0xAC3CC count 0x2484, 0xAC40A count 0x404)
 * with the object-table helper at 0x002CCA (D0 = arg, D1 = group, D2 = count, A0 = table). */
#include "gl_auto.h"

int Gl_0ABEB0(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0ABEB0 move.w #$2484,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2484u;
    /* 0x0ABEB4 moveq #$1e,d1 */
    r->d[1] = 0x1Eu;
    /* 0x0ABEB6 moveq #$8,d2 */
    r->d[2] = 0x8u;
    /* 0x0ABEB8 lea.l $ac3cc.l,a0 */
    r->a[0] = 0x000AC3CCu;
    /* 0x0ABEBE jsr $2cca.l */
    push_long(m, r, 0x000ABEC4u);
    Gl_002CCA(m, r);

    /* 0x0ABEC4 move.w #$404,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0404u;
    /* 0x0ABEC8 moveq #$e,d1 */
    r->d[1] = 0x0Eu;
    /* 0x0ABECA moveq #$8,d2 */
    r->d[2] = 0x8u;
    /* 0x0ABECC lea.l $ac40a.l,a0 */
    r->a[0] = 0x000AC40Au;
    /* 0x0ABED2 jsr $2cca.l */
    push_long(m, r, 0x000ABED8u);
    Gl_002CCA(m, r);

    /* 0x0ABED8 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
