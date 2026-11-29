/* ROM 0x0BF446: "arrival reached" latch.  Only when all three conditions hold
 *   - A5+0x1BCE != 0  (0x409BCE: the scroll/camera limit word, 0xFFFF from
 *     0x0C6172 once the scroll reaches the limit)
 *   - w[A4+0x66] == 0x490  (the elevator car's step field; 0x0BF1A4/0x0BF1B6
 *     maintain A4+0x66 / A4+0x68 and 0x0BE2C0 arms +0x68 from it)
 *   - bit 0 of the byte at A5-0x7854 (0x4007AC) is set  (the same display/ending
 *     arm bit 0x0C8142 tests before queueing 0x1C1/0x1CF)
 * does it latch 0xFFFF at A5+0x34FA and queue sound command 0x1C2 through
 * 0x003136.  A5+0x34FA is the "locked" word read by 0x0CEDF6/0x0D0C38 and
 * 0x137584.  A4 is only read; every register survives.
 *
 *   0BF446  tst.w    $1bce(a5)            -> 0x409BCE
 *   0BF44A  beq.b    $bf46e
 *   0BF44C  cmpi.w   #$490, $66(a4)
 *   0BF452  bne.b    $bf46e
 *   0BF454  move.w   #$ffff, $34fa(a5)    -> 0x40B4FA
 *   0BF45A  btst.b   #$0, $87ac(a5)       ; 0x87ac = -0x7854 -> 0x4007AC bit 0
 *   0BF460  beq.b    $bf46e
 *   0BF462  move.w   #$1c2, -(a7)
 *   0BF466  jsr      $3136.l
 *   0BF46C  addq.l   #$2, a7
 *   0BF46E  rts
 */
#include "ea_auto.h"

int Ea_0BF446(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a4 = r->a[4];

    if (rd16(m, a5 + 0x1BCEu) == 0u) {              /* 0x0BF446 tst.w ; 0x0BF44A beq */
        r->a[7] += 4u;                              /* 0x0BF46E rts */
        return 0;
    }

    if (rd16(m, a4 + 0x0066u) != 0x0490u) {         /* 0x0BF44C cmpi.w #$490 ; 0x0BF452 bne */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 + 0x34FAu, 0xFFFFu);                 /* 0x0BF454 */

    if ((rd8(m, a5 - 0x7854u) & 0x01u) == 0u) {     /* 0x0BF45A btst.b #0 ; 0x0BF460 beq */
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, 0x01C2u);                       /* 0x0BF462 move.w #$1C2,-(a7) */
    push_long(m, r, 0x0BF46Cu);                     /* 0x0BF466 jsr $3136 */
    Ea_003136(m, r);
    r->a[7] += 2u;                                  /* 0x0BF46C addq.l #2,a7 */
    r->a[7] += 4u;                                  /* 0x0BF46E rts */
    return 0;
}
