/* ROM 0x0AEB32: initialize palette/scroll/blend registers for ending sequence via Gl_002C50 and advance state *(A4+4) to 0x0AEBA2. */
#include "gl_auto.h"

int Gl_0AEB32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr32(m, a4 + 4u, 0x000AEBA2u);                      /* 0x0AEB32 move.l #$aeba2, $4(a4) */

    r->d[0] = set_word(r->d[0], 0x2784u);               /* 0x0AEB3A move.w #$2784, d0 */
    r->d[1] = 0x0000001Eu;                              /* 0x0AEB3E moveq #$1e, d1 */
    r->a[0] = 0x000B1D6Au;                              /* 0x0AEB40 lea.l $b1d6a.l, a0 */
    push_long(m, r, 0x000AEB4Cu);                       /* 0x0AEB46 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x04C4u);               /* 0x0AEB4C move.w #$4c4, d0 */
    r->d[1] = 0x0000000Eu;                              /* 0x0AEB50 moveq #$e, d1 */
    r->a[0] = 0x000B1D6Au;                              /* 0x0AEB52 lea.l $b1d6a.l, a0 */
    push_long(m, r, 0x000AEB5Eu);                       /* 0x0AEB58 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    wr32(m, 0x004000ACu, 0u);                           /* 0x0AEB5E clr.l $4000ac.l */
    wr32(m, 0x004000A8u, 0u);                           /* 0x0AEB64 clr.l $4000a8.l */
    wr32(m, 0x004000BCu, 0x01000000u);                  /* 0x0AEB6A move.l #$1000000, $4000bc.l */
    wr32(m, 0x004000B8u, 0u);                           /* 0x0AEB74 clr.l $4000b8.l */
    wr8(m, 0x004000CCu, 0u);                            /* 0x0AEB7A move.b #$0, $4000cc.l */
    wr8(m, 0x004000CDu, 0x80u);                         /* 0x0AEB82 move.b #$80, $4000cd.l */
    wr8(m, 0x004000D0u, 0u);                            /* 0x0AEB8A move.b #$0, $4000d0.l */
    wr8(m, 0x004000D1u, 0x80u);                         /* 0x0AEB92 move.b #$80, $4000d1.l */
    wr16(m, a5 - 0x7F1Eu, 0x700Bu);                     /* 0x0AEB9A move.w #$700b, -$7f1e(a5) */

    r->a[7] += 4u;                                      /* 0x0AEBA0 rts */
    return 0;
}
