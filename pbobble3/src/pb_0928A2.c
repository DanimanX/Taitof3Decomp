/* ROM 0x0928A2: initialize task velocity/step at A4 from sign of A4+8, advance A4+0, and set continuation (A6) = 0x0928D6. */
#include "pb_auto.h"

int Pb_0928A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4 + 0u);                 /* 0x0928A2 movem.l (a4), d0-d2 */
    uint32_t d1 = rd32(m, a4 + 4u);
    uint32_t d2 = rd32(m, a4 + 8u);
    uint32_t d3 = d2;                               /* 0x0928A6 move.l d2, d3 */
    uint32_t d4;

    if ((int32_t)d3 >= 0) {                         /* 0x0928B4..0x0928B6 tst.l d3 ; bpl.w $928c6 */
        d2 = 0x00020000u;                           /* 0x0928A8 move.l #$20000, d2 */
        d4 = 0x00050000u;                           /* 0x0928AE move.l #$50000, d4 */
    } else {
        d2 = 0xFFFE0000u;                           /* 0x0928BA move.l #$fffe0000, d2 */
        d4 = 0xFFFB0000u;                           /* 0x0928C0 move.l #$fffb0000, d4 */
    }

    d0 += d4;                                       /* 0x0928C6 add.l d4, d0 */
    d4 = 0u;                                        /* 0x0928C8 moveq #$0, d4 */

    wr32(m, a4 + 0u, d0);                           /* 0x0928CA movem.l d0-d4, (a4) */
    wr32(m, a4 + 4u, d1);
    wr32(m, a4 + 8u, d2);
    wr32(m, a4 + 12u, d3);
    wr32(m, a4 + 16u, d4);
    wr32(m, a6, 0x000928D6u);                       /* 0x0928CE move.l #$928d6, (a6) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[7] += 4u;                                  /* 0x0928D4 rts */
    return 0;
}
