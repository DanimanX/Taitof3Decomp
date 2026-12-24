/* ROM 0x0025DA: clear 0x28x0x1b tilemap region ending at 0x61CED0 via 0x001FD2, then call 0x00265C. */
#include "kk_auto.h"

/* ROM 0x00265C: no-op stub returning immediately. */
static int sKk_00265C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                 /* 0x00265C rts */
    return 0;
}

int Kk_0025DA(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061CED0u;                                         /* 0x0025DA lea.l $61ced0.l,a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0028u;                   /* 0x0025E0 move.w #$28,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x001Bu;                   /* 0x0025E4 move.w #$1b,d1 */
    push_long(m, r, 0x000025ECu);                                  /* 0x0025E8 jsr $1fd2(pc) */
    Kk_001FD2(m, r);
    push_long(m, r, 0x000025F0u);                                  /* 0x0025EC jsr $265c(pc) */
    sKk_00265C(m, r);
    r->a[7] += 4u;                                                 /* 0x0025F0 rts */
    return 0;
}
