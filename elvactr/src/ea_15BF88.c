/* ROM 0x15BF88: spawn a 0x15045E effect with (x = $46(A4), y = $4A(A4)-0x10,
 * 4, 0x20) — a 4-frame effect handed the object's X and Y-0x10.
 *
 *   15BF88  move.w $4a(a4),d0 ; subi.w #$10,d0
 *   15BF90  push 0x20, push 4, push d0, push $46(a4)
 *   15BF9E  jsr 0x15045E ; addq.w #8,a7 ; rts
 *
 * Only D0 changes (the callee's return). */
#include "ea_auto.h"

int Ea_15BF88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t y;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Au));      /* 0x15BF88 */
    y = (uint16_t)((uint16_t)r->d[0] - 0x10u);             /* 0x15BF8C subi.w */
    r->d[0] = set_word(r->d[0], y);

    push_word(m, r, 0x20u);                                /* 0x15BF90 */
    push_word(m, r, 0x04u);                                /* 0x15BF94 */
    push_word(m, r, y);                                    /* 0x15BF98 */
    push_word(m, r, rd16(m, a4 + 0x46u));                  /* 0x15BF9A */
    push_long(m, r, 0x15BFA4u);                            /* 0x15BF9E jsr */
    if (Ea_15045E(m, r) != 0) return -1;

    r->a[7] += 8u;                                         /* 0x15BFA4 addq.w #8,a7 */
    r->a[7] += 4u;                                         /* 0x15BFA6 rts */
    return 0;
}
