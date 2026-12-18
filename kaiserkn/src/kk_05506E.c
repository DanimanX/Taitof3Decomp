/* ROM 0x05506E: allocate palette fade task via Kk_0028AA with table 0x0A2D00, D0=0x0680001F, D1=0x20880010. */
#include "kk_auto.h"

int Kk_05506E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] = 0x0680001Fu;                                         /* 0x05506E move.l #$680001f,d0 */
    r->d[1] = 0x20880010u;                                         /* 0x055074 move.l #$20880010,d1 */
    r->a[0] = 0x000A2000u + 0x0D00u;                               /* 0x05507A..0x055080 lea.l $a2000.l,a0 ; adda.w #$d00,a0 */
    push_long(m, r, 0x0005508Au);                                  /* 0x055084 jsr $28aa.l */
    rc = Kk_0028AA(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 4u;                                                 /* 0x05508A rts */
    return 0;
}
