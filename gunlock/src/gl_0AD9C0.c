/* ROM 0x0AD9C0: Initialize ending cutscene stage-clear object, clear scroll registers 0x4000A8/C0, load tilemaps via 0x013090 and palettes via 0x002C50. */
#include "gl_auto.h"

int Gl_0AD9C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    /* 0x0AD9C0..0AD9DA */
    wr32(m, a4 + 0x04u, 0x000ADA84u);
    wr32(m, 0x004000ACu, 0u);
    wr32(m, 0x004000A8u, 0u);
    wr32(m, 0x004000C4u, 0u);
    wr32(m, 0x004000C0u, 0u);

    /* 0x0AD9E0..0AD9FE  tilemap loads via 0x013090 */
    r->a[2] = 0x000B10E2u;
    r->a[3] = 0x00610000u;
    push_long(m, r, 0x000AD9F2u);
    if (Gl_013090(m, r) < 0)
        return -1;

    r->a[2] = 0x000B10D8u;
    r->a[3] = 0x00616000u;
    push_long(m, r, 0x000ADA04u);
    if (Gl_013090(m, r) < 0)
        return -1;

    /* 0x0ADA04..0ADA34  palette loads via 0x002C50 */
    r->d[0] = set_word(r->d[0], 0x2804u);
    r->d[1] = 0x1Eu;
    r->a[0] = 0x000B1D2Cu;
    push_long(m, r, 0x000ADA16u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x2884u);
    r->d[1] = 0x1Eu;
    r->a[0] = 0x000B1D6Au;
    push_long(m, r, 0x000ADA28u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x4A04u);
    r->d[1] = 0x1Eu;
    r->a[0] = 0x000B1B3Cu;
    push_long(m, r, 0x000ADA3Au);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0ADA3A..0ADA7A */
    wr16(m, a4 + 0x08u, 0xFFE0u);
    wr16(m, a4 + 0x0Cu, 0x0000u);
    wr16(m, a4 + 0x10u, 0x0120u);
    wr32(m, a4 + 0x18u, 0x000C64DAu);
    wr16(m, a4 + 0x60u, 0xFFFFu);
    wr16(m, a4 + 0x62u, 0xFFFAu);
    wr16(m, a4 + 0x64u, 0xFFF3u);
    wr16(m, a4 + 0x66u, 0xFFE9u);
    wr16(m, a4 + 0x68u, 0xFFDBu);
    wr32(m, a4 + 0x6Au, 0u);
    wr32(m, a4 + 0x6Eu, 0u);

    r->a[7] = sp + 4u;                                  /* 0x0ADA82 rts */
    return 0;
}
