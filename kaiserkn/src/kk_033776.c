/* ROM 0x033776: combine the opening action at A1 with the follow-up action
 * and distance limits at A0, then wait via 0x02AA50. */
#include "kk_auto.h"

int Kk_033776(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033776u:
        r->d[0] = (uint32_t)rd16(m, r->a[1]) << 16; /* 0x033776 move.w (a1),d0 ; 0x033778 swap d0 */
        r->d[0] |= rd16(m, r->a[0]);                /* 0x03377A move.w (a0),d0 */
        r->d[1] = rd32(m, r->a[0] + 2u);           /* 0x03377C move.l $2(a0),d1 */
        push_long(m, r, 0x033786u);                  /* 0x033780 jsr $2aa50.l */
        r->pc = 0x02AA50u;
        return Kk_02AA50(m, r);

    case 0x033786u:
        r->pc = rd32(m, r->a[7]);                   /* 0x033786 rts */
        r->a[7] += 4u;
        return 0;

    default:
        return -1;
    }
}
