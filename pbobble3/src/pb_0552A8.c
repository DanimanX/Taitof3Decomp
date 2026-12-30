/* ROM 0x0552A8: look up long pointer/entry A0 from table 0x137F5C indexed by signed word A5+0x2FD4. */
#include "pb_auto.h"

int Pb_0552A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    int16_t idx;

    r->a[7] = sp - 4u;                              /* 0x0552A8 movem.l d0, -(a7) */
    wr32(m, r->a[7], r->d[0]);

    a0 = 0x00137F5Cu;                               /* 0x0552AC lea.l $137f5c.l, a0 */
    idx = (int16_t)rd16(m, a5 + 0x2FD4u);           /* 0x0552B2 move.w $2fd4(a5), d0 */
    r->a[0] = rd32(m, a0 + (uint32_t)((int32_t)idx * 4)); /* 0x0552B6 movea.l (a0, d0.w * 4), a0 */

    r->d[0] = rd32(m, r->a[7]);                     /* 0x0552BA movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                              /* 0x0552BE rts */
    return 0;
}
