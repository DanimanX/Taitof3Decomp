/* ROM 0x0B6644: draw 3-player/mode leaderboard entries (labels, rank digits/dashes, character icons, scores, initials). */
#include "pb_auto.h"

static int pb_0B6644_draw_spr(const f3mem_t *m, f3regs_t *r, uint32_t ptr, uint16_t x, uint16_t y, uint16_t pal, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, pal);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0u);
    push_long(m, r, ptr);
    push_long(m, r, ret_pc);
    rc = Pb_002A70(m, r);
    r->a[7] += 14u;
    return rc;
}

static int pb_0B6644_glyph(const f3mem_t *m, f3regs_t *r, uint8_t ch, uint32_t ret_pc)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
    push_long(m, r, ret_pc);
    return Pb_0A9326(m, r);
}

int Pb_0B6644(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t glyph_ret[3] = { 0x000B6942u, 0x000B69A2u, 0x000B6A02u };
    static const uint32_t spr_ret0[3]  = { 0x000B6962u, 0x000B69C2u, 0x000B6A22u };
    static const uint32_t spr_ret1[3]  = { 0x000B6980u, 0x000B69E0u, 0x000B6A40u };
    uint32_t entry_sp = r->a[7];
    int rc;

    wr16(m, 0x0041F76Cu, 3u);                      /* 0x0B6644 move.w #$3, $41f76c.l */
    r->a[0] = 0x0041F040u;                          /* 0x0B664C lea.l $41f040.l, a0 */
    r->a[2] = 0x000B6AEAu;                          /* 0x0B6652 lea.l $b6aea.l, a2 */
    r->d[0] = set_word(r->d[0], 0u);                /* 0x0B6658 clr.w d0 */

    do {                                            /* 0x0B665A..0x0B669C */
        uint8_t kind;

        push_long(m, r, r->a[2]);
        push_long(m, r, r->d[0]);                   /* 0x0B665A movem.l d0/a2, -(a7) */
        r->a[1] = rd32(m, r->a[2] + (uint32_t)(int16_t)r->d[0] * 4u); /* 0x0B665E */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[1])); /* 0x0B6662 */
        r->a[1] += 2u;
        r->d[2] = set_word(r->d[2], rd16(m, r->a[1])); /* 0x0B6664 */
        r->a[1] += 2u;
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + rd16(m, 0x0041F816u)); /* 0x0B6666 */
        kind = rd8(m, r->a[1]);                     /* 0x0B666C */
        r->a[1] += 1u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | kind;
        push_long(m, r, 0x000B6690u);
        if (kind == 0u) {
            rc = Pb_0A9BF8(m, r);                   /* 0x0B6682 */
        } else if (kind == 1u) {
            rc = Pb_0A9D4E(m, r);                   /* 0x0B668A */
        } else {
            rc = Pb_0A9DAA(m, r);                   /* 0x0B667A */
        }
        if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7]);
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;                              /* 0x0B6690 movem.l (a7)+, d0/a2 */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + 1u); /* 0x0B6694 */
    } while ((uint16_t)r->d[0] < 0x16u);            /* 0x0B6698..0x0B669C */

    r->a[2] = 0x000B6C08u;                          /* 0x0B669E */
    r->d[0] = set_word(r->d[0], 4u);                /* 0x0B66A4 */
    wr8(m, 0x0041F871u, 1u);                        /* 0x0B66A8 */

    do {                                            /* 0x0B66B0..0x0B6A5C */
        uint8_t val, icon;
        uint16_t init_pal;

        push_long(m, r, r->d[0]);                   /* 0x0B66B0 movem.l d0, -(a7) */
        val = rd8(m, r->a[0] + 4u);                 /* 0x0B66B4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | val;
        if ((rd16(m, 0x0041F76Cu) == 1u && val < 0x1Fu) ||
            (rd16(m, 0x0041F76Cu) != 1u && val < 0x0Bu)) {
            /* 0x0B67B8: draw decimal value */
            r->d[3] = set_word(r->d[3], 0u);        /* 0x0B67B8 */
            while ((uint8_t)r->d[0] >= 0x0Au) {     /* 0x0B67BA..0x0B67C8 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x0Au);
                r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] + 1u);
            }
            r->d[1] = set_word(r->d[1], rd16(m, r->a[2])); /* 0x0B67CA */
            r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 2u) + rd16(m, 0x0041F816u)); /* 0x0B67CC */
            if ((uint16_t)r->d[3] != 0u) {          /* 0x0B67D6 */
                push_long(m, r, r->d[2]);
                push_long(m, r, r->d[1]);
                push_long(m, r, r->d[0]);           /* 0x0B67DA movem.l d0-d2, -(a7) */
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x30u); /* 0x0B67DE */
                rc = pb_0B6644_glyph(m, r, (uint8_t)r->d[3], 0x000B67EEu);
                if (rc < 0) return rc;
                r->d[0] = rd32(m, r->a[7]);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->a[7] += 12u;                     /* 0x0B67EE movem.l (a7)+, d0-d2 */
                rc = pb_0B6644_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B680Au);
                if (rc < 0) return rc;
            }
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x10u); /* 0x0B680E */
            push_long(m, r, r->d[2]);
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);               /* 0x0B6812 movem.l d0-d2, -(a7) */
            rc = pb_0B6644_glyph(m, r, (uint8_t)((uint8_t)r->d[0] + 0x30u), 0x000B6824u);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;                         /* 0x0B6824 movem.l (a7)+, d0-d2 */
            rc = pb_0B6644_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B6840u);
            if (rc < 0) return rc;
        } else {
            /* 0x0B66D6: draw "---" rank markers */
            r->d[1] = set_word(r->d[1], rd16(m, r->a[2])); /* 0x0B66D6 */
            r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 2u) + rd16(m, 0x0041F816u)); /* 0x0B66D8 */
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u); /* 0x0B66E2 */
            r->a[1] = 0x00015402u;                  /* 0x0B66E6 */
            rc = pb_0B6644_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B6704u);
            if (rc < 0) return rc;
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x10u); /* 0x0B6708 */
            r->a[1] = 0x00015470u;                  /* 0x0B670C */
            rc = pb_0B6644_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B672Au);
            if (rc < 0) return rc;
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x10u); /* 0x0B672E */
            r->a[1] = 0x00015470u;                  /* 0x0B6732 */
            rc = pb_0B6644_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B6750u);
            if (rc < 0) return rc;
        }

        /* 0x0B6844: draw icon backdrop and character portrait */
        icon = rd8(m, r->a[0] + 8u);                /* 0x0B684C */
        r->d[0] = (uint32_t)icon;                   /* 0x0B684A moveq #$0, d0 */
        r->d[2] = set_word(r->d[2], rd16(m, 0x000B6A82u + (uint32_t)(int16_t)r->d[0] * 2u)); /* 0x0B6850 */
        r->a[1] = rd32(m, 0x000B6A62u + (uint32_t)(int16_t)r->d[0] * 4u); /* 0x0B685A */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u)); /* 0x0B685E */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 6u)); /* 0x0B6862 */
        push_long(m, r, r->d[2]);
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);                   /* 0x0B6866 movem.l d0-d2, -(a7) */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 8u); /* 0x0B686A */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 8u + rd16(m, 0x0041F816u)); /* 0x0B686E..0x0B6872 */
        rc = pb_0B6644_draw_spr(m, r, 0x0001F06Au, (uint16_t)r->d[0], (uint16_t)r->d[1], 0x0166u, 0x000B6894u);
        if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7]);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;                             /* 0x0B6898 movem.l (a7)+, d0-d2 */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + rd16(m, 0x0041F816u)); /* 0x0B689C */
        rc = pb_0B6644_draw_spr(m, r, r->a[1], (uint16_t)r->d[0], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x000B68B8u);
        if (rc < 0) return rc;

        /* 0x0B68BC: draw score digits via 0AB2CA (bsr 0AB2D2 ; bra 0AB596) */
        push_long(m, r, r->a[2]);                   /* 0x0B68BC movem.l a2, -(a7) */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u)); /* 0x0B68C0 */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 10u) + rd16(m, 0x0041F816u)); /* 0x0B68C4..0x0B68C8 */
        r->a[2] = r->a[0];                          /* 0x0B68CE */
        push_long(m, r, 0x000B68D6u);               /* 0x0B68D0 jsr $ab2ca.l */
        push_long(m, r, 0x000AB2CEu);               /* 0x0AB2CA bsr.w $ab2d2 */
        rc = Pb_0AB2D2(m, r);
        if (rc < 0) return rc;
        rc = Pb_0AB596(m, r);                       /* 0x0AB2CE bra.w $ab596 */
        if (rc < 0) return rc;
        r->a[2] = rd32(m, r->a[7]);
        r->a[7] += 4u;                              /* 0x0B68D6 movem.l (a7)+, a2 */

        /* 0x0B68DA: draw 3-character initials */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 12u)); /* 0x0B68DA */
        r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 14u) + rd16(m, 0x0041F816u)); /* 0x0B68DE */
        r->d[3] = set_word(r->d[3], 0u);            /* 0x0B68E8 */
        if (rd16(m, 0x0041F772u) == 0x000Bu && rd16(m, 0x0041F774u) == 1u) {
            uint8_t rank_idx = rd8(m, 0x0041F871u); /* 0x0B68FE */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rank_idx;
            if (rank_idx == rd8(m, 0x0041F870u)) {  /* 0x0B6904..0x0B690A */
                goto draw_initials;
            }
        }
        if (rd8(m, r->a[0] + 5u) == 0x4Eu && rd8(m, r->a[0] + 6u) == 0x41u && rd8(m, r->a[0] + 7u) == 0x4Bu) {
            r->d[3] = set_word(r->d[3], 1u);        /* 0x0B690C..0x0B6924 */
        }
    draw_initials:
        init_pal = ((uint16_t)r->d[3] != 0u) ? 0x012Eu : 0x0130u;
        for (int i = 0; i < 3; i++) {
            uint8_t c = rd8(m, r->a[0] + 5u + (uint32_t)i);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | c;
            if (c != 0u && c != 0x20u) {
                push_long(m, r, r->d[3]);
                push_long(m, r, r->d[2]);
                push_long(m, r, r->d[1]);
                push_long(m, r, r->d[0]);           /* movem.l d0-d3, -(a7) */
                rc = pb_0B6644_glyph(m, r, c, glyph_ret[i]);
                if (rc < 0) return rc;
                r->d[0] = rd32(m, r->a[7]);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;                     /* movem.l (a7)+, d0-d3 */
                rc = pb_0B6644_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], init_pal,
                                        ((uint16_t)r->d[3] != 0u) ? spr_ret1[i] : spr_ret0[i]);
                if (rc < 0) return rc;
            }
            if (i < 2) {
                r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x10u);
            }
        }

        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;                              /* 0x0B6A44 movem.l (a7)+, d0 */
        wr8(m, 0x0041F871u, (uint8_t)(rd8(m, 0x0041F871u) + 1u)); /* 0x0B6A48 */
        r->a[0] += 0x10u;                           /* 0x0B6A50 */
        r->a[2] += 0x10u;                           /* 0x0B6A56 */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 1u); /* 0x0B6A5C */
    } while ((uint16_t)r->d[0] != 0xFFFFu);

    r->a[7] = entry_sp + 4u;                        /* 0x0B6A60 rts */
    return 0;
}
