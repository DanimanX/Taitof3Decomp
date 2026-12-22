/* ROM 0x011CD2: fighter move code reached through the jump table at 0x0103E2: one entry per handler: 0x011CD2
 * (animation 0x5D), 0x011CDC (animation 0x5E), 0x011CE6 (animation 0x5F). */
#include "kk_auto.h"

int Kk_011CD2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x011CDCu: goto L_011CDC;
    case 0x011CE6u: goto L_011CE6;
    default: goto L_011CD2;
    }
L_011CD2:
    r->d[6] = 0x0u;                                                    /* 0x011CD2 moveq #$0, d6 */
    wr16(m, a2 + 0x5Au, 0x005Du);                                      /* 0x011CD4..0x011CDA move.w #$5d, $5a(a2) ; bra.b $11d02 */
    r->pc = 0x011D02u; return 0;
L_011CDC:
    r->d[6] = 0x1u;                                                    /* 0x011CDC moveq #$1, d6 */
    wr16(m, a2 + 0x5Au, 0x005Eu);                                      /* 0x011CDE..0x011CE4 move.w #$5e, $5a(a2) ; bra.b $11d02 */
    r->pc = 0x011D02u; return 0;
L_011CE6:
    r->d[6] = 0x2u;                                                    /* 0x011CE6 moveq #$2, d6 */
    wr16(m, a2 + 0x5Au, 0x005Fu);                                      /* 0x011CE8..0x011CEE move.w #$5f, $5a(a2) ; bra.b $11d02 */
    r->pc = 0x011D02u; return 0;
}
