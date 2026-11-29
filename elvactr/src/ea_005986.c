/* ROM 0x005986: call 0x471A, then fold its D0 word against the signed word at
 * A4+0x46 into a 0/1 flag and XOR the low word of D0 with the word at A4+0xAC,
 * leaving the result in D0 and the A4+0xAC word in D1. */
#include "ea_auto.h"

int Ea_005986(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint16_t w;
    int gt;

    /* 0x005986 jsr $471A.w (returns to 0x00598A) */
    push_long(m, r, 0x00598Au);
    Ea_00471A(m, r);
    r->a[7] = sp;                                  /* the callee pops its own return address */

    /* 0x00598A cmp.w $46(A4),D0 ; 0x00598E sgt.b D0 */
    d0 = r->d[0];
    gt = (int16_t)(uint16_t)d0 > (int16_t)rd16(m, a4 + 0x0046u);
    d0 = (d0 & 0xFFFFFF00u) | (gt ? 0x00FFu : 0x0000u);

    /* 0x005990 andi.w #$1,D0 */
    d0 = (d0 & 0xFFFF0000u) | (d0 & 0x0001u);
    r->d[0] = d0;

    /* 0x005994 move.w $AC(A4),D1 */
    w = rd16(m, a4 + 0x00ACu);
    d1 = (r->d[1] & 0xFFFF0000u) | (uint32_t)w;
    r->d[1] = d1;

    /* 0x005998 eor.w D1,D0 */
    r->d[0] = (d0 & 0xFFFF0000u) | ((d0 ^ (uint32_t)w) & 0x0000FFFFu);

    r->a[7] = sp + 4u;                             /* 0x00599A rts pops the caller's PC */
    return 0;
}
