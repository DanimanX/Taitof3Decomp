/* ROM 0x00B000: clear bit (D0&7) in D6 and across 64 bytes below A0, then load D0's low byte from A0+2*(D2+(D3<<6)) */
#include "gl_auto.h"

int Gl_00B000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d6 = r->d[6];
    uint32_t sp = r->a[7];

    /* 0x00B000 movep.w $122(a4), d0 : word at A4+0x122 -> D0 low word */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x122u);

    /* 0x00B004 btst.b d0, -(a2) : pre-decrement A2 (bit test, no reg effect) */
    a2 -= 1u;

    /* 0x00B006/0x00B00A btst.l d0, $b142(pc)/$b146(pc) : tests only */

    /* 0x00B00E-0x00B03A bchg.b d0,(a2) x8 + bchg.b d0,$16a(a2) x8 :
     * eight toggles per byte leave memory unchanged */

    /* 0x00B03E-0x00B07C bclr.b d0, d6 x32 : clear bit (d0&7) of D6 */
    d6 &= ~(1u << (d0 & 7u));

    /* 0x00B07E-0x00B0FC bclr.b d0, -(a0) x64 : A0 -= 64, clearing bit
     * (d0&7) in each of the 64 bytes walked downward */
    {
        uint32_t bit = d0 & 7u;
        int i;
        for (i = 0; i < 64; i++) {
            a0 -= 1u;
            uint8_t b = rd8(m, a0);
            b &= (uint8_t)~(1u << bit);
            wr8(m, a0, b);
        }
    }

    /* 0x00B0FE lsl.w #$6, d3 : D3 low word <<= 6 */
    d3 = (d3 & 0xFFFF0000u) | (((d3 & 0xFFFFu) << 6) & 0xFFFFu);

    /* 0x00B100 add.w d3, d2 : D2 low word += D3 low word */
    d2 = (d2 & 0xFFFF0000u) | (((d2 & 0xFFFFu) + (d3 & 0xFFFFu)) & 0xFFFFu);

    /* 0x00B102 add.w d2, d2 : D2 low word *= 2 */
    d2 = (d2 & 0xFFFF0000u) | (((d2 & 0xFFFFu) + (d2 & 0xFFFFu)) & 0xFFFFu);

    /* 0x00B104 move.b (a0, d2.w), d0 : D0 low byte = byte at (A0 + D2) */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a0 + d2);

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] = sp + 4u;   /* rts pops the return address */

    return 0;
}
