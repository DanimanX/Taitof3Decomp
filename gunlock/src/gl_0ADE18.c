/* ROM 0x0ADE18: Initialize scroll/blend registers 0x4000B0/B4/CC..D3 and load tilemap 0x0B0FCC into 0x612000 via 0x013090. */
#include "gl_auto.h"

int Gl_0ADE18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    /* 0x0ADE18..0ADE4C */
    wr32(m, a4 + 0x04u, 0x000ADE68u);
    wr32(m, 0x004000B4u, 0xFFF80000u);
    wr32(m, 0x004000B0u, 0x00080000u);
    wr8(m, 0x004000CEu, 0x00u);
    wr8(m, 0x004000D3u, 0x80u);
    wr8(m, 0x004000CCu, 0x00u);
    wr8(m, 0x004000CDu, 0x80u);

    /* 0x0ADE54..0ADE60 */
    r->a[2] = 0x000B0FCCu;
    r->a[3] = 0x00612000u;
    push_long(m, r, 0x000ADE66u);
    if (Gl_013090(m, r) < 0)
        return -1;

    r->a[7] = sp + 4u;                                  /* 0x0ADE66 rts */
    return 0;
}
