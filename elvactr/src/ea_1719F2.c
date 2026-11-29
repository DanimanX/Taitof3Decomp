/* ROM 0x1719F2: draw four 5-character HUD labels back to back through
 * 0x0069F4 at 0x61CD90: "PUSH", "1P-FIRE", "TO", "EXIT", each starting where
 * the previous one ended (+2 from the returned end pointer). */
#include "ea_auto.h"

int Ea_1719F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];

    /* 0x1719F2 move.l a3,-(a7) ; movea.l #$69f4,a3 */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], a3);
    r->a[3] = 0x000069F4u;

    /* 0x1719FA word 5, dst 0x61CD90, "PUSH" at 0x1747F8 */
    push_word(m, r, 5u);
    push_long(m, r, 0x0061CD90u);
    push_long(m, r, 0x001747F8u);
    push_long(m, r, 0x00171A0Cu);
    Ea_0069F4(m, r);
    r->a[7] = sp - 14u;      /* 0x69F4 leaves SP at entry+4 */
    r->d[0] += 2u;                             /* 0x171A0C addq.l #2,d0 */

    /* 0x171A0E word 5, dst D0, "1P-FIRE" at 0x1747FD */
    push_word(m, r, 5u);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x001747FDu);
    push_long(m, r, 0x00171A1Cu);
    Ea_0069F4(m, r);
    r->a[7] = sp - 24u;      /* 0x69F4 leaves SP at entry+4 */
    r->d[0] += 2u;                             /* 0x171A1C addq.l #2,d0 */

    /* 0x171A1E word 5, dst D0, "TO" at 0x174806 */
    push_word(m, r, 5u);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00174806u);
    push_long(m, r, 0x00171A2Cu);
    Ea_0069F4(m, r);
    r->a[7] = sp - 34u;      /* 0x69F4 leaves SP at entry+4 */
    r->d[0] += 2u;                             /* 0x171A2C addq.l #2,d0 */

    /* 0x171A2E word 5, dst D0, "EXIT" at 0x174809 */
    push_word(m, r, 5u);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00174809u);
    push_long(m, r, 0x00171A3Cu);
    Ea_0069F4(m, r);
    r->a[7] = sp - 44u;                        /* 0x69F4 leaves SP at entry+4 */

    /* 0x171A3C lea 0x28(a7),a7 ; 0x171A40 movea.l (a7)+,a3 ; rts */
    r->a[7] = sp - 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
    return 0;
}
