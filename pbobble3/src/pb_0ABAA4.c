/* ROM 0x0ABAA4: draw ROUND banner and P1/P2 round win counts (0x41F852, 0x41F853) via Pb_002A70. */
#include "pb_auto.h"

/* ROM 0x0AE0BE: look up sprite entry D2.w in 0x0C80DC -> frame pointer A1 and attr D2.w. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000C80DCu;                      /* 0x0AE0BE */
    int16_t d2s = (int16_t)(uint16_t)r->d[2];
    uint16_t d2w;

    a1 = rd32(m, a1 + (uint32_t)(d2s * 4));         /* 0x0AE0C4 */
    d2w = rd16(m, a1);                              /* 0x0AE0C8 */
    if (d2w == 0xFFFFu) {                           /* 0x0AE0CA..0x0AE0CE (no capture reaches it yet, not counted) */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u); /* 0x0AE0D0..0x0AE0DA */
        r->d[2] = (uint32_t)d2w;
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    a1 += 4u;                                       /* 0x0AE0DE */
    r->a[1] = rd32(m, a1);                          /* 0x0AE0E4 */
    r->a[7] += 4u;                                  /* 0x0AE0E6 rts */
    return 0;
}

static int draw_sprite_entry(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, ret_pc);
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;
    return 0;
}

static int draw_win_count(const f3mem_t *m, f3regs_t *r, uint32_t addr,
                          uint16_t x_tens, uint16_t x_units,
                          uint32_t ret_tens1, uint32_t ret_tens2,
                          uint32_t ret_units1, uint32_t ret_units2)
{
    uint32_t d2 = (uint32_t)rd8(m, addr);
    uint32_t d3 = 0u;
    uint16_t d2w, d3w;
    int rc;

    d2w = (uint16_t)d2;
    d3w = (uint16_t)d3;
    while (d2w >= 10u) {
        d2w = (uint16_t)(d2w - 10u);
        d3w = (uint16_t)(d3w + 1u);
        if (d3w >= 10u) {
            d2w = 9u;
            d3w = 9u;
            break;
        }
    }
    d2 = set_word(d2, d2w);
    d3 = set_word(d3, d3w);

    if (d3w != 0u) {
        push_long(m, r, d2);                        /* movem.l d2,-(a7) */
        r->d[0] = set_word(r->d[0], x_tens);
        r->d[1] = set_word(r->d[1], 0x00D6u);
        r->d[2] = set_word(d2, 0x0027u);
        r->d[3] = d3;
        push_long(m, r, ret_tens1);
        if ((rc = Pb_0AE092(m, r)) < 0) return rc;
        if ((rc = draw_sprite_entry(m, r, ret_tens2)) < 0) return rc;
        d2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }

    d3 = set_word(d3, (uint16_t)d2);
    r->d[0] = set_word(r->d[0], x_units);
    r->d[1] = set_word(r->d[1], 0x00D6u);
    r->d[2] = set_word(d2, 0x0027u);
    r->d[3] = d3;
    push_long(m, r, ret_units1);
    if ((rc = Pb_0AE092(m, r)) < 0) return rc;
    return draw_sprite_entry(m, r, ret_units2);
}

int Pb_0ABAA4(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[1]);                       /* 0x0ABAA4 movem.l a1,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0070u);           /* 0x0ABAA8 */
    r->d[1] = set_word(r->d[1], 0x00D8u);           /* 0x0ABAAC */
    r->d[2] = set_word(r->d[2], 0x0026u);           /* 0x0ABAB0 */
    push_long(m, r, 0x000ABABAu);                   /* 0x0ABAB4 jsr $ae0be.l */
    if ((rc = sub_0AE0BE(m, r)) < 0) return rc;
    if ((rc = draw_sprite_entry(m, r, 0x000ABAD0u)) < 0) return rc; /* 0x0ABABA..0x0ABAD0 */

    /* 0x0ABAD4..0x0ABB5C: P1 wins */
    if ((rc = draw_win_count(m, r, 0x0041F852u, 0x0088u, 0x0090u,
                             0x000ABB14u, 0x000ABB2Au, 0x000ABB46u, 0x000ABB5Cu)) < 0) {
        return rc;
    }

    /* 0x0ABB60..0x0ABBE8: P2 wins */
    if ((rc = draw_win_count(m, r, 0x0041F853u, 0x00A8u, 0x00B0u,
                             0x000ABBA0u, 0x000ABBB6u, 0x000ABBD2u, 0x000ABBE8u)) < 0) {
        return rc;
    }

    r->a[1] = rd32(m, r->a[7]);                     /* 0x0ABBEC movem.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0ABBF0 rts */
    return 0;
}
