/* ROM 0x046866: Position the two display objects for player state 7 and
 * select the visible tile when the player's graphic is 0x1192. */
#include "bb_auto.h"

int Bb_046866(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t player = a5 - 0x36B8u; /* 0x046866 */
    uint32_t object = a5 - 0x6C58u; /* 0x04686A */

    /* 0x04686E-0x046870: DBRA begins at 1 and the player index at 0. */
    for (uint32_t index = 0; index < 2u; ++index) {
        wr8(m, object, 0x80u); /* 0x046872 */
        if (rd8(m, a5 - 0x3280u + index) == 2u && /* 0x046876-0x04687E */
            rd16(m, player + 0x3Eu) == 0u && /* 0x046880-0x046886 */
            rd16(m, player + 0x58u) == 7u) { /* 0x046888-0x04688E */
            wr16(m, object + 0x10u, 0u); /* 0x046890 */
            wr16(m, object + 0x12u, 0x1FFu); /* 0x046896 */
            wr16(m, object + 0xEu, 0u); /* 0x04689C */
            wr16(m, object + 6u, rd16(m, player + 6u)); /* 0x0468A2 */
            wr16(m, object + 0xAu, rd16(m, player + 0xAu)); /* 0x0468A8 */
            uint32_t delta = rd32(m, player + 0x2Au) - rd32(m, player + 0x26u);
            r->d[1] = delta; /* 0x0468AE-0x0468B2 */
            if (delta != 0u && rd16(m, player + 4u) == 0x1192u) { /* 0x0468B6-0x0468BE */
                uint32_t tile_index = (uint16_t)delta >> 2; /* 0x0468C0 */
                r->d[1] = (delta & 0xFFFF0000u) | tile_index;
                wr16(m, object + 4u, rd16(m, 0x0468DCu + tile_index * 2u)); /* 0x0468C2 */
                wr8(m, object, rd8(m, object) | 4u); /* 0x0468CA */
            }
        }
        player += 0x80u; /* 0x0468D0 */
        object += 0x20u; /* 0x0468D4 */
    }
    r->d[0] = 2u; /* 0x0468CE */
    r->d[7] = 0xFFFFu; /* 0x04686E, 0x0468D8 */
    r->a[6] = player;
    r->a[4] = object;
    r->a[7] += 4u; /* 0x0468DC rts */
    return 0;
}
