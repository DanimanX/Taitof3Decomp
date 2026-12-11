/* ROM 0x0458EA: initialize the second shadow sub-block (A4+0xF0..0x12C) with
 * handler 0x045CF8, state 1, HP 0x275 and default relative offset
 * (-0x4C00, -0x5000, -0x2000). */
#include "gl_auto.h"

int Gl_0458EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x00F4u, 0x00045CF8u);                 /* 0x0458EA move.l #$45cf8,$f4(a4) */
    wr16(m, a4 + 0x00F0u, 0x0001u);                     /* 0x0458F2 move.w #$1,$f0(a4) */
    wr16(m, a4 + 0x00F2u, 0x0275u);                     /* 0x0458F8 move.w #$275,$f2(a4) */
    wr16(m, a4 + 0x00F8u, 0xFFFFu);                     /* 0x0458FE move.w #$ffff,$f8(a4) */
    wr8(m, a4 + 0x00FAu, 0x00u);                        /* 0x045904 sf.b $fa(a4) */
    wr8(m, a4 + 0x012Cu, 0x00u);                        /* 0x045908 sf.b $12c(a4) */
    r->d[0] = 0u;                                       /* 0x04590C moveq #$0,d0 */
    wr32(m, a4 + 0x010Cu, r->d[0]);                     /* 0x04590E move.l d0,$10c(a4) */
    wr32(m, a4 + 0x0110u, r->d[0]);                     /* 0x045912 move.l d0,$110(a4) */
    wr32(m, a4 + 0x0114u, r->d[0]);                     /* 0x045916 move.l d0,$114(a4) */
    wr32(m, a4 + 0x0124u, r->d[0]);                     /* 0x04591A move.l d0,$124(a4) */
    wr32(m, a4 + 0x0118u, 0xFFFFB400u);                 /* 0x04591E move.l #$ffffb400,$118(a4) */
    wr32(m, a4 + 0x011Cu, 0xFFFFB000u);                 /* 0x045926 move.l #$ffffb000,$11c(a4) */
    wr32(m, a4 + 0x0120u, 0xFFFFE000u);                 /* 0x04592E move.l #$ffffe000,$120(a4) */
    r->a[7] += 4u;                                      /* 0x045936 rts */
    return 0;
}
