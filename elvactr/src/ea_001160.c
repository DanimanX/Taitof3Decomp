/* ROM 0x001160: edge-detect the four players' input bytes at A5-0x7F50,
 * -0x7F4C, -0x7F48 and -0x7F44 (each slot is 4 bytes: previous, pressed,
 * current, released):
 *
 *   d1 = byte[base+2] (current) ; d0 = byte[base] (previous)
 *   byte[base+1] = d1 & ~d0      (newly pressed)
 *   byte[base+3] = ~d1 & d0      (newly released)
 *
 * repeated for the four slots; only the low bytes of D0/D1/D2 change. */
#include "ea_auto.h"

int Ea_001160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    unsigned i;

    for (i = 0; i < 4u; i++) {
        uint32_t base = a5 - 0x7F50u + (i * 4u);

        /* 0x001160 move.b -$7f4e(a5),d1 ; 0x001164 move.b -$7f50(a5),d0 */
        d1 = (d1 & 0xFFFFFF00u) | (uint32_t)rd8(m, base + 2u);
        /* 0x001164 move.b -$7f50(a5),d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, base);
        /* 0x001168 move.b d1,d2 ; 0x00116A not.b d0 ; 0x00116C and.b d0,d2 ;
         * 0x00116E move.b d2,-$7f4f(a5) */
        d2 = (d2 & 0xFFFFFF00u) | (d1 & 0xFFu);
        d0 = (d0 & 0xFFFFFF00u) | (~d0 & 0xFFu);
        d2 = (d2 & 0xFFFFFF00u) | ((d2 & 0xFFu) & (d0 & 0xFFu));
        wr8(m, base + 1u, (uint8_t)d2);

        /* 0x001172 not.b d0 ; 0x001174 not.b d1 ; 0x001176 and.b d0,d1 ;
         * 0x001178 move.b d1,-$7f4d(a5) */
        d0 = (d0 & 0xFFFFFF00u) | (~d0 & 0xFFu);
        d1 = (d1 & 0xFFFFFF00u) | (~d1 & 0xFFu);
        d1 = (d1 & 0xFFFFFF00u) | ((d1 & 0xFFu) & (d0 & 0xFFu));
        wr8(m, base + 3u, (uint8_t)d1);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                             /* 0x0011D0 rts */
    return 0;
}
