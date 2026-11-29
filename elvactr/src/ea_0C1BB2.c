/* ROM 0x0C1BB2: "can this object act now" gate. Reads the long at
 * (long A4+0xAE)+0x0C (memory-indirect EA) and tests bit 18 (0x40000); when
 * it is clear the answer is 0. When it is set the answer is 0xFF (moveq
 * sign-extends) only if the low 7 bits of the word at A5-0x785E are all clear,
 * else 0.
 *
 *   0C1BB2  move.l ([$ae,a4],$c),d0 ; andi.l #$40000,d0 ; beq 0C1BD0
 *   0C1BC2  move.w -$785e(a5),d0 ; andi.w #$7f,d0 ; bne 0C1BD0
 *   0C1BCC  moveq #$ff,d0 ; rts
 *   0C1BD0  moveq #$0,d0 ; rts
 *
 * Only D0 and the popped stack pointer change. */
#include "ea_auto.h"

int Ea_0C1BB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu); /* 0x0C1BB2 move.l ([$ae,a4],$c),d0 */
    d0 &= 0x00040000u;                             /* 0x0C1BBA andi.l #$40000 */
    if (d0 == 0u)                                  /* 0x0C1BC0 beq $c1bd0 */
        goto zero;

    d0 = set_word(d0, rd16(m, a5 - 0x785Eu));      /* 0x0C1BC2 move.w -$785e(a5),d0 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x007Fu));   /* 0x0C1BC6 andi.w #$7f */
    if ((uint16_t)d0 != 0u)                        /* 0x0C1BCA bne $c1bd0 */
        goto zero;

    r->d[0] = 0xFFFFFFFFu;                         /* 0x0C1BCC moveq #$ff,d0 */
    r->a[7] += 4u;                                 /* 0x0C1BCE rts */
    return 0;

zero:
    r->d[0] = 0u;                                  /* 0x0C1BD0 moveq #$0,d0 */
    r->a[7] += 4u;                                 /* 0x0C1BD2 rts */
    return 0;
}
