/* ROM 0x0CD070: boss death-phase init; sets +0 bit 2, computes angle from
 * current (+6, +0xA) to center (0xA0, 0x70) via 0x0BDC16 and speed-0x20
 * velocity (+0x68/+0x6C) via 0x0BDD3E, advances +0x70, sets anim 0xCC31C. */
#include "bb_auto.h"

int Bb_0CD070(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t angle;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u)); /* 0x0CD070 */
    r->d[0] = 0u;                              /* 0x0CD074 */
    push_long(m, r, 0x00A00000u);              /* 0x0CD076 */
    push_long(m, r, 0x00700000u);              /* 0x0CD07C */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CD082 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CD086 */
    push_word(m, r, 0u);                       /* 0x0CD08A */
    push_long(m, r, 0u);                       /* 0x0CD08E */
    push_long(m, r, 0x000CD09Au);              /* 0x0CD094 jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    angle = rd16(m, r->a[7] + 4u);             /* 0x0CD09A */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0CD09E */
    r->a[7] += 0x16u;                          /* 0x0CD0A0 */
    angle = (uint16_t)((angle >> 8) & 0xFFu);  /* 0x0CD0A4-0x0CD0A6 */
    r->d[0] = set_word(r->d[0], angle);

    push_word(m, r, angle);                    /* 0x0CD0AA */
    push_word(m, r, 0x0020u);                  /* 0x0CD0AC */
    push_long(m, r, 0u);                       /* 0x0CD0B0 */
    push_long(m, r, 0u);                       /* 0x0CD0B6 */
    push_long(m, r, 0x000CD0C2u);              /* 0x0CD0BC jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0CD0C2 */
    wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));     /* 0x0CD0C8 */
    r->a[7] += 0x0Cu;                          /* 0x0CD0CC */
    wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CD0D0 */
    wr32(m, a6 + 0x26u, 0x000CC31Cu);          /* 0x0CD0D4 */
    wr32(m, a6 + 0x2Au, 0x000CC31Cu);          /* 0x0CD0DC */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x0CD0E4 */
    r->a[7] += 4u;                             /* 0x0CD0E8 rts */
    return 0;
}
