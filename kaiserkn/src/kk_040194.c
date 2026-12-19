/* ROM 0x040194: clamp D0 to 8 if D0+1 >= 8 (i.e. D0 >= 7 or D0 == 0xF) */
#include "kk_auto.h"

int Kk_040194(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    uint32_t sp = r->a[7];

    /* 0x040194: cmpi.w #$f, d0 */
    if ((uint16_t)r->d[0] == 0x000Fu)
        goto rts;

    /* 0x04019A: addq.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] + 1u) & 0xFFFFu);

    /* 0x04019C: cmpi.w #$8, d0 */
    /* 0x0401A0: bcc.b $401a4 — branch if (d0+1) >= 8 unsigned */
    if ((uint16_t)r->d[0] >= 8u)
        goto rts;

    /* 0x0401A2: moveq #$8, d0 */
    r->d[0] = 8u;

rts:
    r->a[7] = sp + 4u;
    return 0;
}
