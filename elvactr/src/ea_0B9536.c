/* ROM 0x0B9536: (re)start the A2 object's X-drift task: sets the step field
 * 0x10(A2) = 0x4000 and D0 = 1, then, unless the stage is paused, seeds the
 * drift speed 0x14(A2) (negated when the stage faces left), reloads the
 * position accumulators 0x04/0x08(A2) from the A5 stage globals and re-arms
 * the object entry (A2) with the 0x0B961A continuation.
 *
 *   0B9536  moveq #$1,D0
 *   0B9538  move.l #$4000,$10(A2)
 *   0B9540  bra.w 0B95E0
 *   (0B9544/0B9556 are the sibling entry points - D0 = $30000/$2C000 with
 *    0x10(A2) = $10000 - that bra into 0B9564; not reachable from 0B9536.)
 *   0B95E0  tst.w -$85e(A5) ; beq.b 0B95E8
 *   0B95E6  rts                                  ; paused: nothing else
 *   0B95E8  tst.w -$ac4(A5) ; bne.b 0B95F0
 *   0B95EE  neg.l D0                             ; facing left -> drift back
 *   0B95F0  move.l D0,$14(A2)                    ; x speed
 *   0B95F4  clr.w $18(A2)
 *   0B95F8  clr.l $4(A2) ; clr.l $8(A2)          ; x/y position accumulators
 *   0B9600  move.w -$ac2(A5),$4(A2)
 *   0B9606  move.w -$ac0(A5),$8(A2)
 *   0B960C  subi.w #$10,$8(A2)
 *   0B9612  lea 0B961A(PC),A6 ; move.l A6,(A2) ; rts   ; tick from 0B961A
 *
 * Only the A2 object's Work RAM words and D0/A6 change; A7 = entry SP + 4. */
#include "ea_auto.h"

int Ea_0B9536(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    d0 = 1u;                                        /* 0x0B9536 moveq #$1,D0 */
    wr32(m, a2 + 0x10u, 0x4000u);                   /* 0x0B9538 */
    /* 0x0B9540 bra.w 0x0B95E0 */

    if (rd16(m, a5 - 0x85Eu) != 0u) {               /* 0x0B95E0 tst.w / beq */
        r->d[0] = d0;                               /* 0x0B95E6 rts */
        r->a[7] += 4u;                              /* the rts pops the PC */
        return 0;
    }

    /* 0x0B95E8 tst.w -$ac4(A5) ; bne.b 0x0B95F0 */
    if (rd16(m, a5 - 0xAC4u) == 0u)
        d0 = (uint32_t)(-(int32_t)d0);              /* 0x0B95EE neg.l D0 */

    wr32(m, a2 + 0x14u, d0);                        /* 0x0B95F0 */
    wr16(m, a2 + 0x18u, 0u);                        /* 0x0B95F4 */
    wr32(m, a2 + 0x04u, 0u);                        /* 0x0B95F8 */
    wr32(m, a2 + 0x08u, 0u);                        /* 0x0B95FC */
    wr16(m, a2 + 0x04u, rd16(m, a5 - 0xAC2u));      /* 0x0B9600 */
    wr16(m, a2 + 0x08u, rd16(m, a5 - 0xAC0u));      /* 0x0B9606 */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) - 0x10u)); /* 0x0B960C */

    r->a[6] = 0x0B961Au;                            /* 0x0B9612 lea */
    wr32(m, a2 + 0x00u, r->a[6]);                   /* 0x0B9616 move.l A6,(A2) */

    r->d[0] = d0;                                   /* 0x0B9618 rts */
    r->a[7] += 4u;                                  /* the rts pops the PC */
    return 0;
}
