/* ROM 0x0460DA: initialize the third shadow sub-block (A4+0x138..0x174) with
 * handler 0x0464F4, state 1, HP 0x275 and default relative offset
 * (+0x4C00, -0x5000, -0x2000). */
#include "gl_auto.h"

int Gl_0460DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x013Cu, 0x000464F4u);                 /* 0x0460DA move.l #$464f4,$13c(a4) */
    wr16(m, a4 + 0x0138u, 0x0001u);                     /* 0x0460E2 move.w #$1,$138(a4) */
    wr16(m, a4 + 0x013Au, 0x0275u);                     /* 0x0460E8 move.w #$275,$13a(a4) */
    wr16(m, a4 + 0x0140u, 0xFFFFu);                     /* 0x0460EE move.w #$ffff,$140(a4) */
    wr8(m, a4 + 0x0142u, 0x00u);                        /* 0x0460F4 sf.b $142(a4) */
    wr8(m, a4 + 0x0174u, 0x00u);                        /* 0x0460F8 sf.b $174(a4) */
    r->d[0] = 0u;                                       /* 0x0460FC moveq #$0,d0 */
    wr32(m, a4 + 0x0154u, r->d[0]);                     /* 0x0460FE move.l d0,$154(a4) */
    wr32(m, a4 + 0x0158u, r->d[0]);                     /* 0x046102 move.l d0,$158(a4) */
    wr32(m, a4 + 0x015Cu, r->d[0]);                     /* 0x046106 move.l d0,$15c(a4) */
    wr32(m, a4 + 0x016Cu, r->d[0]);                     /* 0x04610A move.l d0,$16c(a4) */
    wr32(m, a4 + 0x0160u, 0x00004C00u);                 /* 0x04610E move.l #$4c00,$160(a4) */
    wr32(m, a4 + 0x0164u, 0xFFFFB000u);                 /* 0x046116 move.l #$ffffb000,$164(a4) */
    wr32(m, a4 + 0x0168u, 0xFFFFE000u);                 /* 0x04611E move.l #$ffffe000,$168(a4) */
    r->a[7] += 4u;                                      /* 0x046126 rts */
    return 0;
}
