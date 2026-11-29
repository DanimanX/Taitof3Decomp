/* ROM 0x14712E: poke one 16-bit colour from A4+0x18 (byte shifted up 8, low
 * byte 0x80) into the two pairs of palette/register blocks at 0x628630 +
 * 0x628430 (or 0x6287D0 + 0x6285D0 when A5-0x7EC2 is set), one word each. */
#include "ea_auto.h"

/* One dbra pass of the ROM: D1 = 0, so the body runs exactly once. `predec`
 * selects `move.w d2,-(a0)` over `move.w d2,(a0)+`; returns the final A0. */
static uint32_t s_poke(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                       uint16_t v, int predec)
{
    r->d[1] = set_word(r->d[1], 0u);               /* move.w #$0,d1 */
    for (;;) {
        if (predec) {
            a0 -= 2u;
            wr16(m, a0, v);                        /* move.w d2,-(a0) */
        } else {
            wr16(m, a0, v);                        /* move.w d2,(a0)+ */
            a0 += 2u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* dbra d1 */
        if ((uint16_t)r->d[1] == 0xFFFFu)
            break;
    }
    return a0;
}

int Ea_14712E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a0;

    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x0018u)); /* 0x14712E move.w $18(a4),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8)); /* 0x147132 lsl.w #$8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(((uint16_t)r->d[0] & 0xFF00u) | 0x0080u)); /* 0x147134 move.b #$80,d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x14714A move.w d0,d2 */

    if (rd16(m, a5 - 0x7EC2u) != 0u) {             /* 0x147138 tst.w -$7ec2(a5) ; bne.w $147156 */
        a0 = 0x006287D0u;                          /* 0x147156 lea.l $6287d0.l,a0 */
        r->a[0] = s_poke(m, r, a0, (uint16_t)r->d[2], 1); /* 0x147162 move.w d2,-(a0) */
    } else {
        a0 = 0x00628630u;                          /* 0x147140 lea.l $628630.l,a0 */
        r->a[0] = s_poke(m, r, a0, (uint16_t)r->d[2], 0); /* 0x14714C move.w d2,(a0)+ */
    }

    if (rd16(m, a5 - 0x7EC2u) != 0u) {             /* 0x147168 tst.w -$7ec2(a5) ; bne.w $147186 */
        a0 = 0x006285D0u;                          /* 0x147186 lea.l $6285d0.l,a0 */
        r->a[0] = s_poke(m, r, a0, (uint16_t)r->d[2], 1); /* 0x147192 move.w d2,-(a0) */
    } else {
        a0 = 0x00628430u;                          /* 0x147170 lea.l $628430.l,a0 */
        r->a[0] = s_poke(m, r, a0, (uint16_t)r->d[2], 0); /* 0x14717C move.w d2,(a0)+ */
    }
    (void)a0;
    r->a[7] = sp + 4u;                             /* 0x147198 rts */
    return 0;
}
