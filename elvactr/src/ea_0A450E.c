/* ROM 0x0A450E: draw two HUD label blocks through 0x0069F4 (count 5 at
 * 0x61C708 with the format at 0x0A4EBC, then, when bit 0 of A5-0x7F32 is
 * clear, count 5 at 0x61C788 with the format at 0x0A4EC1) and hand each to
 * 0x0A4560 with D6 = 2 / 3; D2 keeps the last D0. */
#include "ea_auto.h"

int Ea_0A450E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x0A450E move.w #5,-(a7) ; pea 0x61C708 ; pea 0x0A4EBC ; jsr 0x69F4 */
    push_word(m, r, 5u);
    push_long(m, r, 0x0061C708u);
    push_long(m, r, 0x000A4EBCu);
    push_long(m, r, 0x000A4524u);
    Ea_0069F4(m, r);

    r->a[7] = sp - 10u;                        /* 0x0A4524 lea 0xa(a7),a7 */
    r->d[2] = r->d[0];                         /* 0x0A4528 move.l d0,d2 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 2u;    /* 0x0A452A move.w #2,d6 */

    push_long(m, r, 0x000A4532u);              /* 0x0A452E bsr 0x0A4560 */
    Ea_0A4560(m, r);

    /* 0x0A4532 btst.b #0, A5-0x7F32 (0x4000CE) ; bne 0x0A455E */
    if ((rd8(m, r->a[5] - 0x7F32u) & 0x01u) != 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0A453A move.w #5,-(a7) ; pea 0x61C788 ; pea 0x0A4EC1 ; jsr 0x69F4 */
    push_word(m, r, 5u);
    push_long(m, r, 0x0061C788u);
    push_long(m, r, 0x000A4EC1u);
    push_long(m, r, 0x000A4550u);
    Ea_0069F4(m, r);

    r->a[7] = sp - 10u;                        /* 0x0A4550 lea 0xa(a7),a7 */
    r->d[2] = r->d[0];                         /* 0x0A4554 move.l d0,d2 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 3u;    /* 0x0A4556 move.w #3,d6 */

    push_long(m, r, 0x000A455Eu);              /* 0x0A455A bsr 0x0A4560 */
    Ea_0A4560(m, r);

    r->a[7] = sp + 4u;                         /* 0x0A455E rts */
    return 0;
}
