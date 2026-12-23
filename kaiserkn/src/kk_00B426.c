/* ROM 0x00B426: print the decimal number D0: 0x00B426 with 5 digits, 0x00B434 with 3 (nothing refers to them) */
#include "kk_auto.h"

int Kk_00B426(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0000B426u: goto L_00B426;
    case 0x0000B434u: goto L_00B434;
    default: return -1;
    }

L_00B426:
    push_long(m, r, r->d[7]);                                          /* 0x00B426 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    r->d[7] = 0u;                                                      /* 0x00B42A moveq #$0, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                    /* 0x00B42C move.w d0, d7 */
    r->d[6] = 4u;                                                      /* 0x00B42E moveq #$4, d6 */
    r->d[5] = 0xFFFFFFFFu;                                             /* 0x00B430 moveq #$ff, d5 */
    { r->pc = 0x0000B440u; return 0; }                                 /* 0x00B432 bra.b $b440 */
L_00B434:
    push_long(m, r, r->d[7]);                                          /* 0x00B434 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    r->d[7] = 0u;                                                      /* 0x00B438 moveq #$0, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                    /* 0x00B43A move.w d0, d7 */
    r->d[6] = 2u;                                                      /* 0x00B43C moveq #$2, d6 */
    r->d[5] = 0xFFFFFFFFu;                                             /* 0x00B43E moveq #$ff, d5 */
    r->pc = 0x0000B440u;                                               /* falls into 0x00B440 */
    return 0;
}
