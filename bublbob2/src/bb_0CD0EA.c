/* ROM 0x0CD0EA: boss death-phase homing step; when within 16px of (0xA0, 0x70),
 * advance +0x70 and set +0x66 timer = 0x258; otherwise integrate +0x68/+0x6C
 * velocity into +6/+0xA. */
#include "bb_auto.h"

int Bb_0CD0EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - 0x00A0u); /* 0x0CD0EA-0x0CD0EE */

    if (dx & 0x8000u)                          /* 0x0CD0F2 bpl */
        dx = (uint16_t)(-(int16_t)dx);         /* 0x0CD0F4 */
    r->d[0] = set_word(r->d[0], dx);
    if ((int16_t)dx <= 0x10) {                 /* 0x0CD0F6-0x0CD0FA bgt */
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x0070u); /* 0x0CD0FC-0x0CD100 */

        if (dy & 0x8000u)                      /* 0x0CD104 bpl */
            dy = (uint16_t)(-(int16_t)dy);     /* 0x0CD106 */
        r->d[0] = set_word(r->d[0], dy);
        if ((int16_t)dy <= 0x10) {             /* 0x0CD108-0x0CD10C bgt */
            wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CD10E */
            wr16(m, a6 + 0x66u, 0x0258u);      /* 0x0CD112 */
            r->a[7] += 4u;                     /* 0x0CD118 rts */
            return 0;
        }
    }
    r->d[0] = rd32(m, a6 + 0x68u);             /* 0x0CD11A */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0CD11E */
    r->d[0] = rd32(m, a6 + 0x6Cu);             /* 0x0CD122 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[0]); /* 0x0CD126 */
    r->a[7] += 4u;                             /* 0x0CD12A rts */
    return 0;
}
