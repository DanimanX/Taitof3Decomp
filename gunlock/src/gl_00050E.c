/* ROM 0x00050E: Read boot configuration, clear the text plane and expand the palette. */
#include "gl_auto.h"

/* ROM 0x002914: clear a word range starting at A0. */
static int clear_words(const f3mem_t *m, f3regs_t *r)
{
    /* 0x002914, 0x002916, 0x002918 */
    r->d[0] = set_word(r->d[0], 0);
    r->d[1] >>= 1;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    do {
        /* 0x00291A, 0x00291C */
        wr16(m, r->a[0], 0);
        r->a[0] += 2u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u; /* 0x002920 */
    return 0;
}

/* ROM 0x00273A: clear the tile RAM at 0x61C000. */
static int clear_text_plane(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61C000u; /* 0x00273A */
    r->d[1] = 0x2000u;   /* 0x002740 */
    return clear_words(m, r); /* 0x002746 */
}

/* ROM 0x003C48: validate the saved settings. Recovery screens are separate paths. */
static int read_config(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5] - 0x5D3Eu;
    wr8(m, base - 22, 0);                   /* 0x003C48 */
    push_long(m, r, 0x003C50u);             /* 0x003C4C */
    if (Gl_003EBE(m, r) < 0) return -1;
    if (rd32(m, base) != rd32(m, 0x003C28u) ||
        rd8(m, base+4) != rd8(m, 0x003C2Cu)) return -1; /* 0x003C50..0x003C64 */
    uint16_t sum = 0;
    for (unsigned i = 0; i < 30; i += 2)    /* 0x003C68..0x003C72 */
        sum += rd16(m, base+i);
    r->a[0] = base+30;
    r->d[1] = 0xFFFFu;
    if (sum != rd16(m, base+30) || rd8(m, base+5) != rd8(m, 0x0FFFFFu) ||
        rd32(m, base+6) != rd32(m, 0x003C2Eu) ||
        rd16(m, base+18) != rd16(m, 0x005B1Cu)) return -1; /* 0x003C76..0x003CA2 */
    if (rd8(m, base-17) > 7) return -1;    /* 0x003CA6..0x003CAC */
    for (unsigned i = 1; i <= 6; ++i)       /* 0x003CB0..0x003CE8 */
        if (rd8(m, base-i) > 7) return -1;
    if ((uint8_t)(rd8(m, base-16)-2) > 3 || rd8(m, base-15) > 3 ||
        rd8(m, base-13) > 1 || (uint8_t)(rd8(m, base-12)-1) > 3 ||
        (uint8_t)(rd8(m, base-11)-1) > 5) return -1; /* 0x003CEC..0x003D26 */
    uint8_t v = rd8(m, base-10);
    if (rd16(m, 0x0FFFFEu) == 2) {          /* 0x003D2A, 0x003D32 */
        if (v >= rd8(m, base-12) || (v && rd8(m, base-11) != 1)) return -1; /* 0x003D52..0x003D68 */
    } else {
        if ((uint8_t)(v-1) > 3) return -1;
        v = rd8(m, base-9)-1;               /* 0x003D34..0x003D4C */
        if (v > 5) return -1;
    }
    r->d[0] = v;
    r->a[7] += 4u;                          /* 0x003D50, 0x003D6C */
    return 0;
}

int Gl_00050E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000514u);             /* 0x00050E */
    if (read_config(m, r) < 0) return -1;
    push_long(m, r, 0x00051Au);             /* 0x000514 */
    clear_text_plane(m, r);
    push_long(m, r, 0x00051Eu);             /* 0x00051A */
    if (Gl_000656(m, r) < 0) return -1;
    wr16(m, 0x4A0000u, 0);                  /* 0x00051E */
    r->a[4] = 0x00052Cu;                    /* 0x000524 */
    r->pc = 0x0008D8u;                      /* 0x000528 */
    return 0;
}
