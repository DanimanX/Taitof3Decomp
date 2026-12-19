/* ROM 0x02A5A2: read two 16-bit values from pointers at A2+$116/$11A,
 * compute (val1 & ~val2) << 16 | val3 into D0 */
#include "kk_auto.h"

int Kk_02A5A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x02A5A2: movea.l $116(a2), a0 */
    uint32_t a0 = rd32(m, a2 + 0x116u);
    /* 0x02A5A6: movea.l $11a(a2), a1 */
    uint32_t a1 = rd32(m, a2 + 0x11Au);

    /* 0x02A5AA: move.b (a1), d1 — load byte from a1 into low byte of D1 */
    uint32_t d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a1);
    /* 0x02A5AC: lsl.w #$8, d1 — shift low word left by 8 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d1 & 0xFFFFu) << 8);

    /* 0x02A5AE: move.b (a0), d1 — overwrite low byte of D1 with byte from a0 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a0);

    /* 0x02A5B0: move.b $1(a1), d0 — load byte from a1+1 into low byte of D0 */
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a1 + 1u);
    /* 0x02A5B4: lsl.w #$8, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d0 & 0xFFFFu) << 8);

    /* 0x02A5B6: move.b $1(a0), d0 — overwrite low byte of D0 with byte from a0+1 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0 + 1u);

    /* 0x02A5BA: not.w d0 — bitwise NOT of low word */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(~(uint16_t)(d0 & 0xFFFFu));

    /* 0x02A5BC: and.w d1, d0 — AND low words */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d0 & 0xFFFFu) & (uint16_t)(d1 & 0xFFFFu));

    /* 0x02A5BE: swap d0 — swap high and low words */
    d0 = (d0 << 16) | (d0 >> 16);

    /* 0x02A5C0: move.b $1(a1), d0 — load byte from a1+1 into low byte of D0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a1 + 1u);

    /* 0x02A5C4: lsl.w #$8, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d0 & 0xFFFFu) << 8);

    /* 0x02A5C6: move.b $1(a0), d0 — overwrite low byte of D0 with byte from a0+1 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0 + 1u);

    /* 0x02A5CA: not.w d0 — bitwise NOT of low word */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(~(uint16_t)(d0 & 0xFFFFu));

    /* 0x02A5CC: rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
