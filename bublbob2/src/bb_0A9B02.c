/* ROM 0x0A9B02: decrement bonus timers A5+0x6CF0 and A5+0x6CF1 while >= 0;
 * if A5+0x6A64 != 0 and bit 1 of A5+0x6A61 was set, trigger bonus music
 * (0x0F42E6), palette flag 0x443F84, and bonus overlay via 0x042694. */
#include "bb_auto.h"

int Bb_0A9B02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b;

    if ((int8_t)rd8(m, a5 + 0x6CF0u) >= 0)              /* 0x0A9B02-0x0A9B06 */
        wr8(m, a5 + 0x6CF0u, (uint8_t)(rd8(m, a5 + 0x6CF0u) - 1u)); /* 0x0A9B08 */
    if ((int8_t)rd8(m, a5 + 0x6CF1u) >= 0)              /* 0x0A9B0C-0x0A9B10 */
        wr8(m, a5 + 0x6CF1u, (uint8_t)(rd8(m, a5 + 0x6CF1u) - 1u)); /* 0x0A9B12 */

    if (rd8(m, a5 + 0x6A64u) == 0u)                     /* 0x0A9B16-0x0A9B1A */
        goto out;
    b = rd8(m, a5 + 0x6A61u);                           /* 0x0A9B1C bclr #1,$6a61(a5) */
    wr8(m, a5 + 0x6A61u, (uint8_t)(b & ~0x02u));
    if ((b & 0x02u) == 0u)                              /* 0x0A9B22 beq */
        goto out;

    /* 0x0A9B24 (no capture reaches it yet, not counted) */
    if (rd8(m, a5 - 0x7E62u) == 0u &&                   /* 0x0A9B24 */
        rd8(m, a5 + 0x021Cu) != 0u &&                   /* 0x0A9B2A */
        rd8(m, a5 - 0x326Bu) != 2u) {                   /* 0x0A9B30 */
        /* 0x0A9B38 move.w #$78,-(a7); cmpi.w #$8b,(a7); adda.w #2,a7; bne $a9b58 */
        goto skip_sound;
    }
    wr16(m, a5 - 0x32B4u, 0x0078u);                     /* 0x0A9B46 */
    push_word(m, r, 0x0078u);                           /* 0x0A9B4C */
    push_long(m, r, 0x000A9B56u);                       /* 0x0A9B50 jsr $f42e6 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                      /* 0x0A9B56 addq.l #2,a7 */

skip_sound:
    wr32(m, 0x00443F84u, 0x00FF0000u);                  /* 0x0A9B58 */
    return -1;                                          /* 0x0A9B78 jsr $42694 (untranslated) */

out:
    r->a[7] += 4u;                                      /* 0x0A9B82 rts */
    return 0;
}
