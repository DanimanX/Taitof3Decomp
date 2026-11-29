/* ROM 0x135CE6: initialize two objects via Obj_AnimInit/Obj_AnimTick at A5+0x4077BE and A5+0x40809A */
#include "ea_auto.h"

int Ea_135CE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[0] = 0x4077be;                          /* 0x135CE6 lea.l $4077be.l, a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xd5u;   /* 0x135CEC move.w #$d5, d0 */
    push_long(m, r, 0x135CF4);                   /* 0x135CF0 bsr.w $135d04 */
    Ea_135D04(m, r);

    r->a[0] = 0x40809a;                          /* 0x135CF4 lea.l $40809a.l, a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x101u;  /* 0x135CFA move.w #$101, d0 */
    push_long(m, r, 0x135D02);                   /* 0x135CFE bsr.w $135d04 */
    Ea_135D04(m, r);

    r->a[7] = sp + 4;                            /* 0x135D02 rts */
    return 0;
}
