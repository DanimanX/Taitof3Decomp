/* ROM 0x0466BE: Reset the display object's visibility bit and initialize
 * its position, tile and motion when the three state bytes permit it. */
#include "bb_auto.h"

/* ROM 0x046720: Select the object's motion word using five state bits. */
static void motion_046720(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (rd16(m, r->a[5] - 0x7FFEu) >> 1) & 0x1Fu; /* 0x046720 */
    wr16(m, r->a[6] + 0x10u, rd16(m, 0x046732u + r->d[0] * 2u)); /* 0x046726 */
    r->a[7] += 4u; /* 0x04672C rts */
}

int Bb_0466BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t object = a5 - 0x6CB8u; /* 0x0466BE */

    r->a[6] = object;
    wr8(m, object, rd8(m, object) & 0xFBu); /* 0x0466C2 */
    if (rd8(m, a5 - 0x326Bu) == 3u && /* 0x0466C6-0x0466CC */
        rd8(m, a5 + 0x1FAu) != 0u && /* 0x0466CE-0x0466D2 */
        rd8(m, a5 - 0x3265u) == 0u) { /* 0x0466D4-0x0466D8 */
        wr8(m, r->a[4], 0x8Cu); /* 0x0466DA */
        wr16(m, object + 6u, 0xF6u); /* 0x0466DE */
        wr16(m, object + 0xAu, 0xDEu); /* 0x0466E4 */
        uint32_t zero_word = rd32(m, 0x33Cu) == 0u; /* 0x0466EA-0x0466F0 */
        uint32_t other_version = rd16(m, 0xFFFFEu) != 3u; /* 0x0466F2-0x0466FA */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (other_version ? 0xFFu : 0u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (zero_word | other_version); /* 0x0466FC-0x0466FE */
        wr16(m, object + 4u, rd16(m, 0x04672Eu + (uint16_t)r->d[0] * 2u)); /* 0x046702 */
        wr8(m, object + 0xEu, 6u); /* 0x046708 */
        wr16(m, object + 0x12u, 0xF830u); /* 0x04670E */
        wr16(m, object + 0x10u, 0u); /* 0x046714 */
        push_long(m, r, 0x04671Eu); /* 0x04671A */
        motion_046720(m, r);
    }
    r->a[7] += 4u; /* 0x04671E rts */
    return 0;
}
