/* ROM 0x05508C: allocate palette fade task via Kk_0028AA with table 0x0A2CC0, D0=0x0660001F, D1=0x20880010. */
#include "kk_auto.h"

int Kk_05508C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] = 0x0660001Fu;                                         /* 0x05508C move.l #$660001f,d0 */
    r->d[1] = 0x20880010u;                                         /* 0x055092 move.l #$20880010,d1 */
    r->a[0] = 0x000A2000u + 0x0CC0u;                               /* 0x055098..0x05509E lea.l $a2000.l,a0 ; adda.w #$cc0,a0 */
    push_long(m, r, 0x000550A8u);                                  /* 0x0550A2 jsr $28aa.l */
    rc = Kk_0028AA(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 4u;                                                 /* 0x0550A8 rts */
    return 0;
}
