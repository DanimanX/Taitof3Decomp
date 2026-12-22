/* ROM 0x017EBE: fighter move code reached through the jump table at 0x016B4C: one entry per handler: 0x017EBE,
 * 0x017EC4, 0x017ECA, 0x017ED0. */
#include "kk_auto.h"

int Kk_017EBE(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    switch (r->pc) {
    case 0x017EC4u: goto L_017EC4;
    case 0x017ECAu: goto L_017ECA;
    case 0x017ED0u: goto L_017ED0;
    default: goto L_017EBE;
    }
L_017EBE:
    r->d[7] = set_word(r->d[7], 0x005Cu);                              /* 0x017EBE..0x017EC2 move.w #$5c, d7 ; bra.b $17ed4 */
    r->pc = 0x017ED4u; return 0;
L_017EC4:
    r->d[7] = set_word(r->d[7], 0x005Du);                              /* 0x017EC4..0x017EC8 move.w #$5d, d7 ; bra.b $17ed4 */
    r->pc = 0x017ED4u; return 0;
L_017ECA:
    r->d[7] = set_word(r->d[7], 0x005Eu);                              /* 0x017ECA..0x017ECE move.w #$5e, d7 ; bra.b $17ed4 */
    r->pc = 0x017ED4u; return 0;
L_017ED0:
    r->d[7] = set_word(r->d[7], 0x005Fu);                              /* 0x017ED0 move.w #$5f, d7 */
    r->pc = 0x017ED4u; return 0;
}
