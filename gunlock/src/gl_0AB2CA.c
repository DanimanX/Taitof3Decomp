/* ROM 0x0AB2CA: clear tile RAM via 0x0026E6/0x002710, init scroll registers, and yield via Gl_0014F2. */
#include "gl_auto.h"

int Gl_0AB2CA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000AB2D0u);                    /* 0x0AB2CA jsr $26e6.l */
    if (Gl_0026E6(m, r) < 0)
        return -1;

    push_long(m, r, 0x000AB2D6u);                    /* 0x0AB2D0 jsr $2710.l */
    if (Gl_002710(m, r) < 0)
        return -1;

    wr32(m, 0x004000BCu, 0x01400000u);               /* 0x0AB2D6 */
    wr32(m, 0x004000C4u, 0x01400000u);               /* 0x0AB2E0 */

    push_word(m, r, 1u);                             /* 0x0AB2EA move.w #$1, -(a7) */
    push_long(m, r, 0x000AB2F4u);                    /* 0x0AB2EE jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000AB2F4u)
        return 0;

    /* 0x0AB2F4..0x0AB392 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
