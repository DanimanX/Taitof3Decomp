/* ROM 0x0457F4: the "PUSH START"-style message line at text RAM 0x610D3C:
 * on the version word *(0x0FFFFE) == 2 with A5+0x1FA set and a credit change
 * pending (A5-0x7DA6 != A5-0x7DA4), the text block 0x084BE8 is drawn while
 * A5-0x7DDE is set, or a player is in state 3 and the credits do not exceed
 * A5-0x7DD4; otherwise the countdown A5-0x326A shows the block
 * *(0x045886+4*A5-0x7DDE) until it runs out. Else the line is cleared. */
#include "bb_auto.h"

int Bb_0457F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], src, a0;
    uint16_t d0;
    int i;

    if (rd16(m, 0x000FFFFEu) == 2u && rd8(m, a5 + 0x1FAu) != 0u) { /* 0x0457F4 / 0x0457FE */
        d0 = rd16(m, a5 - 0x7DA6u);            /* 0x045804 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != rd16(m, a5 - 0x7DA4u)) {     /* 0x045808 */
            if (rd16(m, a5 - 0x7DDEu) == 0u) { /* 0x04580E */
                if (rd8(m, a5 - 0x3280u) != 3u && rd8(m, a5 - 0x327Fu) != 3u) /* 0x045814 / 0x04581C */
                    goto clear;
                if ((int16_t)d0 > (int16_t)rd16(m, a5 - 0x7DD4u)) /* 0x045824 cmp.w ; bgt */
                    goto clear;
            }
            src = 0x00084BE8u;                 /* 0x04582A pea */
            goto draw;
        }
    }
    {
        uint8_t c = rd8(m, a5 - 0x326Au);      /* 0x045832 */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | c;
        if (c == 0u)
            goto clear;
        c = (uint8_t)(c - 1u);                 /* 0x045838 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | c;
        wr8(m, a5 - 0x326Au, c);               /* 0x04583A */
        if (c == 0u)
            goto clear;
        d0 = rd16(m, a5 - 0x7DDEu);            /* 0x045840 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        src = rd32(m, 0x00045886u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x045844 */
    }
draw:
    r->a[7] -= 4u; wr32(m, r->a[7], src);      /* the source block */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x011Cu);  /* 0x045848 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x00610D3Cu); /* 0x04584C */
    push_long(m, r, 0x00045858u);              /* 0x045852 jsr 0x01B434 */
    Bb_01B434_copy(m, r);
    r->a[7] += 0x0Au;                          /* 0x045858 lea $a(a7),a7 */
    goto out;
clear:
    a0 = 0x00610D3Cu;                          /* 0x045860 */
    for (i = 0; i < 5; i++, a0 += 4u)
        wr32(m, a0, 0u);                       /* 0x045866-0x04587E */
    r->a[0] = a0;
out:
    r->a[7] += 4u;                             /* 0x045884 rts */
    return 0;
}
