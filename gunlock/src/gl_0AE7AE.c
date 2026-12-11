/* ROM 0x0AE7AE: set next state to 0x0AE838, upload four palette/VRAM blocks via Gl_002C50, and reset scroll/blend registers. */
#include "gl_auto.h"

int Gl_0AE7AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x04u, 0x000AE838u);                   /* 0x0AE7AE move.l #$ae838, $4(a4) */

    r->d[0] = set_word(r->d[0], 0x2484u);               /* 0x0AE7B6 move.w #$2484, d0 */
    r->d[1] = 0x0000001Eu;                              /* 0x0AE7BA moveq #$1e, d1 */
    r->a[0] = 0x000B1A44u;                              /* 0x0AE7BC lea.l $b1a44.l, a0 */
    push_long(m, r, 0x000AE7C8u);                       /* 0x0AE7C2 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x7004u);               /* 0x0AE7C8 move.w #$7004, d0 */
    r->d[1] = 0x0000001Eu;                              /* 0x0AE7CC moveq #$1e, d1 */
    r->a[0] = 0x000B137Eu;                              /* 0x0AE7CE lea.l $b137e.l, a0 */
    push_long(m, r, 0x000AE7DAu);                       /* 0x0AE7D4 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x7084u);               /* 0x0AE7DA move.w #$7084, d0 */
    r->d[1] = 0x0000001Eu;                              /* 0x0AE7DE moveq #$1e, d1 */
    r->a[0] = 0x000B1DE6u;                              /* 0x0AE7E0 lea.l $b1de6.l, a0 */
    push_long(m, r, 0x000AE7ECu);                       /* 0x0AE7E6 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x5604u);               /* 0x0AE7EC move.w #$5604, d0 */
    r->d[1] = 0x0000001Eu;                              /* 0x0AE7F0 moveq #$1e, d1 */
    r->a[0] = 0x000B137Eu;                              /* 0x0AE7F2 lea.l $b137e.l, a0 */
    push_long(m, r, 0x000AE7FEu);                       /* 0x0AE7F8 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    wr32(m, 0x004000ACu, 0u);                           /* 0x0AE7FE clr.l $4000ac.l */
    wr32(m, 0x004000A8u, 0u);                           /* 0x0AE804 clr.l $4000a8.l */
    wr32(m, 0x004000BCu, 0u);                           /* 0x0AE80A clr.l $4000bc.l */
    wr32(m, 0x004000B8u, 0u);                           /* 0x0AE810 clr.l $4000b8.l */
    wr8(m, 0x004000CCu, 0x00u);                         /* 0x0AE816 move.b #$0, $4000cc.l */
    wr8(m, 0x004000CDu, 0x80u);                         /* 0x0AE81E move.b #$80, $4000cd.l */
    wr8(m, 0x004000D0u, 0x00u);                         /* 0x0AE826 move.b #$0, $4000d0.l */
    wr8(m, 0x004000D1u, 0x80u);                         /* 0x0AE82E move.b #$80, $4000d1.l */

    r->a[7] += 4u;                                      /* 0x0AE836 rts */
    return 0;
}
