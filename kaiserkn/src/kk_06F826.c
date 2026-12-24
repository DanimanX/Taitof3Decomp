/* ROM 0x06F826: initialize and animate the ranking screen across frame waits.
 * ROM 0x06F960: Ghidra's separate entry for the addq.l #2,a7 ; rts after the jsr $b56 (task 3) inside this routine (covered by this translation).
 */
#include "kk_auto.h"

static int call(const f3mem_t *m, f3regs_t *r, uint32_t next,
                int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, next);
    return routine(m, r);
}

static int wait_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t next)
{
    push_word(m, r, frames);
    push_long(m, r, next);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x00262A: clear the three tile layers and reset their line tables. */
static int clear_layers(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t caller[] = {0x00262Eu, 0x002632u, 0x002636u};
    static const uint32_t cleared[] = {0x0024E8u, 0x002510u, 0x002538u};
    for (unsigned layer = 0; layer < 3; layer++) {
        push_long(m, r, caller[layer]);            /* 0x00262A / 0x00262E / 0x002632 */
        r->a[0] = 0x610000u + layer * 0x1000u;     /* 0x0024D6 / 0x0024FE / 0x002526 */
        r->d[1] = 0x1000u;                         /* 0x0024DC / 0x002504 / 0x00252C */
        if (call(m, r, cleared[layer], Kk_001FC4) < 0) /* 0x0024E2 / 0x00250A / 0x002532 */
            return -1;
        r->a[0] = 0x62A000u + layer * 0x200u;      /* 0x0024E8 / 0x002510 / 0x002538 */
        r->d[1] = 0x200u;                          /* 0x0024EE / 0x002516 / 0x00253E */
        r->d[0] = set_word(r->d[0], 0x3Fu);        /* 0x0024F4 / 0x00251C / 0x002544 */
        if (layer < 2) {
            if (Kk_001FC6(m, r) < 0)              /* 0x0024F8 / 0x002520 */
                return -1;
        } else {
            if (call(m, r, 0x00254Eu, Kk_001FC6) < 0) /* 0x002548 */
                return -1;
            r->a[0] = 0x624400u;                   /* 0x00254E */
            r->d[1] = 0x200u;                      /* 0x002554 */
            push_long(m, r, 0x00255Eu);             /* 0x00255A jsr 0x0025CA */
            r->d[0] = set_word(r->d[0], 0xFE00u);   /* 0x0025CA */
            for (unsigned i = 0; i < 0x100u; i++) { /* 0x0025CE..0x0025D4 */
                wr16(m, r->a[0], rd16(m, r->a[0]) & 0xFE00u);
                r->a[0] += 2u;
            }
            r->d[1] = 0xFFFFu;
            r->a[7] += 4u;                         /* 0x0025D8 */
            r->a[0] = 0x628400u + (int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
            r->d[0] = set_word(r->d[0], 0x80u);     /* 0x002568 */
            r->d[1] = 0x1C0u;                      /* 0x00256C */
            if (Kk_001FC6(m, r) < 0)                /* 0x002572 */
                return -1;
        }
    }
    if (call(m, r, 0x00263Au, Kk_002578) < 0 ||    /* 0x002636 */
        call(m, r, 0x00263Eu, Kk_0025DA) < 0)      /* 0x00263A */
        return -1;
    r->a[7] += 4u;                                /* 0x00263E -> 0x00265C */
    return 0;
}

/* ROM 0x048196: initialize the low nibble in four video line blocks. */
static int fill_line_attributes(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[4]);                       /* 0x048196 movem.l */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->a[0] = 0x62B000u + (int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04819C..0x0481A2 */
    uint16_t attributes = (uint16_t)r->d[0];
    for (unsigned block = 0; block < 4; block++) { /* 0x04819A / 0x0481C6 / 0x0481D4 */
        attributes = (uint16_t)((attributes << 4) | (attributes >> 12)); /* 0x0481A6 */
        uint16_t nibble = attributes & 0xFu;        /* 0x0481A8..0x0481AA */
        if (nibble != 0u) {                        /* 0x0481AE */
            nibble |= rd16(m, r->a[0]) & 0xFFF0u;  /* 0x0481B0..0x0481B6 */
            for (unsigned line = 0; line < 0xE0u; line++) /* 0x0481B8..0x0481BE */
                wr16(m, r->a[0] + 2u * line, nibble);
        }
        r->d[1] = set_word(r->d[1], nibble);
        r->a[0] += 0x200u;                         /* 0x0481C2 / 0x0481D0 */
    }
    r->d[0] = set_word(r->d[0], attributes);
    r->a[7] += 16u;                                /* 0x0481CA..0x0481CE / 0x0481D8..0x0481DC */
    return 0;
}

static uint32_t swap_words(uint32_t value)
{
    return (value << 16) | (value >> 16);
}

/* ROM 0x06FBFE: initialize the ranking scroll line parameters. */
static int initialize_scroll(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const int16_t bank = (int16_t)rd16(m, a5 - 0x7EF8u);
    r->a[1] = 0x624780u + bank;                    /* 0x06FBFE / 0x06FC10 */
    r->a[2] = 0x628780u + bank;                    /* 0x06FC04 / 0x06FC14 */
    r->a[3] = 0x62A780u + bank;                    /* 0x06FC0A / 0x06FC18 */
    r->d[0] = set_word(r->d[0], 0x10u);           /* 0x06FC1C */
    if ((int16_t)rd16(m, a5 - 0x7EFAu) >= 0)      /* 0x06FC20..0x06FC24 */
        r->d[0] = set_word(r->d[0], (uint16_t)-r->d[0]); /* 0x06FC26 */
    r->d[6] = set_word(r->d[6], (rd16(m, r->a[1]) & 0xFC00u) | 0x200u); /* 0x06FC28..0x06FC2E */
    r->d[7] = 0xA0u;                              /* 0x06FC32..0x06FC3A */
    r->d[4] = set_word(r->d[4], 0x0540u);
    r->d[2] = 0u;                                 /* 0x06FC3C */
    r->d[3] = 0x800000u / r->d[7];                 /* 0x06FC3E..0x06FC46 */
    do {
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x06FC4A / 0x06FC84 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[2] >> 16)); /* 0x06FC4C..0x06FC50 */
        r->d[2] += r->d[3];                       /* 0x06FC52 */
        r->d[0] = set_word(r->d[0], (uint8_t)(r->d[0] + 0xC0u)); /* 0x06FC54 -> 0x000DCE */
        if (call(m, r, 0x06FC58u, Kk_000DD2) < 0)
            return -1;
        const uint16_t factor = (uint16_t)~r->d[0]; /* 0x06FC58 */
        r->d[0] = set_word(r->d[0], factor);
        r->d[1] = set_word(r->d[1], factor);       /* 0x06FC5A */
        if (factor != 0u) {                        /* 0x06FC5C */
            const uint32_t product = factor * 0x0540u; /* 0x06FC5E..0x06FC60 */
            const uint32_t divisor = (product >> 16) + 0x1000u; /* 0x06FC62 */
            const uint32_t quotient = 0x10000000u / divisor; /* 0x06FC66..0x06FC6C */
            /* DIVU.W preserves D0 on quotient overflow. NEG.W still runs. */
            r->d[0] = quotient > 0xFFFFu ? 0x10000000u :
                ((0x10000000u % divisor) << 16) | (uint16_t)(0u - quotient); /* 0x06FC6E */
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x80u; /* 0x06FC70 */
        if (call(m, r, 0x06FC7Au, Kk_047D46) < 0)  /* 0x06FC74 */
            return -1;
        r->d[1] = swap_words(r->d[1] << 6) ^ 0x3Fu; /* 0x06FC7A..0x06FC7E */
        r->a[1] -= 2u;                             /* 0x06FC82 */
        wr16(m, r->a[1], (uint16_t)r->d[6]);
    } while ((uint16_t)r->d[7] != 0u);             /* 0x06FC84 dbra */
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;                                /* 0x06FC88 */
    return 0;
}

/* ROM 0x06F9AC: set the vertical scroll position from the animated offset. */
static int set_scroll(const f3mem_t *m, f3regs_t *r)
{
    const uint16_t position = (uint16_t)(0x130u - r->d[3]); /* 0x06F9AC..0x06F9B0 */
    r->d[0] = set_word(r->d[0], position);
    wr16(m, r->a[5] - 0x7EBCu, position);          /* 0x06F9B4 */
    r->a[7] += 4u;                                /* 0x06F9B8 */
    return 0;
}

/* ROM 0x048114 / 0x04813E: draw a terminated string using the corresponding font. */
static int draw_text(const f3mem_t *m, f3regs_t *r, int wide)
{
    for (;;) {
        const uint8_t ch = rd8(m, r->a[1]++);      /* 0x048114..0x048118 / 0x04813E..0x048142 */
        r->d[0] = set_word(r->d[0], ch);
        if (ch == 0u)
            break;
        if (call(m, r, wide ? 0x04813Eu : 0x048114u,
                 wide ? Kk_048146 : Kk_04811C) < 0) /* 0x048112 / 0x04813C */
            return -1;
    }
    r->a[7] += 4u;                                /* 0x04811A / 0x048144 */
    return 0;
}

/* ROM 0x06FB16: format the rank number and its ordinal suffix. */
static int draw_rank(const f3mem_t *m, f3regs_t *r)
{
    const uint16_t rank = (uint16_t)(r->d[7] + 1u); /* 0x06FB16..0x06FB20 */
    r->d[4] = rank;
    if (rank == 100u) {
        r->a[1] = 0x06F9E2u;                      /* 0x06FB22 */
        return draw_text(m, r, 0);                 /* 0x06FB26 */
    }
    r->a[0] -= 4u;
    wr32(m, r->a[0], 0u);                          /* 0x06FB2C */
    const uint16_t tens = rank / 10u;
    const uint16_t ones = rank % 10u;
    r->d[4] = ((uint32_t)ones << 16) | tens;       /* 0x06FB2E */
    if (tens == 0u) {                              /* 0x06FB32 */
        r->a[0] -= 4u;
        wr32(m, r->a[0], 0u);                      /* 0x06FB62 */
        r->d[4] = ((uint32_t)tens << 16) | (uint16_t)(ones - 1u); /* 0x06FB64..0x06FB66 */
        r->a[1] = 0x06F9BAu + (int16_t)r->d[4] * 4; /* 0x06FB68 */
        return draw_text(m, r, 0);                 /* 0x06FB6E */
    }
    r->d[0] = set_word(r->d[0], tens + '0');       /* 0x06FB34..0x06FB36 */
    if (call(m, r, 0x06FB40u, Kk_04811C) < 0)      /* 0x06FB3A */
        return -1;
    r->d[4] = swap_words(r->d[4]);                /* 0x06FB40 */
    r->d[0] = set_word(r->d[0], ones + '0');       /* 0x06FB42..0x06FB44 */
    if (call(m, r, 0x06FB4Eu, Kk_04811C) < 0)      /* 0x06FB48 */
        return -1;
    r->d[0] = set_word(r->d[0], 'T');             /* 0x06FB4E */
    if (call(m, r, 0x06FB58u, Kk_04811C) < 0)      /* 0x06FB52 */
        return -1;
    r->d[0] = set_word(r->d[0], 'H');             /* 0x06FB58 */
    return Kk_04811C(m, r);                        /* 0x06FB5C */
}

/* ROM 0x06FB74: draw a two-digit victory or defeat count. */
static int draw_count(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t count = r->d[2];
    push_long(m, r, count);                        /* 0x06FB74 */
    const uint32_t bounded = count > 99u ? 99u : count; /* 0x06FB76..0x06FB7E */
    const uint16_t tens = (uint16_t)(bounded / 10u);
    const uint16_t ones = (uint16_t)(bounded % 10u);
    r->d[2] = ((uint32_t)ones << 16) | tens;        /* 0x06FB80 */
    if (tens == 0u) {                             /* 0x06FB84..0x06FB86 */
        r->a[0] -= 4u;
        wr32(m, r->a[0], 0u);                      /* 0x06FB88 */
    } else {
        r->d[0] = set_word(r->d[0], tens + '0');   /* 0x06FB8C..0x06FB8E */
        if (call(m, r, 0x06FB98u, Kk_04811C) < 0)  /* 0x06FB92 */
            return -1;
    }
    r->d[0] = set_word(r->d[0], ones + '0');       /* 0x06FB98..0x06FB9E */
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return Kk_04811C(m, r);                        /* 0x06FBA2 */
}

/* 0x06FBA8 (not run in this copy, not counted here: validated in another file): draw an eight-digit score. */
static int draw_score(const f3mem_t *m, f3regs_t *r)
{
    for (unsigned reg = 8; reg-- > 2;)             /* 0x06FBA8 movem.l */
        push_long(m, r, r->d[reg]);
    uint32_t score = r->d[2] > 99999999u ? 99999999u : r->d[2]; /* 0x06FBAC..0x06FBB4 */
    uint16_t leading = ' ';                       /* 0x06FBC4 */
    r->d[5] = 10u;                                 /* 0x06FBC0 */
    for (uint32_t place = 10000000u; place > 1u; place /= 10u) { /* 0x06FBBA / 0x06FBE4..0x06FBE8 */
        uint16_t digit = (uint16_t)(score / place);
        if (digit != 0u)
            leading = '0';                        /* 0x06FBC8..0x06FBD8 */
        score %= place;                            /* 0x06FBCE / 0x06FBDC */
        r->d[0] = set_word(r->d[0], leading + digit); /* 0x06FBD8..0x06FBDA */
        if (call(m, r, 0x06FBE4u, Kk_04811C) < 0)  /* 0x06FBDE */
            return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(score + '0')); /* 0x06FBEC..0x06FBF0 */
    if (call(m, r, 0x06FBF8u, Kk_04811C) < 0)      /* 0x06FBF2 */
        return -1;
    for (unsigned reg = 2; reg < 8; reg++) {        /* 0x06FBF8 */
        r->d[reg] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    r->a[7] += 4u;                                /* 0x06FBFC */
    return 0;
}

/* ROM 0x06F9FE: redraw a ranking row as it enters view. */
static int draw_row(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[2]);                      /* 0x06F9FE */
    push_long(m, r, r->d[4]);
    const uint16_t rank = (uint16_t)r->d[7];
    const uint32_t row = 0x615F80u - ((rank & 0xFu) << 8); /* 0x06FA02..0x06FA10 */
    const uint32_t record = r->a[5] + 0x6AACu + (int16_t)rank * 8; /* 0x06FA2C / 0x06FA72 */
    const int score_mode = rd16(m, 0x1FFFFEu) == 1u; /* 0x06FA12..0x06FA1A */
    r->a[2] = row;
    r->a[0] = row + 0x54u;                        /* 0x06FA1C / 0x06FA62 */
    push_long(m, r, score_mode ? 0x06FA24u : 0x06FA6Au); /* 0x06FA20 / 0x06FA66 */
    const uint16_t color = rd16(m, 0x06FAFCu + (rank < 3u ? rank : 3u) * 2u); /* 0x06FB04..0x06FB0E */
    r->d[0] = ((uint32_t)color << 16) | (rank < 3u ? r->d[0] >> 16 : 0u); /* 0x06FB0C..0x06FB12 */
    r->a[7] += 4u;                                /* 0x06FB14 */
    if (call(m, r, score_mode ? 0x06FA28u : 0x06FA6Eu, draw_rank) < 0) /* 0x06FA24 / 0x06FA6A */
        return -1;
    r->a[0] = row + (score_mode ? 0x3Cu : 0x40u);  /* 0x06FA28 / 0x06FA6E */
    r->a[1] = record;
    push_long(m, r, score_mode ? 0x06FA3Au : 0x06FA80u); /* 0x06FA34 / 0x06FA7A */
    if (draw_text(m, r, 1) < 0)
        return -1;
    r->d[0] = swap_words(set_word(r->d[0], 0xC500u)); /* 0x06FA3A..0x06FA3E / 0x06FA80..0x06FA84 */
    if (score_mode) {
        r->a[0] = row + 0x24u;                     /* 0x06FA40 */
        r->d[2] = rd32(m, record + 4u);            /* 0x06FA44 */
        if (call(m, r, 0x06FA50u, draw_score) < 0) /* 0x06FA4C */
            return -1;
    } else {
        r->a[0] = row + 0x28u;                     /* 0x06FA86 */
        r->d[2] = rd8(m, record + 4u);             /* 0x06FA8A..0x06FA8C */
        if (call(m, r, 0x06FA98u, draw_count) < 0) /* 0x06FA94 */
            return -1;
        r->d[0] = swap_words(set_word(r->d[0], 0xC4C0u)); /* 0x06FA98..0x06FA9C */
        r->a[1] = 0x06FA56u;                       /* 0x06FA9E */
        push_long(m, r, 0x06FAA8u);                /* 0x06FAA2 */
        if (draw_text(m, r, 0) < 0)
            return -1;
        if ((uint16_t)r->d[2] != 1u) {             /* 0x06FAA8..0x06FAAC */
            r->d[0] = set_word(r->d[0], 'S');      /* 0x06FAB0 */
            if (call(m, r, 0x06FABAu, Kk_04811C) < 0) /* 0x06FAB4 */
                return -1;
        }
        r->d[0] = swap_words(set_word(r->d[0], 0xC500u)); /* 0x06FABA..0x06FABE */
        r->a[0] = row - 0x58u;                     /* 0x06FAC0 */
        r->d[2] = (uint8_t)~rd8(m, record + 5u);    /* 0x06FAC4..0x06FACE */
        if (call(m, r, 0x06FAD4u, draw_count) < 0) /* 0x06FAD0 */
            return -1;
        r->d[0] = swap_words(set_word(r->d[0], 0xC4C2u)); /* 0x06FAD4..0x06FAD8 */
        r->a[1] = 0x06FA5Au;                       /* 0x06FADA */
        push_long(m, r, 0x06FAE4u);                /* 0x06FADE */
        if (draw_text(m, r, 0) < 0)
            return -1;
        if ((uint16_t)r->d[2] != 1u) {             /* 0x06FAE4..0x06FAE8 */
            r->d[0] = set_word(r->d[0], 'S');      /* 0x06FAEC */
            if (call(m, r, 0x06FAF6u, Kk_04811C) < 0) /* 0x06FAF0 */
                return -1;
        }
    }
    r->d[4] = rd32(m, r->a[7]);                    /* 0x06FA50 / 0x06FAF6 */
    r->a[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                               /* 0x06FA54 / 0x06FAFA */
    return 0;
}

/* ROM 0x06F9E8: redraw ranks newly exposed by scrolling. */
static int redraw_rows(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = set_word(r->d[4], ((uint16_t)r->d[3]) >> 5); /* 0x06F9E8..0x06F9EA */
    while ((int16_t)r->d[7] >= (int16_t)r->d[4]) {          /* 0x06F9F8..0x06F9FA */
        if ((int16_t)r->d[7] < (int16_t)r->d[6] &&         /* 0x06F9EE..0x06F9F0 */
            call(m, r, 0x06F9F6u, draw_row) < 0)           /* 0x06F9F2 */
            return -1;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x06F9F6 */
    }
    r->a[7] += 4u;                                /* 0x06F9FC */
    return 0;
}

/* ROM 0x00A8FE / ROM 0x00A974: subtract or add brightness across the line tables. */
static int fade(const f3mem_t *m, f3regs_t *r, int brighten, int resume)
{
    if (!resume) {
        r->d[3] = 0u;                            /* 0x00A8FE / 0x00A974 */
        r->d[4] = 0xFu;                          /* 0x00A900 / 0x00A976 */
        r->d[5] = set_word(r->d[5], 0x1Fu);       /* 0x00A902 / 0x00A978 */
    } else {
        r->a[7] += 2u;                           /* 0x00A964 / 0x00A9E2 */
        if ((uint16_t)r->d[4] != 0u) {            /* 0x00A966..0x00A968 / 0x00A9E4..0x00A9E6 */
            r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 1u)); /* 0x00A96A / 0x00A9E8 */
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u)); /* 0x00A96C / 0x00A9EA */
        }
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u)); /* 0x00A96E / 0x00A9EC */
        if ((uint16_t)r->d[5] == 0xFFFFu) {
            r->a[7] += 4u;                        /* 0x00A972 / 0x00A9F0 */
            return 1;
        }
    }

    uint32_t address = 0x626200u + (int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00A906..0x00A90C / 0x00A97C..0x00A982 */
    for (int row = 6; row >= 0; row--) {           /* 0x00A910 / 0x00A958 / 0x00A986 / 0x00A9D6 */
        for (int column = 15; column >= 0; column--) { /* 0x00A912..0x00A93E / 0x00A988..0x00A9B8 */
            if (column <= (int16_t)r->d[3]) {
                uint16_t value = rd16(m, address);
                if (value != (brighten ? 0xFFFFu : 0u)) {
                    const int first_half = row == 6 && column > 7;
                    if (!first_half || value != (brighten ? 0x0FFFu : 0x00F0u)) {
                        const uint16_t step = first_half ? 0x0101u : 0x1111u;
                        value = (uint16_t)(brighten ? value + step : value - step);
                        wr16(m, address, value);
                    }
                }
                r->d[1] = set_word(r->d[1], value);
            }
            address += 2u;
        }
        for (int column = 15; column >= 0; column--) { /* 0x00A942..0x00A954 / 0x00A9BC..0x00A9D2 */
            if (column >= (int16_t)r->d[4]) {
                uint16_t value = rd16(m, address);
                if (value != (brighten ? 0xFFFFu : 0u)) {
                    value = (uint16_t)(brighten ? value + 0x1111u : value - 0x1111u);
                    wr16(m, address, value);
                }
                r->d[1] = set_word(r->d[1], value);
            }
            address += 2u;
        }
    }
    r->a[0] = address;
    r->d[6] = 0xFFFFu;
    r->d[7] = 0xFFFFu;
    return wait_frame(m, r, 1u, brighten ? 0x00A9E2u : 0x00A964u); /* 0x00A95C..0x00A960 / 0x00A9DA..0x00A9DE */
}

int Kk_06F826(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ra;

    if (r->pc == 0x06F962u) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x06F962 rts */
        r->a[7] += 4u;
        return 0;
    }

    const uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x06F958u: goto L_06F958;
    case 0x06F8E8u: goto L_06F8E8;
    case 0x06F826u: goto L_F826;
    case 0x06F85Eu: goto L_F85E;
    case 0x06F894u: goto L_F894;
    case 0x00A964u: goto L_A964;
    case 0x06F8CEu:                               /* no branch or pointer of the ROM leads here: a 100-rank variant of the
                                                     block at 0x06F8C6, verified by injecting at it */
        r->d[7] = 0x64u;                          /* 0x06F8CE moveq #$64, d7 */
        r->d[5] = 8u;                             /* 0x06F8D0 moveq #8, d5 */
        r->d[4] = 3u;                             /* 0x06F8D2 moveq #3, d4 */
        goto L_F8D4;
    case 0x06F8F4u: goto L_F8F4;
    case 0x06F8FEu: goto L_F8FE;
    case 0x06F92Eu: goto L_F92E;
    case 0x06F942u: goto L_F942;
    case 0x06F950u: goto L_F950;
    case 0x00A9E2u: goto L_A9E2;
    default: return -1;
    }

L_F826:
    if (call(m, r, 0x06F82Au, Kk_0055D4) < 0 ||    /* 0x06F826 */
        call(m, r, 0x06F82Eu, Kk_0025DA) < 0 ||    /* 0x06F82A */
        call(m, r, 0x06F832u, clear_layers) < 0 ||  /* 0x06F82E */
        call(m, r, 0x06F836u, Kk_002618) < 0 ||    /* 0x06F832 */
        call(m, r, 0x06F83Au, Kk_0026BA) < 0 ||    /* 0x06F836 */
        call(m, r, 0x06F83Eu, Kk_0003D2) < 0)      /* 0x06F83A */
        return -1; /* passes on the failure of a callee */
    r->d[0] = set_word(r->d[0], 0x2648u);          /* 0x06F83E */
    if (call(m, r, 0x06F848u, fill_line_attributes) < 0) /* 0x06F842 */
        return -1;
    wr32(m, a5 - 0x7EBCu, 0u);                     /* 0x06F848 */
    push_word(m, r, 5u);                           /* 0x06F84C */
    if (call(m, r, 0x06F854u, Kk_000CD2) < 0)      /* 0x06F850 */
        return -1;
    r->a[7] += 2u;                                /* 0x06F854 */
    return wait_frame(m, r, 1u, 0x06F85Eu);       /* 0x06F856..0x06F85A */

L_F85E:
    r->a[7] += 2u;                                /* 0x06F85E */
    r->d[0] = 0x0C00009Fu;                        /* 0x06F860 */
    r->a[0] = 0x06F6E6u;                         /* 0x06F866 */
    if (call(m, r, 0x06F86Eu, Kk_0027FA) < 0 ||    /* 0x06F86A */
        call(m, r, 0x06F872u, initialize_scroll) < 0 || /* 0x06F86E */
        call(m, r, 0x06F878u, Kk_04395E) < 0)      /* 0x06F872 */
        return -1;
    wr8(m, a5 + 0x6DCCu, 0xFFu);                 /* 0x06F878 */
    push_long(m, r, 0x1Eu);                        /* 0x06F87C */
    push_word(m, r, 0x18u);                        /* 0x06F882 */
    if (call(m, r, 0x06F88Au, Kk_000C4C) < 0)      /* 0x06F886 */
        return -1;
    r->a[7] += 6u;                                /* 0x06F88A */
    return wait_frame(m, r, 0xAu, 0x06F894u);      /* 0x06F88C..0x06F890 */

L_F894:
    r->a[7] += 2u;                                /* 0x06F894 */
    for (unsigned task = 0; task < 3; task++) {
        push_long(m, r, 0x06F964u + task * 0x18u); /* 0x06F896 / 0x06F8A6 / 0x06F8B6 */
        push_word(m, r, 3u);                       /* 0x06F89C / 0x06F8AC / 0x06F8BC */
        if (call(m, r, 0x06F8A4u + task * 0x10u, Kk_000C56) < 0) /* 0x06F8A0 / 0x06F8B0 / 0x06F8C0 */
            return -1;
        r->a[7] += 6u;                             /* 0x06F8A4 / 0x06F8B4 / 0x06F8C4 */
    }
    r->d[7] = 0xAu;                               /* 0x06F8C6 */
    r->d[5] = 2u;                                 /* 0x06F8C8 */
    r->d[4] = 2u;                                 /* 0x06F8CA */
L_F8D4:
    r->d[6] = r->d[7];                           /* 0x06F8CC -> 0x06F8D4 */
    r->d[3] = set_word(r->d[7], (uint16_t)(r->d[7] << 5)); /* 0x06F8D6..0x06F8D8 */
    if (call(m, r, 0x06F8DEu, set_scroll) < 0)      /* 0x06F8DA */
        return -1;
    for (unsigned reg = 8; reg-- > 3;)             /* 0x06F8DE movem.l */
        push_long(m, r, r->d[reg]);
    push_long(m, r, 0x06F8E8u);                    /* 0x06F8E2 */
    return fade(m, r, 0, 0);

L_A964:
    ra = rd32(m, r->a[7] + 2u);
    if (fade(m, r, 0, 1) == 0)
        return 0;
    if (ra != 0x06F8E8u) { r->pc = ra; return 0; } /* fade called from elsewhere */
L_06F8E8:
    for (unsigned reg = 3; reg < 8; reg++) {        /* 0x06F8E8 */
        r->d[reg] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    return wait_frame(m, r, 0x3Cu, 0x06F8F4u);     /* 0x06F8EC..0x06F8F0 */

L_F8F4:
    r->a[7] += 2u;                                /* 0x06F8F4 */
    return wait_frame(m, r, 1u, 0x06F8FEu);        /* 0x06F8F6..0x06F8FA */

L_F8FE:
    r->a[7] += 2u;                                /* 0x06F8FE */
    if (call(m, r, 0x06F904u, set_scroll) < 0 ||    /* 0x06F900 */
        call(m, r, 0x06F908u, redraw_rows) < 0)    /* 0x06F904 */
        return -1;
    r->d[1] = 0x30000u;                           /* 0x06F908..0x06F90A */
    r->d[3] = swap_words(r->d[3]);                /* 0x06F90C */
    r->d[5] = swap_words(r->d[5]) - 0x200u;      /* 0x06F90E..0x06F910 */
    if (r->d[5] < r->d[1])                        /* 0x06F916..0x06F918 */
        r->d[5] = r->d[1];                        /* 0x06F91A */
    const int underflow = r->d[3] < r->d[5];      /* 0x06F91C..0x06F91E */
    r->d[3] -= r->d[5];
    if (underflow)
        return wait_frame(m, r, 1u, 0x06F92Eu);   /* 0x06F926..0x06F92A */
    r->d[3] = swap_words(r->d[3]);                /* 0x06F920 */
    r->d[5] = swap_words(r->d[5]);                /* 0x06F922 */
    return wait_frame(m, r, 1u, 0x06F8FEu);        /* 0x06F924 -> 0x06F8F6..0x06F8FA */

L_F92E:
    r->a[7] += 2u;                                /* 0x06F92E */
    r->d[3] = 0u;                                 /* 0x06F930 */
    if (call(m, r, 0x06F936u, set_scroll) < 0 ||    /* 0x06F932 */
        call(m, r, 0x06F93Au, redraw_rows) < 0)    /* 0x06F936 */
        return -1;
    return wait_frame(m, r, 0xB4u, 0x06F942u);     /* 0x06F93A..0x06F93E */

L_F942:
    r->a[7] += 2u;                                /* 0x06F942 */
    wr8(m, a5 + 0x6DCCu, 0u);                     /* 0x06F944 */
    return wait_frame(m, r, 0x28u, 0x06F950u);     /* 0x06F948..0x06F94C */

L_F950:
    r->a[7] += 2u;                                /* 0x06F950 */
    push_long(m, r, 0x06F958u);                    /* 0x06F952 */
    return fade(m, r, 1, 0);

L_A9E2:
    ra = rd32(m, r->a[7] + 2u);
    if (fade(m, r, 1, 1) == 0)
        return 0;
    if (ra != 0x06F958u) { r->pc = ra; return 0; } /* fade called from elsewhere */
L_06F958:
    push_word(m, r, 3u);                           /* 0x06F958 */
    if (call(m, r, 0x06F960u, Kk_000B56) < 0)      /* 0x06F95C */
        return -1;
    r->a[7] += 2u;                                /* 0x06F960 */
    r->pc = 0x06F962u;                            /* Stop before the return instruction. */
    return 0;
}
