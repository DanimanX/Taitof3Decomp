/* ROM 0x00DE2E: draw one horizontal band of the perspective-fx text. The word
 * at (A4) selects a mode: 0 -> records grow from A4+8 with D6 += 1 per step,
 * > 0 -> D6 -= 1 per step; negative returns at once. Each of the D7+1 records
 * holds a screen-space X (long, minus the camera at A5-0x2948), a divisor word,
 * a span length word and the glyph code. A record whose divided X leaves the
 * 0x70..0xE0 band opens a run; the run is drawn into the character buffer at
 * A5-0x5C8C (byte +0x388, tile from the word table at 0xFB6C, count word at +0)
 * and closed when the divided X comes back. The byte at A5-0x5D51 mirrors the
 * run (D0 = D3 - D6 instead of D6 - D3, and the other scan direction). */

#include "gl_auto.h"

/* divs.w with the 68k's overflow behaviour: Dn is left untouched when the
 * quotient does not fit, and the V flag is raised. */
static int s_divs_w(uint32_t *dn, int16_t div)
{
    int32_t num = (int32_t)*dn;
    int32_t q, rem;

    if (div == 0)
        return 1;
    q = num / (int32_t)div;
    if (q < -32768 || q > 32767)
        return 1;
    rem = num % (int32_t)div;
    *dn = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
    return 0;
}

/* 0x00DE38 / 0x00DF58 / 0x00E070 / 0x00E190: the four band blocks. s = +1 for
 * the mode-0 bands (0x00DE38, 0x00DF58), -1 for the mode->0 bands (0x00E070,
 * 0x00E190); flip selects the mirrored body (0x00DF58, 0x00E190). */
static void s_band(const f3mem_t *m, f3regs_t *r, int s, int flip)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0], a1, a2;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint16_t d6, d7;
    int ovf;
    uint16_t dw;

    /* band prologue: D6, D7 from the record, camera and glyph-table pointers */
    d6 = rd16(m, a4 + 2u);
    d7 = rd16(m, a4 + 4u);
    a4 += 8u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0070u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x00E0u;
    a1 = rd32(m, a5 - 0x2948u);
    a2 = a5 - 0x5C8Cu;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = 0x0000FB6Cu;

    /* first record of the run */
L_first:
    d1 = rd32(m, a4);
    a4 += 4u;
    d1 -= a1;
    ovf = s_divs_w(&d1, (int16_t)rd16(m, a4));
    a4 += 2u;
    if (ovf)
        goto L_ovf;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x0070u);
    if ((uint16_t)d1 >= 0x00E0u)
        goto L_off;
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;
    a4 += 2u;
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_next;
    goto L_end;

    /* continuation record (same band, still inside) */
L_mid:
    d1 = rd32(m, a4);
    a4 += 4u;
    d1 -= a1;
    ovf = s_divs_w(&d1, (int16_t)rd16(m, a4));
    a4 += 2u;
    if (ovf)
        goto L_ovf;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x0070u);
    if ((uint16_t)d1 >= 0x00E0u)
        goto L_off;
    d6 = (uint16_t)(d6 - (uint16_t)s);
    goto L_cmp;

    /* division overflow: skip the record */
L_ovf:
    d6 = (uint16_t)(d6 + (uint16_t)s);
    a4 += 2u;
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_first;
    goto L_end;

    /* left the band: park the cursor on the edge and adjust D6 */
L_off:
    d6 = (uint16_t)(d6 + (uint16_t)s);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 0x0070u);
    if (((uint16_t)d1 & 0x8000u) != 0u)
        d3 = (d3 & 0xFFFF0000u) | 0x0000u;
    else
        d3 = (d3 & 0xFFFF0000u) | 0x00DFu;
    a4 += 2u;
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_mid;
    goto L_end;

    /* next record, looking for the band edge of the run */
L_next:
    d1 = rd32(m, a4);
    a4 += 4u;
    d1 -= a1;
    ovf = s_divs_w(&d1, (int16_t)rd16(m, a4));
    a4 += 2u;
    if (ovf)
        goto L_end;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x0070u);
    if ((uint16_t)d1 >= 0x00E0u)
        goto L_edge;

L_cmp:
    if ((uint16_t)d1 == (uint16_t)d3)
        goto L_same;
    if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3)
        goto L_short;

    /* the band widens: draw from D3 up to D1 */
    /* fall through: the band widens */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a4);
    a4 += 2u;
    dw = flip ? (uint16_t)((uint16_t)d3 - (uint16_t)d6)
              : (uint16_t)((uint16_t)d6 - (uint16_t)d3);
    d0 = (d0 & 0xFFFF0000u) | dw;
    a0 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 2u;
    do {
        wr8(m, a0 + 0x388u, (uint8_t)d2);
        wr16(m, a0 + 0x1C4u, rd16(m, 0x0000FB6Cu + (uint32_t)(uint16_t)d2 * 2u));
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x01FFu);
        wr16(m, a0, (uint16_t)d0);
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u)
             | (uint16_t)((uint16_t)d0 + (flip ? 1u : 0xFFFFu));
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 1u);
    } while ((uint16_t)d3 != (uint16_t)d1);
    d6 = (uint16_t)(d6 + (uint16_t)s);
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_next;
    goto L_end;

    /* the band narrows: draw downward from D3 to D1 */
L_short:
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a4);
    a4 += 2u;
    dw = flip ? (uint16_t)((uint16_t)d3 - (uint16_t)d6)
              : (uint16_t)((uint16_t)d6 - (uint16_t)d3);
    d0 = (d0 & 0xFFFF0000u) | dw;
    a0 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 2u + 2u;
    do {
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x01FFu);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);
        d0 = (d0 & 0xFFFF0000u)
             | (uint16_t)((uint16_t)d0 + (flip ? 0xFFFFu : 1u));
        wr8(m, a0 + 0x388u, (uint8_t)d2);
        wr16(m, a0 + 0x1C4u, rd16(m, 0x0000FB6Cu + (uint32_t)(uint16_t)d2 * 2u));
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
    } while ((uint16_t)d3 != (uint16_t)d1);
    d6 = (uint16_t)(d6 + (uint16_t)s);
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_next;
    goto L_end;

    /* left the band from the other side: close the run on the edge glyph */
L_edge:
    if ((int16_t)(uint16_t)d1 <= 0x0070)
        d1 = (d1 & 0xFFFF0000u) | 0x00FFu;
    else
        d1 = (d1 & 0xFFFF0000u) | 0x00E0u;
    if ((uint16_t)d1 != (uint16_t)d3)
        goto L_cmp;             /* the ROM re-tests d1 against d3 (blt) here */
    goto L_end;

    /* same position as the last run: nothing to draw */
L_same:
    d6 = (uint16_t)(d6 + (uint16_t)s);
    a4 += 2u;
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_next;
    goto L_end;

L_end:
    r->a[4] = a4;
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    return;
}

int Gl_00DE2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t st;

    /* 0x00DE2E tst.w (a4) ; 0x00DE30 beq.b $de38 ; 0x00DE32 bpl.w $e070 ; 0x00DE36 rts */
    st = rd16(m, r->a[4]);
    if (st & 0x8000u) {
        r->a[7] += 4u;
        return 0;
    }
    if (st == 0u)
        s_band(m, r, 1, rd8(m, a5 - 0x5D51u) != 0u);    /* 0x00DE38 / 0x00DF58 */
    else
        s_band(m, r, -1, rd8(m, a5 - 0x5D51u) != 0u);   /* 0x00E070 / 0x00E190 */

    /* 0x00DE36 / 0x00E06E / 0x00E18E / 0x00E2A6 rts */
    r->a[7] += 4u;
    return 0;
}
