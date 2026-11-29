/* ROM 0x0038D4: reset the object pool — bump the object count at A5-0x60F0
 * to zero, empty the free-list head at A5-0x60EE, wipe the 0xE80 longwords
 * from 0x403090 to 0x406A8F, and clear the list head/tail at A5-0x60E6 and
 * A5-0x60E2.  D0.w ends 0xFFFF (dbra), D1 = 0, A0 = 0x406A90.
 *
 *   0038D4  clr.w -$60f0(a5) ; clr.l -$60ee(a5)
 *   0038DC  a0 = $403090 ; d0.w = 0xe7f ; d1 = 0
 *   0038E8  move.l d1,(a0)+ ; dbra d0,$38e8
 *   0038EE  clr.l -$60e6(a5) ; clr.l -$60e2(a5) ; rts
 */
#include "ea_auto.h"

int Ea_0038D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t i;

    wr16(m, a5 - 0x60F0u, 0u);                     /* 0x0038D4 clr.w -$60f0(a5) */
    wr32(m, a5 - 0x60EEu, 0u);                     /* 0x0038D8 clr.l -$60ee(a5) */

    r->a[0] = 0x00403090u;                         /* 0x0038DC lea.l $403090.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0E7Fu);          /* 0x0038E2 move.w #$e7f,d0 */
    r->d[1] = 0u;                                  /* 0x0038E6 moveq #$0,d1 */

    for (i = 0u; i <= 0x0E7Fu; i++) {              /* 0x0038E8 move.l d1,(a0)+ ; dbra d0 */
        wr32(m, r->a[0], r->d[1]);
        r->a[0] += 4u;
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);          /* dbra ran off, D0.w = -1 */

    wr32(m, a5 - 0x60E6u, 0u);                     /* 0x0038EE clr.l -$60e6(a5) */
    wr32(m, a5 - 0x60E2u, 0u);                     /* 0x0038F2 clr.l -$60e2(a5) */

    r->a[7] += 4u;                                 /* 0x0038F6 rts */
    return 0;
}
