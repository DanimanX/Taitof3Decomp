/* ROM 0x06F97C: loop yielding 4 frames at 0x000A86 then queuing a palette rotation (0x443184, count 0x0D) via 0x002D2C. */
#include "kk_auto.h"

int Kk_06F97C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0006F97Cu:
        goto L_06F97C;
    case 0x0006F984u:
        goto L_06F984;
    default:
        return -1;
    }

L_06F984:
    r->a[7] += 2u;                                                  /* 0x06F984 addq.l #$2, a7 */
    r->a[1] = 0x00443184u;                                          /* 0x06F986 lea.l $443184.l, a1 */
    r->d[0] = 0x0000000Du;                                          /* 0x06F98C moveq #$d, d0 */
    push_long(m, r, 0x0006F992u);                                   /* 0x06F98E jsr $2d2c.w */
    if (Kk_002D2C(m, r) < 0) {
        return -1;
    }
    /* 0x06F992 bra.b $6f97c */

L_06F97C:
    push_word(m, r, 0x0004u);                                       /* 0x06F97C move.w #$4, -(a7) */
    push_long(m, r, 0x0006F984u);                                   /* 0x06F980 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
