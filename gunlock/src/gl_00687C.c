/* ROM 0x00687C: draw the test-mode configuration menu screen. */
#include "gl_auto.h"

/* ROM 0x001D58: draw the inline text and replace the stacked return PC. */
static void draw_inline_text(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                         /* 0x001D58 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);              /* 0x001D5A */
        r->d[1] = (r->d[1] & ~0xFFu) | glyph;
        if (glyph == 0u)                                /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001D5E */
        r->a[0] += 0x80u;                               /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                    /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E */
    r->a[7] += 4u;                                      /* 0x001D70 */
}

/* ROM 0x001D72: draw null-terminated string at A1 into text tilemap A0. */
static void draw_str_a1(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++);                 /* 0x001D72 */
        r->d[1] = (r->d[1] & ~0xFFu) | ch;
        if (ch == 0u)                                   /* 0x001D74 */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001D76 */
        r->a[0] += 0x80u;                               /* 0x001D78, 0x001D7C */
    }
    r->a[7] += 4u;                                      /* 0x001D7E */
}

/* ROM 0x001E5A: draw the low hexadecimal nibble of D0.b. */
static void draw_hex_nibble(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x001E5A */
    push_word(m, r, 0u);                                /* 0x001E5C */
    uint8_t glyph = rd8(m, 0x001E90u + (r->d[0] & 0xFu)); /* 0x001E60..0x001E7C */
    r->d[1] = (r->d[1] & ~0xFFu) | glyph;
    wr16(m, r->a[0], (uint16_t)r->d[1]);                /* 0x001E80 */
    r->a[0] += 0x80u;                                   /* 0x001E82 */
    wr16(m, r->a[7], 0xFFFFu);                          /* 0x001E86, 0x001E88 */
    r->a[7] += 2u;                                      /* 0x001E8A */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));      /* 0x001E8C */
    r->a[7] += 6u;                                      /* 0x001E8C, 0x001E8E */
}

/* ROM 0x006EAC: look up option string D7.b in offset table A1 and draw via 0x001D72. */
static void draw_option_str(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                       /* 0x006EAC moveq #$0, d0 */
    r->d[0] = (r->d[0] & ~0xFFu) | (uint8_t)r->d[7];    /* 0x006EAE move.b d7, d0 */
    int16_t off = (int16_t)rd16(m, r->a[1] + (uint16_t)r->d[0] * 2u); /* 0x006EB0 */
    r->a[1] = (uint32_t)((int32_t)r->a[1] + off);
    push_long(m, r, 0x00006EBCu);                       /* 0x006EB6 jsr $1d72.l */
    draw_str_a1(m, r);
    r->a[7] += 4u;                                      /* 0x006EBC rts */
}

/* ROM 0x006EBE: set D1 palette attribute to 0x200 if D0.w == -(0x10)(A6), else 0x400. */
static void set_row_attr(const f3mem_t *m, f3regs_t *r)
{
    uint16_t sel = rd16(m, r->a[6] - 0x10u);            /* 0x006EBE */
    if ((uint16_t)r->d[0] == sel) {                     /* 0x006EC2 */
        r->d[1] = set_word(r->d[1], 0x0200u);           /* 0x006ECA */
    } else {
        r->d[1] = set_word(r->d[1], 0x0400u);           /* 0x006EC4 */
    }
    r->a[7] += 4u;                                      /* 0x006EC8, 0x006ECE */
}

static void draw_count_suffix(const f3mem_t *m, f3regs_t *r, uint8_t val,
                              uint32_t singular_pc, uint32_t plural_pc)
{
    if (val <= 1u) {
        push_long(m, r, singular_pc);
        draw_inline_text(m, r);
    } else {
        push_long(m, r, plural_pc);
        draw_inline_text(m, r);
    }
}

int Gl_00687C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[1] = set_word(r->d[1], 0x0400u);               /* 0x00687C */
    r->a[0] = 0x0061C3C2u;                              /* 0x006880 */
    push_long(m, r, 0x0000688Cu);                       /* 0x006886 "CONFIGURATION" */
    draw_inline_text(m, r);

    r->d[1] = set_word(r->d[1], 0x0200u);               /* 0x00689A */
    r->a[0] = 0x0061C182u;                              /* 0x00689E */
    push_long(m, r, 0x000068AAu);                       /* 0x0068A4 "SELECT WITH THE LEVER " */
    draw_inline_text(m, r);

    r->a[0] = 0x0061C180u;                              /* 0x0068C2 */
    push_long(m, r, 0x000068CEu);                       /* 0x0068C8 "PUSH 1P SELECT BUTTON " */
    draw_inline_text(m, r);

    r->d[1] = set_word(r->d[1], 0x0400u);               /* 0x0068E6 */
    r->a[0] = 0x0061C1BAu;                              /* 0x0068EA */
    r->a[3] = r->a[0];                                  /* 0x0068F0 */

    /* Row 0: GAME STYLE */
    r->d[0] = 0u;                                       /* 0x0068F2 */
    push_long(m, r, 0x000068F8u);                       /* 0x0068F4 */
    set_row_attr(m, r);
    push_long(m, r, 0x000068FEu);                       /* 0x0068F8 */
    draw_inline_text(m, r);
    r->a[1] = 0x00006DCCu;                              /* 0x006910 */
    r->d[7] = (r->d[7] & ~0xFFu) | rd8(m, a5 - 0x5D52u); /* 0x006914 */
    push_long(m, r, 0x0000691Cu);                       /* 0x006918 */
    draw_option_str(m, r);

    /* Row 1: MONITOR */
    r->d[0] = 1u;                                       /* 0x00691C */
    push_long(m, r, 0x00006922u);                       /* 0x00691E */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 2u;                             /* 0x006922 */
    push_long(m, r, 0x0000692Cu);                       /* 0x006926 */
    draw_inline_text(m, r);
    r->a[1] = 0x00006DDEu;                              /* 0x00693E */
    r->d[7] = (r->d[7] & ~0xFFu) | rd8(m, a5 - 0x5CDFu); /* 0x006942 */
    push_long(m, r, 0x0000694Au);                       /* 0x006946 */
    draw_option_str(m, r);

    /* Row 2: ATTRACT SOUND */
    r->d[0] = 2u;                                       /* 0x00694A */
    push_long(m, r, 0x00006950u);                       /* 0x00694C */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 4u;                             /* 0x006950 */
    push_long(m, r, 0x0000695Au);                       /* 0x006954 */
    draw_inline_text(m, r);
    r->a[1] = 0x00006E04u;                              /* 0x00696C */
    r->d[7] = (r->d[7] & ~0xFFu) | rd8(m, a5 - 0x5D50u); /* 0x006970 */
    push_long(m, r, 0x00006978u);                       /* 0x006974 */
    draw_option_str(m, r);

    /* Row 3: PLAYER STOCK */
    r->d[0] = 3u;                                       /* 0x006978 */
    push_long(m, r, 0x0000697Eu);                       /* 0x00697A */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 6u;                             /* 0x00697E */
    push_long(m, r, 0x00006988u);                       /* 0x006982 */
    draw_inline_text(m, r);
    r->d[0] = (r->d[0] & ~0xFFu) | rd8(m, a5 - 0x5D4Eu); /* 0x00699A */
    push_long(m, r, 0x000069A4u);                       /* 0x00699E */
    draw_hex_nibble(m, r);

    /* Row 4: PLAYER EXTEND */
    r->d[0] = 4u;                                       /* 0x0069A4 */
    push_long(m, r, 0x000069AAu);                       /* 0x0069A6 */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 8u;                             /* 0x0069AA */
    push_long(m, r, 0x000069B4u);                       /* 0x0069AE */
    draw_inline_text(m, r);
    r->a[1] = 0x00006E7Cu;                              /* 0x0069C6 */
    r->d[7] = (r->d[7] & ~0xFFu) | rd8(m, a5 - 0x5D4Du); /* 0x0069CA */
    push_long(m, r, 0x000069D2u);                       /* 0x0069CE */
    draw_option_str(m, r);

    /* Row 5: CONTINUE PLAY */
    r->d[0] = 5u;                                       /* 0x0069D2 */
    push_long(m, r, 0x000069D8u);                       /* 0x0069D4 */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 10u;                            /* 0x0069D8 */
    push_long(m, r, 0x000069E2u);                       /* 0x0069DC */
    draw_inline_text(m, r);
    r->a[1] = 0x00006DF0u;                              /* 0x0069F4 */
    r->d[7] = (r->d[7] & ~0xFFu) | rd8(m, a5 - 0x5D4Cu); /* 0x0069F8 */
    push_long(m, r, 0x00006A00u);                       /* 0x0069FC */
    draw_option_str(m, r);

    /* Row 6: RAPID FIRE */
    r->d[0] = 6u;                                       /* 0x006A00 */
    push_long(m, r, 0x00006A06u);                       /* 0x006A02 */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 12u;                            /* 0x006A06 */
    push_long(m, r, 0x00006A10u);                       /* 0x006A0A */
    draw_inline_text(m, r);
    r->a[1] = 0x00006E10u;                              /* 0x006A22 */
    r->d[7] = (r->d[7] & ~0xFFu) | rd8(m, a5 - 0x5D4Bu); /* 0x006A26 */
    push_long(m, r, 0x00006A2Eu);                       /* 0x006A2A */
    draw_option_str(m, r);

    /* Rows 7..14: DIFFICULTY R1..R7 */
    static const uint16_t diff_offs[7] = {
        0x5D4Fu, 0x5D44u, 0x5D43u, 0x5D42u, 0x5D41u, 0x5D40u, 0x5D3Fu
    };
    static const uint32_t diff_str_pcs[7] = {
        0x00006A3Eu, 0x00006A6Cu, 0x00006A9Au, 0x00006AC8u,
        0x00006AF6u, 0x00006B24u, 0x00006B52u
    };
    for (uint32_t i = 0; i < 7u; ++i) {
        uint32_t row = 7u + i;
        r->d[0] = row;                                  /* 0x006A2E..0x006B42 */
        push_long(m, r, diff_str_pcs[i] - 8u);
        set_row_attr(m, r);
        r->a[0] = r->a[3] - row * 2u;
        push_long(m, r, diff_str_pcs[i]);
        draw_inline_text(m, r);
        r->a[1] = 0x00006E1Cu;
        r->d[7] = (r->d[7] & ~0xFFu) | rd8(m, a5 - diff_offs[i]);
        push_long(m, r, diff_str_pcs[i] + 0x20u);
        draw_option_str(m, r);
    }

    /* Row 14 (0x0E): COIN-A */
    r->d[0] = 0x0Eu;                                    /* 0x006B70 */
    push_long(m, r, 0x00006B76u);                       /* 0x006B72 */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 0x1Cu;                          /* 0x006B76 */
    if (rd16(m, 0x000FFFFEu) == 2u) {                   /* 0x006B7A, 0x006B82 */
        /* 0x006B9E..0x006BB4 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x00006B8Au);                       /* 0x006B84 */
    draw_inline_text(m, r);
    push_word(m, r, (uint16_t)r->d[1]);                 /* 0x006BB6 */
    r->d[1] = set_word(r->d[1], 0x0600u);               /* 0x006BB8 */
    uint8_t coin_a = rd8(m, a5 - 0x5D4Au);              /* 0x006BBC */
    r->d[0] = (r->d[0] & ~0xFFu) | coin_a;
    push_long(m, r, 0x00006BC6u);                       /* 0x006BC0 */
    draw_hex_nibble(m, r);
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7]));      /* 0x006BC6 */
    r->a[7] += 2u;
    push_long(m, r, 0x00006BCEu);                       /* 0x006BC8 */
    draw_inline_text(m, r);
    draw_count_suffix(m, r, rd8(m, a5 - 0x5D4Au), 0x00006BE2u, 0x00006BECu); /* 0x006BD4..0x006BEC */

    /* Row 15 (0x0F): CREDIT */
    r->d[0] = 0x0Fu;                                    /* 0x006BEE */
    push_long(m, r, 0x00006BF4u);                       /* 0x006BF0 */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 0x1Eu;                          /* 0x006BF4 */
    push_long(m, r, 0x00006BFEu);                       /* 0x006BF8 */
    draw_inline_text(m, r);
    push_word(m, r, (uint16_t)r->d[1]);                 /* 0x006C10 */
    r->d[1] = set_word(r->d[1], 0x0600u);               /* 0x006C12 */
    r->d[0] = (r->d[0] & ~0xFFu) | rd8(m, a5 - 0x5D49u); /* 0x006C16 */
    push_long(m, r, 0x00006C20u);                       /* 0x006C1A */
    draw_hex_nibble(m, r);
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7]));      /* 0x006C20 */
    r->a[7] += 2u;
    push_long(m, r, 0x00006C28u);                       /* 0x006C22 */
    draw_inline_text(m, r);
    draw_count_suffix(m, r, rd8(m, a5 - 0x5D49u), 0x00006C3Eu, 0x00006C48u); /* 0x006C30..0x006C48 */

    /* Row 16 (0x10): COIN-B */
    r->d[0] = 0x10u;                                    /* 0x006C4A */
    push_long(m, r, 0x00006C50u);                       /* 0x006C4C */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 0x20u;                          /* 0x006C50 */
    if (rd16(m, 0x000FFFFEu) == 2u) {                   /* 0x006C54, 0x006C5C */
        /* 0x006CB4..0x006D28 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x00006C66u);                       /* 0x006C60 */
    draw_inline_text(m, r);
    push_word(m, r, (uint16_t)r->d[1]);                 /* 0x006C78 */
    r->d[1] = set_word(r->d[1], 0x0600u);               /* 0x006C7A */
    r->d[0] = (r->d[0] & ~0xFFu) | rd8(m, a5 - 0x5D48u); /* 0x006C7E */
    push_long(m, r, 0x00006C88u);                       /* 0x006C82 */
    draw_hex_nibble(m, r);
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7]));      /* 0x006C88 */
    r->a[7] += 2u;
    push_long(m, r, 0x00006C90u);                       /* 0x006C8A */
    draw_inline_text(m, r);
    draw_count_suffix(m, r, rd8(m, a5 - 0x5D48u), 0x00006CA4u, 0x00006CAEu); /* 0x006C96..0x006CAE */

    /* Row 17 (0x11): CREDIT */
    if (rd16(m, 0x000FFFFEu) == 2u) {                   /* 0x006D2A, 0x006D32 */
        /* 0x006D92..0x006DCA (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[0] = 0x11u;                                    /* 0x006D36 */
    push_long(m, r, 0x00006D3Cu);                       /* 0x006D38 */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 0x22u;                          /* 0x006D3C */
    push_long(m, r, 0x00006D46u);                       /* 0x006D40 */
    draw_inline_text(m, r);
    push_word(m, r, (uint16_t)r->d[1]);                 /* 0x006D58 */
    r->d[1] = set_word(r->d[1], 0x0600u);               /* 0x006D5A */
    r->d[0] = (r->d[0] & ~0xFFu) | rd8(m, a5 - 0x5D47u); /* 0x006D5E */
    push_long(m, r, 0x00006D68u);                       /* 0x006D62 */
    draw_hex_nibble(m, r);
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7]));      /* 0x006D68 */
    r->a[7] += 2u;
    push_long(m, r, 0x00006D70u);                       /* 0x006D6A */
    draw_inline_text(m, r);
    draw_count_suffix(m, r, rd8(m, a5 - 0x5D47u), 0x00006D86u, 0x00006D90u); /* 0x006D78..0x006D90 */

    /* Row 18 (0x12): EXIT */
    if (rd16(m, 0x000FFFFEu) == 2u) {                   /* 0x006D92, 0x006D9A */
        /* 0x006DB4..0x006DCA (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[0] = 0x12u;                                    /* 0x006D9C */
    push_long(m, r, 0x00006DA2u);                       /* 0x006D9E */
    set_row_attr(m, r);
    r->a[0] = r->a[3] - 0x24u;                          /* 0x006DA2 */
    push_long(m, r, 0x00006DACu);                       /* 0x006DA6 */
    draw_inline_text(m, r);
    r->a[7] += 4u;                                      /* 0x006DB2 rts */
    return 0;
}
