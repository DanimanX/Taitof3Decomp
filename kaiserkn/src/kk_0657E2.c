/* ROM 0x0657E2: reset animation frame counter A0+5, compute frame data pointer A0+6 from A2+2 + 0x6516E, and load A1/A2. */
#include "kk_auto.h"

int Kk_0657E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;

    wr8(m, a0 + 5u, 0u);                                           /* 0x0657E2 move.b #$0,$5(a0) */
    a2 = rd32(m, a0);                                              /* 0x0657E8 movea.l (a0),a2 */
    a3 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 2u);             /* 0x0657EA..0x0657F0 movea.l #$0,a3 ; movea.w $2(a2),a3 */
    a3 += 0x0006516Eu;                                             /* 0x0657F4 adda.l #$6516e,a3 */
    wr32(m, a0 + 6u, a3);                                          /* 0x0657FA move.l a3,$6(a0) */
    a1 = rd32(m, a0);                                              /* 0x0657FE movea.l (a0),a1 */
    a2 = rd32(m, a0 + 6u);                                         /* 0x065800 movea.l $6(a0),a2 */

    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                                 /* 0x065804 rts */
    return 0;
}
