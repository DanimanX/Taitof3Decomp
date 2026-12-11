/* ROM 0x0B1F18: Ending sequence task; sets fade/palette state and yields via 0x0014F2. */
#include "gl_auto.h"

int Gl_0B1F18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, r->a[6]);                               /* 0x0B1F18 link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] -= 32u;

    wr8(m, a5 - 0x5CCCu, 0x0Fu);                            /* 0x0B1F1C */
    wr8(m, a5 - 0x5CCAu, 0x0Fu);                            /* 0x0B1F22 */
    wr8(m, a5 - 0x5CC8u, 0x0Fu);                            /* 0x0B1F28 */
    wr8(m, a5 - 0x5CD0u, 0x00u);                            /* 0x0B1F2E */
    wr8(m, a5 - 0x5CCFu, 0x00u);                            /* 0x0B1F32 */

    push_word(m, r, 1u);                                    /* 0x0B1F36 move.w #$1, -(a7) */
    push_long(m, r, 0x000B1F40u);                           /* 0x0B1F3A jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000B1F40u)
        return 0;

    /* 0x0B1F40..0x0B2190 (no capture reaches it yet, not counted) */
    return -1;
}
