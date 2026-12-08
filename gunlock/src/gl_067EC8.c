/* ROM 0x067EC8: integrate slot velocity (A4+0x28..0x30) plus deltas from the
 * pointer at A4+0x14, shift to 24.8 and store A4+0x68/A4+0x6C and A4+0x17C. */
#include "gl_auto.h"

int Gl_067EC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = rd32(m, a4 + 0x14u);                /* 0x067EC8 movea.l $14(a4),a3 */
    uint32_t d0 = rd32(m, a4 + 0x28u);                /* 0x067ECC movem.l $28(a4),d0-d2 */
    uint32_t d1 = rd32(m, a4 + 0x2Cu);
    uint32_t d2 = rd32(m, a4 + 0x30u);

    d0 += rd32(m, a3 + 0u);                           /* 0x067ED2 add.l (a3),d0 */
    d1 += rd32(m, a3 + 4u);                           /* 0x067ED4 add.l $4(a3),d1 */
    d2 += rd32(m, a3 + 8u);                           /* 0x067ED8 add.l $8(a3),d2 */
    d0 <<= 8;                                         /* 0x067EDC lsl.l #$8,d0 */
    d1 <<= 8;                                         /* 0x067EDE lsl.l #$8,d1 */
    d2 <<= 8;                                         /* 0x067EE0 lsl.l #$8,d2 */

    wr32(m, a4 + 0x68u, d0);                          /* 0x067EE2 move.l d0,$68(a4) */
    wr32(m, a4 + 0x6Cu, d1);                          /* 0x067EE6 move.l d1,$6c(a4) */
    a3 = a4 + 0x170u;                                 /* 0x067EEA lea.l $170(a4),a3 */
    wr32(m, a3 + 0xCu, d2);                           /* 0x067EEE move.l d2,$c(a3) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[3] = a3;
    r->a[7] += 4u;                                    /* 0x067EF2 rts */
    return 0;
}
