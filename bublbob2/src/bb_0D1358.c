/* ROM 0x0D1358: dispatch the attached object's position and flag update
 * using the parent object's state byte at A0+0x6C. */
#include "bb_auto.h"

/* ROM 0x0D141A: clear bit 2 of the attached object's flags. */
static int clear_object_flag(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    wr8(m, object, (uint8_t)(rd8(m, object) & ~0x04u)); /* 0x0D141A */
    r->a[7] += 4u;                                     /* 0x0D141E */
    return 0;
}

int Bb_0D1358(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D1358-0x0D135A */
    const uint32_t handler = rd32(m, 0x0D1368u + 4u * r->d[0]);
    push_long(m, r, 0x0D1364u);                         /* 0x0D135E */

    int result;
    switch (handler) {
    case 0x0D13DEu:
        result = Bb_0D13DE(m, r);
        break;
    case 0x0D13FCu:
        result = Bb_0D13FC(m, r);
        break;
    case 0x0D141Au:
        result = clear_object_flag(m, r);
        break;
    case 0x0D1420u:
        result = Bb_0D1420(m, r);
        break;
    default:
        return -1;
    }
    if (result < 0)
        return result;
    r->a[7] += 4u;                                     /* 0x0D1364 nop; 0x0D1366 rts */
    return 0;
}
