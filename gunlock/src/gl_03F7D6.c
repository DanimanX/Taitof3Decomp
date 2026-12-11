/* ROM 0x03F7D6: initialize launched-object fields from +0x40..+0x42 and fall
 * through into the per-frame velocity integrator 0x03F832. */
#include "gl_auto.h"

int Gl_03F7D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t w;

    d1 = rd32(m, a4 + 0x0Cu);                           /* 0x03F7D6 move.l $c(a4), d1 */
    d0 = rd32(m, a5 - 0x2964u);                         /* 0x03F7DA move.l -$2964(a5), d0 */
    wr32(m, a4 + 0xACu, d0);                            /* 0x03F7DE move.l d0, $ac(a4) */
    wr16(m, a4 + 0x38u, 0xC000u);                       /* 0x03F7E2 move.w #$c000, $38(a4) */
    wr16(m, a4 + 0x6Eu, 0x8000u);                       /* 0x03F7E8 move.w #$8000, $6e(a4) */
    wr8(m, a4 + 0x76u, 0xFFu);                          /* 0x03F7EE st.b $76(a4) */

    if (rd8(m, a4 + 0x41u) != 0u) {                     /* 0x03F7F2 tst.b $41(a4) ; 0x03F7F6 beq.b $3f80a */
        wr16(m, a4 + 0x6Eu, 0u);                        /* 0x03F7F8 clr.w $6e(a4) */
        wr8(m, a4 + 0x76u, 0u);                         /* 0x03F7FC sf.b $76(a4) */
        wr16(m, a4 + 0x38u, 0x4000u);                   /* 0x03F800 move.w #$4000, $38(a4) */
        d1 = rd32(m, a4 + 0x0Cu);                       /* 0x03F806 move.l $c(a4), d1 */
    }

    wr32(m, a4 + 0x0Cu, d1);                            /* 0x03F80A move.l d1, $c(a4) */
    w = (uint16_t)rd8(m, a4 + 0x42u);                   /* 0x03F80E..0x03F812 move.b $42(a4), d0 ; andi.w #$ff, d0 */
    wr16(m, a4 + 0x60u, w);                             /* 0x03F816 move.w d0, $60(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x42u) & 0x00FFu);      /* 0x03F81A..0x03F81E move.w $42(a4), d0 ; andi.w #$ff, d0 */
    wr16(m, a4 + 0x64u, w);                             /* 0x03F822 move.w d0, $64(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x40u) & 0x00FFu);      /* 0x03F826..0x03F82A move.w $40(a4), d0 ; andi.w #$ff, d0 */
    wr16(m, a4 + 0x66u, w);                             /* 0x03F82E move.w d0, $66(a4) */

    r->d[0] = (d0 & 0xFFFF0000u) | w;
    r->d[1] = d1;
    return Gl_03F832(m, r);                             /* fall through into 0x03F832 */
}
