/* ROM 0x001A9E: display the illegal instruction diagnostic and halt. */
#include "gl_auto.h"

/* ROM 0x002922: clear a rectangle of diagnostic tiles. */
static void clear_tiles(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[7]);                 /* 0x002922 */
    r->d[7] &= 0xFFFF0000u;                             /* 0x002924 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] - 1u); /* 0x002926 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] - 1u); /* 0x002928 */
    r->a[0] += 2u;                                      /* 0x00292A */
    do {
        push_long(m, r, r->a[0]);                       /* 0x00292C */
        push_word(m, r, (uint16_t)r->d[1]);             /* 0x00292E */
        do {
            r->a[0] -= 2u;
            wr16(m, r->a[0], 0u);                      /* 0x002930 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] - 1u); /* 0x002932 */
        } while ((uint16_t)r->d[1] != 0xFFFFu);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x002936 */
        r->a[0] = rd32(m, r->a[7] + 2u);                /* 0x002938 */
        r->a[7] += 6u;
        r->a[0] += 0x80u;                               /* 0x00293A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] - 1u); /* 0x00293E */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->d[7] |= rd16(m, r->a[7]);                         /* 0x002942 */
    r->a[7] += 6u;                                      /* 0x002942, 0x002944 */
}

/* ROM 0x000824: load the diagnostic character graphics. */
static void load_diagnostic_font(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[7]);                          /* 0x000824 */
    r->a[7] += 4u;
    r->a[2] = 0x0D857Cu;                                 /* 0x000826 */
    r->a[1] = 0x61E000u;                                 /* 0x00082C */
    for (unsigned i = 0; i < 0x800u; ++i) {             /* 0x000832, 0x000838 */
        wr32(m, r->a[1], rd32(m, r->a[2]));             /* 0x000836 */
        r->a[1] += 4u;
        r->a[2] += 4u;
    }
    r->d[0] |= 0xFFFFu;
                                                        /* 0x00083C */
}

/* ROM 0x001D58: print an inline diagnostic string. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                          /* 0x001D58 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);              /* 0x001D5A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        if (glyph == 0u)                               /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);           /* 0x001D5E */
        r->a[0] += 0x80u;                               /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                    /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E */
    r->a[7] += 4u;                                      /* 0x001D70 */
}

/* ROM 0x001E64: print a word as four hexadecimal tiles. */
static void print_hex_word(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                  /* 0x001E64 */
    push_word(m, r, 3u);                                /* 0x001E66 */
    uint32_t rotated = (r->d[0] << 16) | (r->d[0] >> 16); /* 0x001E6A, 0x001E6C */
    for (uint16_t digit = 4u; digit > 0u; --digit) {
        rotated = (rotated << 4) | (rotated >> 28);      /* 0x001E74 */
        uint32_t index = rotated & 0xFu;                 /* 0x001E76, 0x001E78 */
        uint8_t glyph = rd8(m, 0x001E90u + index);        /* 0x001E7C */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        wr16(m, r->a[0], (uint16_t)r->d[1]);             /* 0x001E80 */
        r->a[0] += 0x80u;                                /* 0x001E82 */
        wr16(m, r->a[7], (uint16_t)(digit - 2u));         /* 0x001E86, 0x001E88 */
    }
    r->a[7] += 2u;                                      /* 0x001E8A */
    uint16_t saved = rd16(m, r->a[7]);                   /* 0x001E8C */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | saved;
    /* The final decrement sets X. The restore sets N/Z and clears V/C. */
    r->sr = (r->sr & 0xFFE0u) | 0x10u | ((saved >> 12) & 8u) | (saved == 0u ? 4u : 0u);
    r->a[7] += 6u;                                      /* 0x001E8E */
}

static void print_frame_word(const f3mem_t *m, f3regs_t *r, uint32_t offset, uint32_t return_pc)
{
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + offset);
    push_long(m, r, return_pc);
    print_hex_word(m, r);
}

/* ROM 0x001C6C: display the fault frame and enter the diagnostic halt loop. */
static void display_fault_frame(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001C72u);                         /* 0x001C6C */
    load_diagnostic_font(m, r);
    r->a[0] = 0x61C1A6u;                                /* 0x001C72 */
    push_long(m, r, 0x001C7Eu);                         /* 0x001C78 */
    print_inline(m, r);
    print_frame_word(m, r, 0u, 0x001C90u);              /* 0x001C88, 0x001C8A */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;       /* 0x001C90 */
    uint16_t status = rd16(m, r->a[7]);                 /* 0x001C94 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | status;
    if (status & 0x10u) {                               /* 0x001C96, 0x001C9A */
        push_long(m, r, 0x001CB2u);                     /* 0x001CAC */
        print_inline(m, r);
    } else {
        push_long(m, r, 0x001CA2u);                     /* 0x001C9C */
        print_inline(m, r);                             /* 0x001CAA */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;       /* 0x001CBA */
    r->a[0] = 0x61C1AAu;                                /* 0x001CBE */
    push_long(m, r, 0x001CCAu);                          /* 0x001CC4 */
    print_inline(m, r);
    print_frame_word(m, r, 2u, 0x001CE2u);              /* 0x001CD8, 0x001CDC */
    print_frame_word(m, r, 4u, 0x001CECu);              /* 0x001CE2, 0x001CE6 */
    r->a[0] = 0x61C1A4u;                                /* 0x001CEC */
    push_long(m, r, 0x001CF8u);                          /* 0x001CF2 */
    print_inline(m, r);
    print_frame_word(m, r, 6u, 0x001D0Cu);              /* 0x001D02, 0x001D06 */
    r->a[0] = 0x61C1A0u;                                /* 0x001D0C */
    push_long(m, r, 0x001D18u);                         /* 0x001D12 */
    print_inline(m, r);
    print_frame_word(m, r, 8u, 0x001D2Cu);              /* 0x001D22, 0x001D26 */
    r->a[0] = 0x61C19Eu;                                /* 0x001D2C */
    push_long(m, r, 0x001D38u);                         /* 0x001D32 */
    print_inline(m, r);
    print_frame_word(m, r, 0xAu, 0x001D4Cu);            /* 0x001D42, 0x001D46 */
    print_frame_word(m, r, 0xCu, 0x001D56u);            /* 0x001D4C, 0x001D50 */
    r->pc = 0x001D56u;                                  /* 0x001D56 */
}

int Gl_001A9E(const f3mem_t *m, f3regs_t *r)
{
    r->sr |= 0x0700u;                                    /* 0x001A9E */
    r->a[0] = 0x61C0B4u;                                 /* 0x001AA2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x19u;          /* 0x001AA8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0Eu;          /* 0x001AAC */
    push_long(m, r, 0x001AB6u);                         /* 0x001AB0 */
    clear_tiles(m, r);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;        /* 0x001AB6 */
    r->a[0] = 0x61C430u;                                 /* 0x001ABA */
    push_long(m, r, 0x001AC6u);                         /* 0x001AC0 */
    print_inline(m, r);
    display_fault_frame(m, r);                          /* 0x001AD4 */
    return 0;
}
