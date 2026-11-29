/* ROM 0x0068D8: compute a pointer offset from D0 and add it to A1 */
#include "ea_auto.h"

int Ea_0068D8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[2] = 4u;                                      /* 0x0068D8 move.w #$4, d2 */
    r->d[3] = 0xFF00u;                                 /* 0x0068DC move.w #$ff00, d3 */
    r->d[4] = r->d[0] & 0xFFFFu;                       /* 0x0068E0 move.w d0, d4 */
    r->d[4] -= 1u;                                     /* 0x0068E2 subq.w #$1, d4 */
    r->d[4] = (r->d[4] << 7) & 0xFFFFu;                /* 0x0068E4 lsl.w #$7, d4 */
    r->a[1] += (int16_t)r->d[4];                       /* 0x0068E6 adda.w d4, a1 */
    r->a[7] += 4;                                      /* 0x0068E8 rts */
    return 0;
}
