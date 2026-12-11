/* ROM 0x047722: reset the score/round staging block at A4+0x210..0x23E
 * (handler 0x47764, counters 0xFFFF/0x61F, flags cleared, four longs zeroed).
 *
 *   047722  move.l #$47764,$214(a4) ; move.w #$ffff,$210(a4)
 *   047730  move.w #$61f,$212(a4)   ; move.w #$ffff,$218(a4)
 *   04773C  sf.b $21a(a4) ; sf.b $23e(a4)
 *   047744  moveq #$0,d0 ; move.l d0,$22c/$230/$234/$238(a4) ; rts
 *
 * D0 ends as 0, only Work RAM bytes change. */
#include "gl_auto.h"

int Gl_047722(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x047722 move.l #$47764,$214(a4) */
    wr32(m, a4 + 0x0214u, 0x00047764u);
    /* 0x04772A move.w #$ffff,$210(a4) */
    wr16(m, a4 + 0x0210u, 0xFFFFu);
    /* 0x047730 move.w #$61f,$212(a4) */
    wr16(m, a4 + 0x0212u, 0x061Fu);
    /* 0x047736 move.w #$ffff,$218(a4) */
    wr16(m, a4 + 0x0218u, 0xFFFFu);
    /* 0x04773C sf.b $21a(a4) ; 0x047740 sf.b $23e(a4) */
    wr8(m, a4 + 0x021Au, 0u);
    wr8(m, a4 + 0x023Eu, 0u);

    /* 0x047744 moveq #$0,d0 (whole long) */
    r->d[0] = 0u;

    /* 0x047746..0x047752 move.l d0,$22c/$230/$234/$238(a4) */
    wr32(m, a4 + 0x022Cu, 0u);
    wr32(m, a4 + 0x0230u, 0u);
    wr32(m, a4 + 0x0234u, 0u);
    wr32(m, a4 + 0x0238u, 0u);

    r->a[7] += 4u;                                     /* 0x047756 rts */
    return 0;
}
