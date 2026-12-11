/* ROM 0x00D9E0: scroll/bg test viewer cooperative task; initializes scroll tables via Gl_009DFC and yields via Gl_0014F2 */
#include "gl_auto.h"

int Gl_00D9E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x00D9E0..0x00D9FE: allocate frame and set scroll test control bytes */
    push_long(m, r, r->a[6]);                               /* 0x00D9E0 link.w a6, #$fff0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x10u;
    wr16(m, r->a[6] - 0x10u, 0u);                           /* 0x00D9E4 clr.w -$10(a6) */
    wr8(m, a5 - 0x5CCCu, 0x0Bu);                            /* 0x00D9E8 move.b #$b, -$5ccc(a5) */
    wr8(m, a5 - 0x5CCAu, 0x0Bu);                            /* 0x00D9EE move.b #$b, -$5cca(a5) */
    wr8(m, a5 - 0x5CC8u, 0x0Bu);                            /* 0x00D9F4 move.b #$b, -$5cc8(a5) */
    wr8(m, a5 - 0x5CD0u, 0xFFu);                            /* 0x00D9FA st.b -$5cd0(a5) */

    /* 0x00D9FE..0x00DA04: initialize scroll parameter tables */
    push_long(m, r, 0x0000DA04u);                           /* 0x00D9FE jsr $9dfc.l */
    if (Gl_009DFC(m, r) < 0)
        return -1;

    /* 0x00DA04..0x00DA0E: yield 2 frames */
    push_word(m, r, 2u);                                    /* 0x00DA04 move.w #$2, -(a7) */
    push_long(m, r, 0x0000DA0Eu);                           /* 0x00DA08 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x0000DA0Eu)
        return 0;

    /* 0x00DA0E.. (no capture reaches past yield, not counted) */
    return -1;
}
