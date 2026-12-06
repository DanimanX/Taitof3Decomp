/* ROM 0x0DDF0A: test whether an active player is within 120 pixels
 * horizontally ahead of the enemy and within 120 pixels vertically. 
 * Fixed: added the movem.l d1-d5/a0-a1,-(a7) save.
 */
#include "bb_auto.h"

int Bb_0DDF0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t E = r->a[7];
    uint32_t state = r->a[5] - 0x3280u;       /* 0x0DDF0E */
    uint32_t player = r->a[5] - 0x36B8u;      /* 0x0DDF12 */
    uint32_t enemy = r->a[6];

    wr32(m, E - 28u, r->d[1]);                /* 0x0DDF0A movem.l d1-d5/a0-a1,-(a7) */
    wr32(m, E - 24u, r->d[2]);
    wr32(m, E - 20u, r->d[3]);
    wr32(m, E - 16u, r->d[4]);
    wr32(m, E - 12u, r->d[5]);
    wr32(m, E - 8u, r->a[0]);
    wr32(m, E - 4u, r->a[1]);

    r->d[0] = UINT32_MAX;                    /* 0x0DDF62: default miss */
    for (unsigned i = 0; i < 4u; ++i, ++state, player += 0x80u) { /* 0x0DDF16, 0x0DDF56-0x0DDF5E */
        if (rd8(m, state) != 2u)             /* 0x0DDF18-0x0DDF1C */
            continue;
        uint16_t dx = (uint16_t)(rd16(m, player + 6u) - rd16(m, enemy + 6u)); /* 0x0DDF24-0x0DDF28 */
        if (rd8(m, enemy) & 2u)              /* 0x0DDF1E-0x0DDF22 */
            dx = (uint16_t)(0u - dx);        /* 0x0DDF2E-0x0DDF32 */
        if (dx >= 0x78u)                    /* 0x0DDF36-0x0DDF3E */
            continue;
        uint16_t dy = (uint16_t)(rd16(m, enemy + 0xAu) - rd16(m, player + 0xAu)); /* 0x0DDF40-0x0DDF44 */
        if (dy & 0x8000u)                   /* 0x0DDF48 */
            dy = (uint16_t)(0u - dy);        /* 0x0DDF4A */
        if ((int16_t)dy < 0x78) {           /* 0x0DDF4C-0x0DDF50 */
            r->d[0] = 0u;                   /* 0x0DDF52-0x0DDF54 */
            break;
        }
    }
    r->a[7] = E + 4u;                        /* 0x0DDF64 movem.l (a7)+ ; 0x0DDF68 rts */
    return 0;
}
