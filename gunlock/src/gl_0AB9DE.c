/* ROM 0x0AB9DE: initialize Taito-logo scroll/blend state, set D7 = 0x1F, and yield via Gl_0014F2. */
#include "gl_auto.h"

int Gl_0AB9DE(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, 0x004000CCu, 0x00u);                      /* 0x0AB9DE */
    wr8(m, 0x004000CDu, 0x80u);                      /* 0x0AB9E6 */
    wr8(m, 0x004000CEu, 0x00u);                      /* 0x0AB9EE */
    wr8(m, 0x004000D3u, 0x80u);                      /* 0x0AB9F6 */
    wr8(m, 0x004000D0u, 0x00u);                      /* 0x0AB9FE */
    wr8(m, 0x004000D1u, 0x80u);                      /* 0x0ABA06 */
    wr8(m, 0x004000D2u, 0x00u);                      /* 0x0ABA0E */
    wr8(m, 0x004000CFu, 0x80u);                      /* 0x0ABA16 */
    wr32(m, 0x004000ACu, 0u);                        /* 0x0ABA1E */
    wr32(m, 0x004000A8u, 0u);                        /* 0x0ABA28 */
    wr32(m, 0x004000BCu, 0xFF580000u);               /* 0x0ABA32 */
    wr32(m, 0x004000B8u, 0xFFF40000u);               /* 0x0ABA3C */
    wr32(m, 0x004000C4u, 0xFF500000u);               /* 0x0ABA46 */
    wr32(m, 0x004000C0u, 0xFFFC0000u);               /* 0x0ABA50 */

    r->d[7] = set_word(r->d[7], 0x001Fu);            /* 0x0ABA5A move.w #$1f, d7 */
    push_word(m, r, 1u);                             /* 0x0ABA5E move.w #$1, -(a7) */
    push_long(m, r, 0x000ABA68u);                    /* 0x0ABA62 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000ABA68u)
        return 0;

    /* 0x0ABA68..0x0ABAF2 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
