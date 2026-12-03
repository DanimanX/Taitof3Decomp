/* ROM 0x0D1378: dispatch the attached object's steering or position update
 * using the parent object's state byte at A0+0x6C. */
#include "bb_auto.h"

int Bb_0D1378(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D1378-0x0D137A */
    const uint32_t handler = rd32(m, 0x0D1388u + 4u * r->d[0]);
    push_long(m, r, 0x0D1384u);                         /* 0x0D137E */

    int result;
    switch (handler) {
    case 0x0D143Eu:
        result = Bb_0D143E(m, r);
        break;
    case 0x0D148Cu:
        result = Bb_0D148C(m, r);
        break;
    case 0x0D14E0u:
        result = Bb_0D14E0(m, r);
        break;
    default:
        return -1;
    }
    if (result < 0)
        return result;
    r->a[7] += 4u;                                     /* 0x0D1384 nop; 0x0D1386 rts */
    return 0;
}
