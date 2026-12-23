/* ROM 0x02A4FA: unused twins of 0x02A4EE-0x02A50E: drop 2 (0x02A4FA, 0x02A510) or 6 (0x02A504) bytes of the stack and return 0 or -1. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_02A4FA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02A504u: goto L_02A504;
    case 0x02A510u: goto L_02A510;
    default: goto L_02A4FA;
    }
L_02A4FA:
    r->a[7] += 2u;                                                      /* 0x02A4FA addq.l #$2, a7 */
    r->d[0] = 0u;                                                       /* 0x02A4FC moveq #$0, d0 */
    return rts(m, r);                                                   /* 0x02A4FE rts */
L_02A504:
    r->a[7] += 6u;                                                      /* 0x02A504 addq.l #$6, a7 */
    r->d[0] = 0xFFFFFFFFu;                                              /* 0x02A506 moveq #$ff, d0 */
    return rts(m, r);                                                   /* 0x02A508 rts */
L_02A510:
    r->a[7] += 2u;                                                      /* 0x02A510 addq.l #$2, a7 */
    r->d[0] = 0xFFFFFFFFu;                                              /* 0x02A512 moveq #$ff, d0 */
    return rts(m, r);                                                   /* 0x02A514 rts */
}
