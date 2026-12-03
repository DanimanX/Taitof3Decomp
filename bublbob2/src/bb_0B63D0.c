/* ROM 0x0B63D0: play the player's name-entry click and advance the letter,
 * wrapping past 0x3F to 0x21. */
#include "bb_auto.h"

/* ROM 0x0B63E2: select and play the name-entry click for player D7. */
static int play_click(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t sound = (uint16_t)r->d[7] == 0u ? 0x1Bu : 0x3Bu; /* 0x0B63E2-0x0B63EA */

    r->d[5] = set_word(r->d[5], sound);
    if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x21Cu) != 0u &&
        rd8(m, a5 - 0x326Bu) != 2u) {          /* 0x0B63EE-0x0B6400 */
        wr16(m, r->a[7] - 2u, sound);           /* 0x0B6402-0x0B640C suppress either click */
    } else {
        wr16(m, a5 - 0x32B4u, sound);           /* 0x0B640E */
        push_word(m, r, sound);                 /* 0x0B6412 */
        push_long(m, r, 0x000B641Au);            /* 0x0B6414 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                          /* 0x0B641A */
    }
    r->a[7] += 4u;                              /* 0x0B641C rts */
    return 0;
}

int Bb_0B63D0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t letter;

    push_long(m, r, 0x000B63D4u);                /* 0x0B63D0 */
    if (play_click(m, r) < 0)
        return -1;
    letter = (uint16_t)(r->d[2] + 1u);           /* 0x0B63D4 */
    if ((int16_t)letter > 0x3F)                  /* 0x0B63D6-0x0B63DA */
        letter = 0x21u;                         /* 0x0B63DC */
    r->d[2] = set_word(r->d[2], letter);
    r->a[7] += 4u;                              /* 0x0B63E0 rts */
    return 0;
}
