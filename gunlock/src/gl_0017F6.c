/* ROM 0x0017F6: Branch on the palette test result and prepare the error display on failure. */
#include "gl_auto.h"

/* ROM 0x0018DA: Save the failed address and load the diagnostic font. */
static int palette_error(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = r->a[2]; /* 0x0018DA */
    wr8(m,r->a[5]-0x5D51,0); /* 0x0018DC */
    push_long(m,r,0x0018E6); /* 0x0018E0 */
    if (Gl_000824(m,r)<0) return -1;
    uint32_t last = rd32(m,r->a[2]-4); /* 0x000836 last MOVE.L sets N and Z */
    r->sr = (r->sr & ~15u) | (!last ? 4u : (last >> 31) * 8u);
    r->a[0] = 0x00198A; /* 0x0018E6 */
    r->pc = 0x001902; /* 0x0018EA */
    return 0;
}

int Gl_0017F6(const f3mem_t *m, f3regs_t *r)
{
    if (!(r->sr & 4u)) return palette_error(m,r); /* 0x0017F6 */
    r->pc = r->a[0]; /* 0x0017FA */
    return 0;
}
