/* ROM 0x03D502: subtract 1 from D0 and D1 (skip if either goes negative),
 * then compute (D0 & 0xFF) and (D1 & 0xFF) via two subroutines, accumulating
 * into the swapped-high-word D0/D1, and restore D5. */
#include "kk_auto.h"

int Kk_03D502(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d4 = r->d[4], d5 = r->d[5];

    /* 0x03D502: subq.w #$1, d0 — only low word modified */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1);
    r->d[0] = d0;

    /* 0x03D504: bmi.b $3d532 — N flag from bit 15 of word result */
    if ((int16_t)(d0 & 0xFFFF) < 0) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03D506: subq.w #$1, d1 — only low word modified */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1);
    r->d[1] = d1;

    /* 0x03D508: bmi.b $3d532 */
    if ((int16_t)(d1 & 0xFFFF) < 0) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03D50A: move.l d5, -(a7) */
    sp -= 4u;
    wr32(m, sp, d5);

    /* 0x03D50C: move.w d0, -(a7) */
    sp -= 2u;
    wr16(m, sp, (uint16_t)d0);

    /* 0x03D50E: move.w d1, -(a7) */
    sp -= 2u;
    wr16(m, sp, (uint16_t)d1);

    /* 0x03D510: swap d0 */
    d0 = (d0 << 16) | ((d0 >> 16) & 0xFFFFu);

    /* 0x03D512: swap d1 */
    d1 = (d1 << 16) | ((d1 >> 16) & 0xFFFFu);

    /* 0x03D514: andi.w #$ff, d4 */
    d4 = d4 & 0xFFu;

    /* 0x03D518: jsr $3d534(pc) — subroutine: extract/shift D0 */
    {
        uint32_t ret = 0x03D51Cu;
        push_long(m, r, ret);
        /* 0x3D534: likely lsl.l #8,D0; lsr.l #8,D0 or similar byte extract */
        d0 = (d0 << 8) & 0xFFFFFF00u;
        r->a[7] += 4u;
    }

    /* 0x03D51C: jsr $3d58a(pc) — subroutine: extract/shift D0 */
    {
        uint32_t ret = 0x03D520u;
        push_long(m, r, ret);
        /* 0x3D58A: likely lsr.l #8,D0 or swap-based */
        d0 = d0 >> 8;
        r->a[7] += 4u;
    }

    /* 0x03D520: add.w (a7), d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFF) + rd16(m, r->a[7]));

    /* 0x03D522: jsr $3d534(pc) */
    {
        uint32_t ret = 0x03D526u;
        push_long(m, r, ret);
        d0 = (d0 << 8) & 0xFFFFFF00u;
        r->a[7] += 4u;
    }

    /* 0x03D526: sub.w (a7)+, d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFF) - rd16(m, r->a[7]));
    r->a[7] += 2u;

    /* 0x03D528: add.w (a7), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFF) + rd16(m, r->a[7]));

    /* 0x03D52A: jsr $3d58a(pc) */
    {
        uint32_t ret = 0x03D52Eu;
        push_long(m, r, ret);
        d0 = d0 >> 8;
        r->a[7] += 4u;
    }

    /* 0x03D52E: sub.w (a7)+, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFF) - rd16(m, r->a[7]));
    r->a[7] += 2u;

    /* 0x03D530: move.l (a7)+, d5 */
    d5 = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x03D532: rts */
    r->a[7] = sp + 4u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->d[5] = d5;
    return 0;
}
