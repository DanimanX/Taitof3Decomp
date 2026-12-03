/* ROM 0x0D1394: update the attached object's position in parent states
 * 0 through 2, and leave it in place in state 3. */
#include "bb_auto.h"

int Bb_0D1394(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D1394-0x0D1396 */
    const uint32_t handler = rd32(m, 0x0D13A4u + 4u * r->d[0]);
    push_long(m, r, 0x0D13A0u);                         /* 0x0D139A */
    switch (handler) {
    case 0x0D14E0u:
        if (Bb_0D14E0(m, r) < 0)
            return -1;
        break;
    case 0x0D14FAu:
        r->a[7] += 4u;                                 /* 0x0D14FA rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                     /* 0x0D13A0 nop; 0x0D13A2 rts */
    return 0;
}
