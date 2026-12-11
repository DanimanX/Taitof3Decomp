/* ROM 0x00124E: display task slot identifiers and annotate suspended slots. */
#include "gl_auto.h"

/* ROM 0x001D58: print the inline string and resume at the next even address. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                         /* 0x001D58 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);             /* 0x001D5A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        if (glyph == 0u)                              /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);          /* 0x001D5E */
        r->a[0] += 0x80u;                              /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                   /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                         /* 0x001D6E */
    r->a[7] += 4u;                                     /* 0x001D70 */
}

/* ROM 0x001D80: print an unsigned byte in a three-tile decimal field. */
static void print_slot_id(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                /* 0x001D80 */
    r->d[0] &= 0xFFu;                                  /* 0x001D82 */
    if (r->d[0] == 0u) {                               /* 0x001D88 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x20u;    /* 0x001DCA */
        wr16(m, r->a[0], (uint16_t)r->d[1]);          /* 0x001DCE */
        wr16(m, r->a[0] + 0x80u, (uint16_t)r->d[1]);  /* 0x001DD0 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x30u;    /* 0x001DD4 */
        wr16(m, r->a[0] + 0x100u, (uint16_t)r->d[1]); /* 0x001DD8 */
        r->a[0] += 0x180u;                             /* 0x001DDC */
    } else {
        r->a[0] += 0x180u;                             /* 0x001D8A */
        for (unsigned digits = 3u; digits > 0u; --digits) { /* 0x001D8E, 0x001DAC, 0x001DBE */
            uint16_t tile = 0u;
            if (r->d[0] != 0u) {                       /* 0x001D92, 0x001D96, 0x001D98 */
                uint32_t glyph = 0x30u + r->d[0] % 10u; /* 0x001D9A, 0x001D9C */
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph; /* 0x001DA0 */
                tile = (uint16_t)r->d[1];
                r->d[0] /= 10u;                       /* 0x001DA8, 0x001DAA */
            }
            r->a[0] -= 0x80u;                          /* 0x001DA2, 0x001DB8 */
            wr16(m, r->a[0], tile);                    /* 0x001DA6, 0x001DBC */
        }
        r->a[0] += 0x180u;                             /* 0x001DB0, 0x001DC2 */
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x001DB4, 0x001DC6, 0x001DE0 */
    r->a[7] += 6u;                                     /* 0x001DB6, 0x001DC8, 0x001DE2 */
}

int Gl_00124E(const f3mem_t *m, f3regs_t *r)
{
    do {
        uint16_t status = rd16(m, r->a[2]);           /* 0x00124E */
        if (status == 0u) {                            /* 0x001250 */
            push_long(m, r, 0x001266u);                /* 0x001260 */
            print_inline(m, r);
            r->d[0] = rd32(m, r->a[5] + 0x2D00u);    /* 0x001266 */
                                                        /* 0x00126A */
        } else {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 7u); /* 0x001254, 0x00126C */
            if (status & 0x8000u) {                   /* 0x001252 */
                push_long(m, r, 0x00125Eu);            /* 0x001258 */
                print_slot_id(m, r);                   /* 0x00125E */
            } else {
                push_long(m, r, 0x001276u);            /* 0x001270 */
                print_slot_id(m, r);
                wr16(m, r->a[0] - 0x180u, 0x0257u);   /* 0x001276 */
            }
        }
        r->a[2] += 0x200u;                             /* 0x00127C */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] + 1u); /* 0x001280 */
        if ((uint16_t)r->d[6] < 12u) {                /* 0x001282, 0x001286 */
            r->a[0] -= 0x182u;                         /* 0x001288 */
        } else {
            r->d[6] = 0u;                              /* 0x001292 */
            r->a[0] += 0x96u;                          /* 0x001294 */
        }
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); /* 0x00128C, 0x001298 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                                     /* 0x001290, 0x00129C */
    return 0;
}
