/* ROM 0x05542E: fill with 0x214 (0x048196), then wait 2 frames */
#include "kk_auto.h"



int Kk_05542E(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0005542Eu: goto L_05542E;
    case 0x00055438u: goto L_055438;
    case 0x00055440u: goto L_055440;
    default: return -1;
    }

L_05542E:
    r->d[0] = set_word(r->d[0], 0x0214u);                              /* 0x05542E move.w #$214, d0 */
    push_long(m, r, 0x00055438u);                                      /* 0x055432 jsr $48196.l */
    r->pc = 0x00048196u;
    return 0;
L_055438:
    push_word(m, r, 0x0002u);                                          /* 0x055438 move.w #$2, -(a7) */
    push_long(m, r, 0x00055440u);                                      /* 0x05543C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055440:
    r->a[7] += 2u;                                                     /* 0x055440 addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x055442 rts  */
    return 0;
}
