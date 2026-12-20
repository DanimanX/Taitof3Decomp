/* ROM 0x004392: pop word arg, yield 1 frame via 0x000A86, then fall through to 0x03F9E2. */
#include "kk_auto.h"

int Kk_004392(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00004392u:
        goto L_004392;
    case 0x0000439Cu:
        goto L_00439C;
    default:
        return -1;
    }

L_004392:
    r->a[7] += 2u;                                                 /* 0x004392 addq.l #$2, a7 */
    push_word(m, r, 0x0001u);                                      /* 0x004394 move.w #$1, -(a7) */
    push_long(m, r, 0x0000439Cu);                                  /* 0x004398 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_00439C:
    r->a[7] += 2u;                                                 /* 0x00439C addq.l #$2, a7 */
    push_long(m, r, 0x000043A4u);                                  /* 0x00439E jsr $3f9e2.l */
    r->pc = 0x0003F9E2u;
    return Kk_03F9E2(m, r);
}
