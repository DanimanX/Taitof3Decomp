/* ROM 0x0A61C2: animate 3 sprite overlay slots at 0x41CF70 (stride 0x10) using scale table 0x0A6332. */
#include "pb_auto.h"

static void step_overlay_slot(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                              uint16_t x_scale, int x_sub, uint16_t y_scale)
{
    uint32_t a1 = r->a[1];
    uint8_t idx = rd8(m, a0 + 8u);
    uint8_t v = rd8(m, a1 + (uint32_t)idx);
    uint32_t d0 = (uint32_t)v;
    uint32_t prod, q, rem, d1;
    uint8_t inv;

    wr8(m, a0, 1u);
    if (v == 0xFEu) {
        r->d[0] = d0;
        return;
    }

    prod = (uint32_t)v * (uint32_t)x_scale;
    q = prod / 0xFFu;
    rem = prod % 0xFFu;
    d1 = set_word(r->d[1], x_sub ? (uint16_t)(0x00A0u - (uint16_t)q)
                                 : (uint16_t)(0x00A0u + (uint16_t)q));
    wr16(m, a0 + 0x0Cu, (uint16_t)d1);

    idx = rd8(m, a0 + 8u);
    v = rd8(m, a1 + (uint32_t)idx);
    prod = (uint32_t)v * (uint32_t)y_scale;
    q = prod / 0xFFu;
    rem = prod % 0xFFu;
    d1 = set_word(d1, (uint16_t)(0x00B8u - (uint16_t)q));
    wr16(m, a0 + 0x0Eu, (uint16_t)d1);
    (void)rem;

    idx = rd8(m, a0 + 8u);
    v = rd8(m, a1 + (uint32_t)idx);
    inv = (uint8_t)(0xFFu - v);
    d1 = (uint32_t)inv;
    d0 = ((uint32_t)inv << 8) | (uint32_t)inv;
    wr16(m, a0 + 0x0Au, (uint16_t)d0);
    wr8(m, a0 + 8u, (uint8_t)(idx + 1u));

    r->d[0] = d0;
    r->d[1] = d1;
}

int Pb_0A61C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041CF70u;                      /* 0x0A61C2 lea.l $41cf70.l, a0 */

    r->a[1] = 0x000A6332u;                          /* 0x0A61C8 lea.l $a6332.l, a1 */
    step_overlay_slot(m, r, a0, 0x0060u, 1, 0x0030u); /* 0x0A61CE..0x0A623A */

    a0 += 0x10u;                                    /* 0x0A6240 adda.l #$10, a0 */
    step_overlay_slot(m, r, a0, 0x0034u, 1, 0x0048u); /* 0x0A6246..0x0A62B2 */

    a0 += 0x10u;                                    /* 0x0A62B8 adda.l #$10, a0 */
    step_overlay_slot(m, r, a0, 0x002Cu, 0, 0x0048u); /* 0x0A62BE..0x0A632A */

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0A6330 rts */
    return 0;
}
