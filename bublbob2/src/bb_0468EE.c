/* ROM 0x0468EE: Position the two display objects for player state 8 and
 * select the visible tile from the player's animation offset. */
#include "bb_auto.h"

int Bb_0468EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t player = a5 - 0x36B8u; /* 0x0468EE */
    uint32_t object = a5 - 0x6C18u; /* 0x0468F2 */

    /* 0x0468F6-0x0468F8: DBRA begins at 1 and the player index at 0. */
    for (uint32_t index = 0; index < 2u; ++index) {
        wr8(m, object, 0x80u); /* 0x0468FA */
        if (rd8(m, a5 - 0x3280u + index) == 2u && /* 0x0468FE-0x046906 */
            rd16(m, player + 0x3Eu) == 0u && /* 0x046908-0x04690E */
            rd16(m, player + 0x58u) == 8u) { /* 0x046910-0x046916 */
            wr16(m, object + 0x10u, 0u); /* 0x046918 */
            wr16(m, object + 0x12u, 0x1FFu); /* 0x04691E */
            wr16(m, object + 0xEu, 0u); /* 0x046924 */
            wr16(m, object + 6u, rd16(m, player + 6u)); /* 0x04692A */
            wr16(m, object + 0xAu, rd16(m, player + 0xAu)); /* 0x046930 */
            uint32_t delta = rd32(m, player + 0x2Au) - rd32(m, player + 0x26u);
            r->d[1] = delta; /* 0x046936-0x04693A */
            if (delta != 0u && ((uint16_t)(delta - 0x84u) & 0x8000u)) { /* 0x04693E-0x046944 */
                uint32_t tile_index = (uint16_t)delta >> 2; /* 0x046946 */
                r->d[1] = (delta & 0xFFFF0000u) | tile_index;
                wr16(m, object + 4u, rd16(m, 0x046962u + tile_index * 2u)); /* 0x046948 */
                wr8(m, object, rd8(m, object) | 4u); /* 0x046950 */
            }
        }
        player += 0x80u; /* 0x046956 */
        object += 0x20u; /* 0x04695A */
    }
    r->d[0] = 2u; /* 0x046954 */
    r->d[7] = 0xFFFFu; /* 0x0468F6, 0x04695E */
    r->a[6] = player;
    r->a[4] = object;
    r->a[7] += 4u; /* 0x046962 rts */
    return 0;
}
