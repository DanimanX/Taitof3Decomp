/* ROM 0x0CAA2E: "walk to the player then turn": flip the sprite bits, count
 * A6+0x62 down; when it expires set the direction flag A6+0x67 = 1 and the
 * frame cursor A6+0x64 = 0, compare the player's Y (A5-0x36B8 +6) with the
 * object's Y: if the player is not below, clear A6+0x67 and start the frame
 * cursor at 0x80; bump the sub-state A6+0x66, set bit 2 of A6 and reload the
 * timer A6+0x62 from A6+0x6E. */
#include "bb_auto.h"

int Bb_0CAA2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0;
    uint16_t d0;

    wr8(m, a6 + 0x1u, (uint8_t)(rd8(m, a6 + 0x1u) | 0x80u));  /* 0x0CAA2E bset #7 */
    wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x04u));                 /* 0x0CAA34 bchg #2 */
    {
        uint16_t t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);     /* 0x0CAA38 subq.w */
        wr16(m, a6 + 0x62u, t);
        if ((t & 0x8000u) == 0u) {                             /* 0x0CAA3C bpl */
            r->a[7] += 4u;                                     /* 0x0CAA70 rts */
            return 0;
        }
    }
    wr8(m, a6 + 0x67u, 1u);                     /* 0x0CAA3E */
    wr8(m, a6 + 0x64u, 0u);                     /* 0x0CAA44 */
    a0 = F3_A5 - 0x36B8u;                       /* 0x0CAA4A lea -$36b8(a5),a0 */
    r->a[0] = a0;
    d0 = rd16(m, a0 + 0x6u);                    /* 0x0CAA4E move.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > (int16_t)rd16(m, a6 + 0x6u)) { /* 0x0CAA52 cmp.w/bgt */
        /* player Y below the object: keep the forward cursor */
    } else {
        wr8(m, a6 + 0x67u, 0u);                 /* 0x0CAA58 clr.b */
        wr8(m, a6 + 0x64u, 0x80u);              /* 0x0CAA5C */
    }
    wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) + 1u)); /* 0x0CAA62 addq.b */
    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));  /* 0x0CAA66 bset #2 */
    wr16(m, a6 + 0x62u, rd16(m, a6 + 0x6Eu));   /* 0x0CAA6A */
    r->a[7] += 4u;                              /* 0x0CAA70 rts */
    return 0;
}
