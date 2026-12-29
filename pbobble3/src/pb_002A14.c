/* ROM 0x002A14: flip the sprite buffer bank bit in A5-0x23F6, reset the
 * write cursor A5-0x23F4 to 0x600310 or 0x608310, and update sprite
 * control registers 0x60000A and 0x60800A. */
#include "pb_auto.h"

int Pb_002A14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0;

    r->a[7] = sp - 4u;                                  /* 0x002A14 movem.l d0,-(SP) */
    wr32(m, r->a[7], r->d[0]);

    d0 = (uint16_t)((rd16(m, a5 - 0x23F6u) ^ 0x0004u) & 0x0004u); /* 0x002A18..0x002A20 */
    wr16(m, a5 - 0x23F6u, d0);                          /* 0x002A24 move.w d0,-$23f6(a5) */

    if (d0 == 0u) {                                     /* 0x002A28 bne.w $2a4e */
        wr32(m, a5 - 0x23F4u, 0x00600310u);             /* 0x002A2C */
        d0 = (uint16_t)(rd16(m, a5 - 0x2400u) | 0x0001u); /* 0x002A34..0x002A38 bset #0,d0 */
        wr16(m, 0x0060000Au, d0);                       /* 0x002A3C */
        wr16(m, 0x0060800Au, d0);                       /* 0x002A42 */
    } else {
        wr32(m, a5 - 0x23F4u, 0x00608310u);             /* 0x002A4E */
        d0 = (uint16_t)(rd16(m, a5 - 0x2400u) & 0xFFFEu); /* 0x002A56..0x002A5A bclr #0,d0 */
        wr16(m, 0x0060000Au, d0);                       /* 0x002A5E */
        wr16(m, 0x0060800Au, d0);                       /* 0x002A64 */
    }

    r->d[0] = rd32(m, r->a[7]);                         /* 0x002A48 / 0x002A6A movem.l (SP)+,d0 */
    r->a[7] = sp + 4u;                                  /* 0x002A4C / 0x002A6E rts */
    return 0;
}
