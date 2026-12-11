/* ROM 0x0142DC: initialize stage-3 perspective-text transition counter and fall through to 0x0142E8. */
#include "gl_auto.h"

/* divs.w with 68k overflow behaviour: leaves Dn unchanged and returns 1 on overflow. */
static int divs_w_00E2A8(uint32_t *dn, int16_t div)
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

/* ROM 0x00E2A8: draw one horizontal band of perspective-fx glyphs into A5-0x5C8C. */
static int sub_00E2A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t st = rd16(m, a4);                      /* 0x00E2A8 tst.w (a4) */
    int s, flip;
    uint32_t a0 = r->a[0], a1, a2;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint16_t d6, d7;
    int ovf;
    uint16_t dw;

    if ((st & 0x8000u) != 0u) {                     /* 0x00E2AA..0x00E2B0 */
        r->a[7] += 4u;
        return 0;
    }
    s = (st == 0u) ? 1 : -1;                        /* 0x00E2AA beq.b $e2b2 / 0x00E2AC bpl.w $e4ce */
    flip = (rd8(m, a5 - 0x5D51u) != 0u) ? 1 : 0;    /* 0x00E2B2 / 0x00E4CE tst.b -$5d51(a5) */

    d6 = rd16(m, a4 + 2u);                          /* 0x00E2BA / 0x00E3C4 / 0x00E4D6 */
    d7 = rd16(m, a4 + 4u);
    a4 += 8u;
    r->d[4] = set_word(r->d[4], 0x0070u);
    r->d[5] = set_word(r->d[5], 0x00E0u);
    a1 = rd32(m, a5 - 0x2948u);
    a2 = a5 - 0x5C8Cu;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = 0x0000FB6Cu;

L_first:
    d1 = rd32(m, a4);
    a4 += 4u;
    d1 -= a1;
    ovf = divs_w_00E2A8(&d1, (int16_t)rd16(m, a4));
    a4 += 2u;
    if (ovf)
        goto L_ovf;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x0070u));
    if ((uint16_t)d1 >= 0x00E0u)
        goto L_off;
    d3 = set_word(d3, (uint16_t)d1);
    a4 += 2u;
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_next;
    goto L_end;

L_mid:
    d1 = rd32(m, a4);
    a4 += 4u;
    d1 -= a1;
    ovf = divs_w_00E2A8(&d1, (int16_t)rd16(m, a4));
    a4 += 2u;
    if (ovf)
        goto L_ovf;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x0070u));
    if ((uint16_t)d1 >= 0x00E0u)
        goto L_off;
    d6 = (uint16_t)(d6 - (uint16_t)s);
    goto L_cmp;

L_ovf:
    d6 = (uint16_t)(d6 + (uint16_t)s);
    a4 += 2u;
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_first;
    goto L_end;

L_off:
    d6 = (uint16_t)(d6 + (uint16_t)s);
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x0070u));
    if (((uint16_t)d1 & 0x8000u) != 0u)
        d3 = 0u;                                    /* moveq #$0, d3 */
    else
        d3 = set_word(d3, 0x00DFu);
    a4 += 2u;
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_mid;
    goto L_end;

L_next:
    d1 = rd32(m, a4);
    a4 += 4u;
    d1 -= a1;
    ovf = divs_w_00E2A8(&d1, (int16_t)rd16(m, a4));
    a4 += 2u;
    if (ovf)
        goto L_end;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x0070u));
    if ((uint16_t)d1 >= 0x00E0u)
        goto L_edge;

L_cmp:
    if ((uint16_t)d1 == (uint16_t)d3)
        goto L_same;
    if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3)
        goto L_short;

    d2 = set_word(d2, rd16(m, a4));
    a4 += 2u;
    dw = flip ? (uint16_t)((uint16_t)d3 - d6)
              : (uint16_t)(d6 - (uint16_t)d3);
    d0 = set_word(d0, dw);
    a0 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 2u;
    do {
        wr8(m, a0 + 0x388u, (uint8_t)d2);
        wr16(m, a0 + 0x1C4u, rd16(m, 0x0000FB6Cu + (uint32_t)(uint16_t)d2 * 2u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x01FFu));
        wr16(m, a0, (uint16_t)d0);
        a0 += 2u;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (flip ? 1u : 0xFFFFu)));
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u));
    } while ((uint16_t)d3 != (uint16_t)d1);
    d6 = (uint16_t)(d6 + (uint16_t)s);
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_next;
    goto L_end;

L_short:
    d2 = set_word(d2, rd16(m, a4));
    a4 += 2u;
    dw = flip ? (uint16_t)((uint16_t)d3 - d6)
              : (uint16_t)(d6 - (uint16_t)d3);
    d0 = set_word(d0, dw);
    a0 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 2u + 2u;
    do {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x01FFu));
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (flip ? 0xFFFFu : 1u)));
        wr8(m, a0 + 0x388u, (uint8_t)d2);
        wr16(m, a0 + 0x1C4u, rd16(m, 0x0000FB6Cu + (uint32_t)(uint16_t)d2 * 2u));
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));
    } while ((uint16_t)d3 != (uint16_t)d1);
    d6 = (uint16_t)(d6 + (uint16_t)s);
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_next;
    goto L_end;

L_edge:
    if ((int16_t)(uint16_t)d1 <= 0x0070)
        d1 = 0xFFFFFFFFu;                           /* moveq #$ff, d1 */
    else
        d1 = set_word(d1, 0x00E0u);
    if ((uint16_t)d1 != (uint16_t)d3)
        goto L_cmp;
    goto L_end;

L_same:
    d6 = (uint16_t)(d6 + (uint16_t)s);
    a4 += 2u;
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu)
        goto L_next;

L_end:
    r->a[4] = a4;
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;
    return 0;
}

int Gl_0142DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr16(m, a4 + 0x40u, 0x0011u);                   /* 0x0142DC move.w #$11, $40(a4) */
    wr32(m, a4, 0x000142E8u);                       /* 0x0142E2 move.l #$142e8, (a4) */

    /* 0x0142E8 fallthrough */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) < 0) {       /* 0x0142E8 tst.w -$5ce4(a5) ; 0x0142EC bpl.b $142f4 */
        /* 0x0142EE..0x014322 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr32(m, a5 - 0x7F44u, rd32(m, a5 - 0x7F44u) + 0x00015000u); /* 0x0142F4 addi.l #$15000, -$7f44(a5) */
    wr32(m, a5 - 0x7F48u, rd32(m, a5 - 0x7F48u) - 0x00010000u); /* 0x0142FC subi.l #$10000, -$7f48(a5) */

    push_long(m, r, a4);                            /* 0x014304 move.l a4, -(a7) */
    r->a[4] = 0x004028C0u;                          /* 0x014306 lea.l $4028c0.l, a4 */
    push_long(m, r, 0x00014312u);                   /* 0x01430C jsr $e2a8.l */
    if (sub_00E2A8(m, r) < 0)
        return -1;

    r->a[4] = 0x004030C0u;                          /* 0x014312 lea.l $4030c0.l, a4 */
    push_long(m, r, 0x0001431Eu);                   /* 0x014318 jsr $de2e.l */
    if (Gl_00DE2E(m, r) < 0)
        return -1;

    r->a[4] = rd32(m, r->a[7]);                     /* 0x01431E movea.l (a7)+, a4 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x014320 rts */
    return 0;
}
