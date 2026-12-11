/* ROM 0x006ED0: draw the configuration menu cursor on the selected row. */
#include "gl_auto.h"

/* ROM 0x001D58: draw the inline, zero-terminated tile string. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                                  /* 0x001D58 */
    for (;;) {                                                   /* 0x001D64 */
        const uint8_t glyph = rd8(m, r->a[1]++);                 /* 0x001D5A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        if (glyph == 0u)                                         /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);                    /* 0x001D5E */
        r->a[0] += 0x80u;                                        /* 0x001D60 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                              /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                                    /* 0x001D6E */
    r->a[7] += 4u;                                               /* 0x001D70 */
}

int Gl_006ED0(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61C0BAu;                                        /* 0x006ED0 */
    const uint16_t selection = rd16(m, r->a[6] - 0x10u);         /* 0x006ED6 */
    const uint16_t offset = (uint16_t)(selection * 2u);          /* 0x006EDA */
    r->d[0] = set_word(r->d[0], offset);
    r->sr = (r->sr & ~0x10u) | ((selection & 0x8000u) ? 0x10u : 0u);
    r->a[0] -= (uint32_t)(int32_t)(int16_t)offset;                 /* 0x006EDC */
    r->d[1] = set_word(r->d[1], 0x0200u);                         /* 0x006EDE */
    push_long(m, r, 0x006EE8u);                                  /* 0x006EE2 */
    print_inline(m, r);
    r->sr = (r->sr & ~0x0Fu) | 4u;                              /* 0x006EE8: bit 0 of the even PC is clear */
    r->a[7] += 4u;                                               /* 0x006EEA */
    return 0;
}
