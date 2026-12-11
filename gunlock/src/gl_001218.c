/* ROM 0x001218: clear the diagnostic tile area and toggle its selected page. */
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

/* ROM 0x001358: clear the tile area used for the diagnostic page. */
static void clear_diagnostic_page(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61CB3Eu;                               /* 0x001358 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 6u;             /* 0x00135E */
    r->d[1] = 0x1Au;                                    /* 0x001362 */
    clear_tiles(m, r);                                  /* 0x001364 */
}

int Gl_001218(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[0]);                 /* 0x001218 */
    push_long(m, r, 0x00121Eu);                         /* 0x00121A */
    clear_diagnostic_page(m, r);
    uint16_t page = rd16(m, r->a[7]);                    /* 0x00121E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | page;
    r->a[7] += 2u;

    uint32_t selected_page = r->a[5] - 0x7F0Cu;
    if (page == rd16(m, selected_page))                 /* 0x001220, 0x001224 */
        wr16(m, selected_page, 0u);                     /* 0x00122C */
    else
        wr16(m, selected_page, page);                   /* 0x001226 */
    r->a[7] += 4u;                                      /* 0x00122A, 0x001230 */
    return 0;
}
