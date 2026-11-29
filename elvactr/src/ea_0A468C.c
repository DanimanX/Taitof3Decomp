/* ROM 0x0A468C: check both players' start inputs and update the tile display. */
#include "ea_auto.h"

static void check_credits(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A478E: select the credit query using D1 as a memory bit index. */
    uint32_t a5 = r->a[5];
    unsigned mask = 1u << (r->d[1] & 7u);

    if ((rd8(m, a5 - 0x6105u) & mask) == 0u) {
        if (rd8(m, a5 - 0x7F2Du) != 0u)
            goto disabled;
        push_long(m, r, 0x0A47A0u);
        Ea_000AD6(m, r);
    } else {
        /* 0x0A47A4 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);
        if (rd8(m, a5 - 0x7F2Eu) != 0u) {
            if (rd8(m, a5 - 0x7F2Du) != 0u)
                goto disabled;
            push_long(m, r, 0x0A47BAu);
            Ea_000B00(m, r);
        }
    }
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    r->a[7] += 4u;
    return;

disabled:
    /* 0x0A47BE */
    r->d[0] = set_word(r->d[0], 0u);
    r->d[1] = set_word(r->d[1], 0u);
    r->a[7] += 4u;
}

static void draw_start_text(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A4A1C */
    push_word(m, r, 5u);
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x0A4E3Au);
    push_long(m, r, 0x0A4A2Eu);
    Ea_0069F4(m, r);
    r->a[7] += 10u;
    wr16(m, r->a[5] - 0x6100u, 0x3Cu);
    wr16(m, r->a[5] - 0x60FEu, 0u);
    r->a[7] += 4u;
}

static void start_display(const f3mem_t *m, f3regs_t *r, unsigned player)
{
    /* 0x0A46E6 / 0x0A473A: save D0-D3 and draw the player's heading. */
    for (unsigned i = 4; i > 0;)
        push_long(m, r, r->d[--i]);
    r->d[2] = 0x61C086u + 0x22u * player;
    push_long(m, r, 0x0A46F4u + 0x54u * player);
    draw_start_text(m, r);

    /* 0x0A46F4 / 0x0A4748: draw the extra row when enabled. */
    if ((int16_t)rd16(m, r->a[5] - 0x6104u) >= 0) {
        uint32_t tiles = 0x61C082u + 0x44u * player;
        for (unsigned i = 0; i < 4; ++i)
            wr16(m, tiles + 2u * i, (uint16_t)(0x6FCu + i));
        push_word(m, r, 3u);
        push_long(m, r, 0x61C100u + 0x44u * player);
        push_long(m, r, 0x0A4ED8u);
        push_long(m, r, 0x0A4730u + 0x54u * player);
        Ea_0069F4(m, r);
        r->a[7] += 10u;
    }

    /* 0x0A4734 / 0x0A4788: MOVEM restore. */
    for (unsigned i = 0; i < 4; ++i, r->a[7] += 4u)
        r->d[i] = rd32(m, r->a[7]);
}

int Ea_0A468C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0A468C: test player one's availability and start input. */
    if ((rd8(m, a5 - 0x6105u) & 1u) == 0u) {
        r->d[1] = set_word(r->d[1], 2u);
        push_long(m, r, 0x0A469Cu);
        check_credits(m, r);
        if ((uint8_t)r->d[1] == 0u) {
            r->d[3] = set_word(r->d[3], 0u);
            r->d[2] = set_word(r->d[2], 0u);
            if ((rd8(m, a5 - 0x7F48u) & 0x80u) == 0u) {
                start_display(m, r, 0u);
                goto done;
            }
        }
        r->d[3] = set_word(r->d[3], 0xFFFFu);
    }

    /* 0x0A46B4: test player two when the cabinet and mode allow it. */
    if ((rd8(m, a5 - 0x7F32u) & 1u) == 0u &&
        (rd8(m, a5 - 0x6105u) & 2u) == 0u) {
        r->d[1] = set_word(r->d[1], 3u);
        push_long(m, r, 0x0A46CCu);
        check_credits(m, r);
        if ((uint8_t)r->d[1] == 0u) {
            r->d[3] = set_word(r->d[3], 1u);
            r->d[2] = set_word(r->d[2], 1u);
            if ((rd8(m, a5 - 0x7F44u) & 0x80u) == 0u) {
                start_display(m, r, 1u);
                goto done;
            }
        }
        r->d[3] = set_word(r->d[3], 0xFFFFu);
    }

done:
    r->a[7] += 4u; /* 0x0A46E4 / 0x0A4738 / 0x0A478C */
    return 0;
}
