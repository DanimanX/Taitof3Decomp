/* ROM 0x0018DA: load the text tilemap and select the palette RAM error message. */
#include "gl_auto.h"

int Gl_0018DA(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = r->a[2];                     /* 0x0018DA */
    wr8(m, r->a[5] - 0x5D51u, 0u);         /* 0x0018DC */
    push_long(m, r, 0x0018E6u);            /* 0x0018E0 */
    if (Gl_000824(m, r) < 0)
        return -1;
    r->a[0] = 0x00198Au;                   /* 0x0018E6 */
    r->pc = 0x001902u;                     /* 0x0018EA */
    return 0;
}
