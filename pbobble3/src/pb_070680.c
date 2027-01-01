/* ROM 0x070680: (0x070680..0x070683 are string padding before real entry 0x070684) copy 8-long entry from 0x0706A8[A5-0x7EBE & 1] to A0-4 after ORing -(A1).w with 0xE020. */
#include "pb_auto.h"

int Pb_070680(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0;
    uint16_t d0w;
    uint16_t cnt;

    a0 -= 4u;                                       /* 0x070680 move.l -(a0), d0 */
    d0 = rd32(m, a0);
    d0 |= 0x000000F9u;                              /* 0x070682 ori.b #$f9, d0 */

    a1 -= 2u;                                       /* 0x070686 ori.w #$e020, -(a1) */
    wr16(m, a1, (uint16_t)(rd16(m, a1) | 0xE020u));

    a1 = 0x000706A8u;                               /* 0x07068A lea.l $706a8(pc), a1 */
    d0w = (uint16_t)((rd16(m, a5 - 0x7EBEu) & 1u) << 5); /* 0x070690..0x070698 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x07069A adda.w d0, a1 */

    cnt = 7u;                                       /* 0x07069C move.w #$7, d0 */
    for (;;) {
        wr32(m, a0, rd32(m, a1));                   /* 0x0706A0 move.l (a1)+, (a0)+ */
        a1 += 4u;
        a0 += 4u;
        if (cnt == 0u) {                            /* 0x0706A2 dbra d0, $706a0 */
            break;
        }
        cnt--;
    }

    r->d[0] = (d0 & 0xFFFF0000u) | 0x0000FFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0706A6 rts */
    return 0;
}
