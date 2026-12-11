/* ROM 0x0474A6: initialize object slot fields, set callback 0x0474E8, and clear timers/vectors. */
#include "gl_auto.h"

int Gl_0474A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x1E4u, 0x000474E8u);          /* 0x0474A6 move.l #$474e8, $1e4(a4) */
    wr16(m, a4 + 0x1E0u, 0xFFFFu);              /* 0x0474AE move.w #$ffff, $1e0(a4) */
    wr16(m, a4 + 0x1E2u, 0x061Fu);              /* 0x0474B4 move.w #$61f, $1e2(a4) */
    wr16(m, a4 + 0x1E8u, 0xFFFFu);              /* 0x0474BA move.w #$ffff, $1e8(a4) */
    wr8(m, a4 + 0x1EAu, 0x00u);                 /* 0x0474C0 sf.b $1ea(a4) */
    wr8(m, a4 + 0x20Eu, 0x00u);                 /* 0x0474C4 sf.b $20e(a4) */
    r->d[0] = 0u;                               /* 0x0474C8 moveq #$0, d0 */
    wr32(m, a4 + 0x1FCu, 0u);                   /* 0x0474CA move.l d0, $1fc(a4) */
    wr32(m, a4 + 0x200u, 0u);                   /* 0x0474CE move.l d0, $200(a4) */
    wr32(m, a4 + 0x204u, 0u);                   /* 0x0474D2 move.l d0, $204(a4) */
    wr32(m, a4 + 0x208u, 0u);                   /* 0x0474D6 move.l d0, $208(a4) */
    r->a[7] += 4u;                              /* 0x0474DA rts */
    return 0;
}
